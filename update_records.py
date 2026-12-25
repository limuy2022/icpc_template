#!/usr/bin/env python3
"""从 XCPCIO 榜单自动拉取队伍战绩并更新 README.md。

用法：
  python3 update_records.py                  # 按 records.json 中已登记的比赛更新 README
  python3 update_records.py --discover       # 扫描 XCPCIO 榜单列表自动发现新参赛记录
  python3 update_records.py --discover --since 2026
  python3 update_records.py --dry-run        # 仅预览生成的 Markdown，不写入 README
"""

from __future__ import annotations

import argparse
from concurrent.futures import ThreadPoolExecutor, as_completed
from datetime import datetime, timedelta, timezone
import json
import math
from pathlib import Path
import re
import sys
from typing import Any
import urllib.error
import urllib.request

ROOT = Path(__file__).resolve().parent
DEFAULT_CONFIG = ROOT / "records.json"
DEFAULT_README = ROOT / "README.md"

DATA_HOST = "https://board-data.xcpcio.com/data"
BOARD_HOST = "https://board.xcpcio.com"

START_MARKER = "<!-- RECORDS:START -->"
END_MARKER = "<!-- RECORDS:END -->"

CST = timezone(timedelta(hours=8))

NON_PENALTY_STATUSES = {
    "COMPILATION_ERROR",
    "PENDING",
    "WAITING",
    "JUDGING",
    "FROZEN",
    "UNDEFINED",
    "NO_OUTPUT",
    "SKIPPED",
    "SYSTEM_ERROR",
}

ACCEPTED_STATUSES = {"ACCEPTED", "CORRECT"}

UNIT_DIV = {
    "second": 1.0,
    "millisecond": 1e3,
    "microsecond": 1e6,
    "nanosecond": 1e9,
}

AWARD_BADGES = {
    "gold": "🥇 金牌",
    "silver": "🥈 银牌",
    "bronze": "🥉 铜牌",
    "honorable": "🎖️ 优胜",
    "unofficial": "⭐ 打星",
}


def fetch_json(url: str, timeout: float = 15.0) -> Any:
    req = urllib.request.Request(
        url,
        headers={
            "User-Agent": "icpc-template-records/1.0",
            "Accept": "application/json",
        },
    )
    with urllib.request.urlopen(req, timeout=timeout) as resp:
        return json.loads(resp.read().decode("utf-8"))


def normalize_contest_path(raw: str) -> str:
    s = raw.strip()
    s = re.sub(r"^https?://[^/]+", "", s)
    if s.startswith("/data/"):
        s = s[5:]
    s = "/" + s.strip("/")
    return s


def pick_text(val: Any) -> str:
    if isinstance(val, str):
        return val.strip()
    if isinstance(val, dict):
        texts = val.get("texts")
        if isinstance(texts, dict):
            for lang in ("zh-CN", "zh", "en"):
                if texts.get(lang):
                    return str(texts[lang]).strip()
            for v in texts.values():
                if v:
                    return str(v).strip()
        for lang in ("zh-CN", "zh", "en"):
            if val.get(lang):
                return str(val[lang]).strip()
    return str(val or "").strip()


def to_unix_seconds(ts: Any) -> float | None:
    if ts is None:
        return None
    try:
        v = float(ts)
    except (TypeError, ValueError):
        return None
    if v > 1e11:  # 毫秒级时间戳转为秒
        v /= 1000.0
    return v


def format_date(start_time: Any) -> str:
    sec = to_unix_seconds(start_time)
    if sec is None or sec <= 0:
        return "-"
    return datetime.fromtimestamp(sec, tz=CST).strftime("%Y-%m-%d")


def iter_teams(raw_teams: Any) -> list[dict[str, Any]]:
    if isinstance(raw_teams, list):
        return [t for t in raw_teams if isinstance(t, dict)]
    if isinstance(raw_teams, dict):
        out: list[dict[str, Any]] = []
        for tid, t in raw_teams.items():
            if isinstance(t, dict):
                if "id" not in t:
                    t = {**t, "id": str(tid)}
                out.append(t)
        return out
    return []


def load_org_map(contest_path: str, cfg: dict[str, Any]) -> dict[str, str]:
    orgs_cfg = cfg.get("organizations")
    raw_orgs: Any = None
    if isinstance(orgs_cfg, dict) and isinstance(orgs_cfg.get("url"), str):
        rel = orgs_cfg["url"].lstrip("/")
        try:
            raw_orgs = fetch_json(f"{DATA_HOST}{contest_path}/{rel}")
        except Exception:
            raw_orgs = None
    elif isinstance(orgs_cfg, (list, dict)):
        raw_orgs = orgs_cfg

    mapping: dict[str, str] = {}
    if isinstance(raw_orgs, list):
        for item in raw_orgs:
            if isinstance(item, dict) and item.get("id") is not None:
                mapping[str(item["id"])] = pick_text(item.get("name"))
    elif isinstance(raw_orgs, dict):
        for oid, item in raw_orgs.items():
            if isinstance(item, dict):
                mapping[str(oid)] = pick_text(item.get("name"))
            else:
                mapping[str(oid)] = pick_text(item)
    return mapping


def get_team_org(team: dict[str, Any], org_map: dict[str, str]) -> str:
    if team.get("organization"):
        return pick_text(team["organization"])
    oid = team.get("organization_id")
    if oid is not None and str(oid) in org_map:
        return org_map[str(oid)]
    return ""


def get_team_groups(team: dict[str, Any]) -> list[str]:
    grp = team.get("group")
    if isinstance(grp, str):
        return [grp]
    if isinstance(grp, list):
        return [str(g) for g in grp]
    if team.get("unofficial"):
        return ["unofficial"]
    if team.get("official"):
        return ["official"]
    return ["official"]


def match_team(
    team: dict[str, Any],
    team_names: set[str],
    organizations: set[str],
    org_map: dict[str, str],
) -> bool:
    name = pick_text(team.get("name"))
    if name not in team_names:
        return False
    if not organizations:
        return True
    org = get_team_org(team, org_map)
    if not org:
        return True  # 榜单未提供学校字段时不误杀
    return org in organizations


def primary_group(groups: list[str], medal_cfg: Any) -> str:
    if "unofficial" in groups:
        return "unofficial"
    if isinstance(medal_cfg, dict):
        for g in groups:
            if g in medal_cfg:
                return g
    if "official" in groups:
        return "official"
    return groups[0] if groups else "official"


def compute_award(rank: int, total: int, group: str, medal_cfg: Any) -> tuple[str, str]:
    if group == "unofficial":
        return "unofficial", AWARD_BADGES["unofficial"]
    g = s = b = 0
    if isinstance(medal_cfg, dict):
        sub = medal_cfg.get(group) or medal_cfg.get("official")
        if isinstance(sub, dict):
            g = int(sub.get("gold", 0) or 0)
            s = int(sub.get("silver", 0) or 0)
            b = int(sub.get("bronze", 0) or 0)
        elif medal_cfg == {"preset": "icpc"} or sub == "icpc":
            g = math.ceil(total * 0.1)
            s = math.ceil(total * 0.2)
            b = math.ceil(total * 0.3)
    elif medal_cfg == "icpc":
        g = math.ceil(total * 0.1)
        s = math.ceil(total * 0.2)
        b = math.ceil(total * 0.3)

    if g + s + b == 0:
        return "other", "-"
    if rank <= g:
        return "gold", AWARD_BADGES["gold"]
    if rank <= g + s:
        return "silver", AWARD_BADGES["silver"]
    if rank <= g + s + b:
        return "bronze", AWARD_BADGES["bronze"]
    return "honorable", AWARD_BADGES["honorable"]


def evaluate_contest(
    contest_path: str,
    team_names: set[str],
    organizations: set[str],
) -> list[dict[str, Any]]:
    path = normalize_contest_path(contest_path)
    cfg = fetch_json(f"{DATA_HOST}{path}/config.json")
    raw_teams = fetch_json(f"{DATA_HOST}{path}/team.json")
    teams = iter_teams(raw_teams)
    org_map = load_org_map(path, cfg)

    matched = [t for t in teams if match_team(t, team_names, organizations, org_map)]
    if not matched:
        return []

    runs = fetch_json(f"{DATA_HOST}{path}/run.json")
    options = cfg.get("options") if isinstance(cfg.get("options"), dict) else {}
    unit = options.get("submission_timestamp_unit", "second")
    div = UNIT_DIV.get(unit, 1.0)
    penalty_sec = int(cfg.get("penalty", 1200))
    calc_penalty = options.get("calculation_of_penalty", "in_minutes")

    # 按提交时间排序，确保同一题先 AC 后的提交不再计入罚时
    runs_sorted = sorted(
        runs,
        key=lambda r: (r.get("timestamp", 0), str(r.get("id", ""))),
    )

    state: dict[str, dict[str, Any]] = {}
    for t in teams:
        tid = str(t["id"])
        state[tid] = {"solved": {}, "wrong": {}, "team": t}

    for r in runs_sorted:
        tid = str(r.get("team_id", ""))
        if tid not in state:
            continue
        pid = str(r.get("problem_id", ""))
        st = str(r.get("status", "")).upper()
        if pid in state[tid]["solved"]:
            continue
        if st in ACCEPTED_STATUSES:
            ts_sec = float(r.get("timestamp", 0)) / div
            wrong = state[tid]["wrong"].get(pid, 0)
            if calc_penalty == "in_minutes":
                pen = int(ts_sec // 60) * 60 + wrong * penalty_sec
            else:
                pen = int(ts_sec) + wrong * penalty_sec
            state[tid]["solved"][pid] = pen
        elif st not in NON_PENALTY_STATUSES:
            state[tid]["wrong"][pid] = state[tid]["wrong"].get(pid, 0) + 1

    contest_name = pick_text(cfg.get("contest_name")) or path.strip("/")
    date_str = format_date(cfg.get("start_time"))
    total_problems = len(cfg.get("problems") or cfg.get("problem_id") or [])
    medal_cfg = cfg.get("medal")
    board_url = f"{BOARD_HOST}{path}"

    results: list[dict[str, Any]] = []
    for target in matched:
        tid = str(target["id"])
        groups = get_team_groups(target)
        grp = primary_group(groups, medal_cfg)

        # 在同组队伍中排名（若为打星队，则按全场含打星估算相对位置，但标明打星）
        pool: list[tuple[int, int, str]] = []
        for other_tid, s in state.items():
            other_groups = get_team_groups(s["team"])
            if grp == "unofficial" or grp in other_groups:
                solved_cnt = len(s["solved"])
                total_pen = sum(s["solved"].values())
                pool.append((-solved_cnt, total_pen, other_tid))
        pool.sort()

        rank = 0
        prev_key: tuple[int, int] | None = None
        for idx, (neg_sol, pen, other_tid) in enumerate(pool, 1):
            key = (neg_sol, pen)
            if key != prev_key:
                rank = idx
                prev_key = key
            if other_tid == tid:
                solved_cnt = -neg_sol
                pen_min = pen // 60
                award_key, award_text = compute_award(rank, len(pool), grp, medal_cfg)
                solved_str = (
                    f"{solved_cnt} / {total_problems}" if total_problems else str(solved_cnt)
                )
                rank_str = f"{rank} / {len(pool)}"
                results.append(
                    {
                        "date": date_str,
                        "name": contest_name,
                        "team": pick_text(target.get("name")),
                        "solved": solved_str,
                        "penalty": pen_min,
                        "rank": rank_str,
                        "award_key": award_key,
                        "award": award_text,
                        "url": board_url,
                        "path": path,
                    }
                )
                break

    return results


def discover_contests(
    team_names: set[str],
    organizations: set[str],
    since_year: int | None = None,
    include_warmup: bool = False,
    workers: int = 12,
) -> list[str]:
    print("正在拉取 XCPCIO 全量赛事索引...", file=sys.stderr)
    index = fetch_json(f"{DATA_HOST}/index/contest_list.json")

    candidates: list[str] = []

    def walk(obj: Any) -> None:
        if not isinstance(obj, dict):
            return
        if "board_link" in obj:
            link = normalize_contest_path(str(obj["board_link"]))
            if not include_warmup and "warmup" in link.lower():
                return
            if since_year is not None:
                cfg = obj.get("config") if isinstance(obj.get("config"), dict) else {}
                sec = to_unix_seconds(cfg.get("start_time"))
                if sec is not None:
                    year = datetime.fromtimestamp(sec, tz=CST).year
                    if year < since_year:
                        return
            candidates.append(link)
            return
        for v in obj.values():
            walk(v)

    walk(index)
    print(f"待扫描赛事数：{len(candidates)}，正在并发检查参赛队伍...", file=sys.stderr)

    def check_one(path: str) -> str | None:
        try:
            raw_teams = fetch_json(f"{DATA_HOST}{path}/team.json", timeout=10.0)
        except Exception:
            return None
        teams = iter_teams(raw_teams)
        # 先按队名快速过滤，命中后再核对学校，避免每场都拉 config/organizations
        name_hits = [t for t in teams if pick_text(t.get("name")) in team_names]
        if not name_hits:
            return None
        if not organizations:
            return path
        try:
            cfg = fetch_json(f"{DATA_HOST}{path}/config.json", timeout=10.0)
            org_map = load_org_map(path, cfg)
        except Exception:
            org_map = {}
        for t in name_hits:
            if match_team(t, team_names, organizations, org_map):
                return path
        return None

    found: list[str] = []
    with ThreadPoolExecutor(max_workers=workers) as ex:
        futures = {ex.submit(check_one, p): p for p in candidates}
        for fut in as_completed(futures):
            hit = fut.result()
            if hit:
                print(f"  命中赛事：{hit}", file=sys.stderr)
                found.append(hit)
    return sorted(set(found))


def normalize_manual(entry: dict[str, Any]) -> dict[str, Any]:
    award = str(entry.get("award", "-")).strip()
    award_key = str(entry.get("award_key", "")).strip().lower()
    if not award_key:
        if "金" in award or "gold" in award.lower():
            award_key = "gold"
        elif "银" in award or "silver" in award.lower():
            award_key = "silver"
        elif "铜" in award or "bronze" in award.lower():
            award_key = "bronze"
        elif "打星" in award:
            award_key = "unofficial"
        else:
            award_key = "other"
    return {
        "date": str(entry.get("date", "-")),
        "name": str(entry.get("name", "")),
        "solved": str(entry.get("solved", "-")),
        "penalty": entry.get("penalty", "-"),
        "rank": str(entry.get("rank", "-")),
        "award_key": award_key,
        "award": award,
        "url": str(entry.get("url", "")).strip(),
    }


def render_markdown(records: list[dict[str, Any]]) -> str:
    records_sorted = sorted(records, key=lambda r: (r["date"], r["name"]), reverse=True)
    gold = sum(1 for r in records_sorted if r["award_key"] == "gold")
    silver = sum(1 for r in records_sorted if r["award_key"] == "silver")
    bronze = sum(1 for r in records_sorted if r["award_key"] == "bronze")

    summary_parts = [f"共 **{len(records_sorted)}** 场正式赛"]
    if gold:
        summary_parts.append(f"🥇 金牌 **{gold}**")
    if silver:
        summary_parts.append(f"🥈 银牌 **{silver}**")
    if bronze:
        summary_parts.append(f"🥉 铜牌 **{bronze}**")

    today = datetime.now(tz=CST).strftime("%Y-%m-%d")
    lines = [
        f"> {' · '.join(summary_parts)}（数据来源：[XCPCIO Board]({BOARD_HOST})，更新于 {today}）",
        "",
        "| 日期 | 赛事名称 | 过题 | 罚时 | 排名 | 奖项 |",
        "| :---: | :--- | :---: | :---: | :---: | :---: |",
    ]
    for r in records_sorted:
        title = f"[{r['name']}]({r['url']})" if r.get("url") else r["name"]
        lines.append(
            f"| {r['date']} | {title} | {r['solved']} | {r['penalty']} | {r['rank']} | {r['award']} |"
        )
    return "\n".join(lines)


def update_readme(readme_path: Path, block: str) -> None:
    text = readme_path.read_text(encoding="utf-8")
    pattern = re.compile(
        re.escape(START_MARKER) + r".*?" + re.escape(END_MARKER),
        re.DOTALL,
    )
    replacement = f"{START_MARKER}\n{block}\n{END_MARKER}"
    if not pattern.search(text):
        raise SystemExit(
            f"错误：{readme_path} 中未找到 {START_MARKER} ... {END_MARKER} 标记区间。"
        )
    new_text = pattern.sub(replacement, text, count=1)
    readme_path.write_text(new_text, encoding="utf-8")


def main() -> int:
    parser = argparse.ArgumentParser(description="从 XCPCIO 榜单更新 README 队伍战绩")
    parser.add_argument("--config", type=Path, default=DEFAULT_CONFIG, help="配置文件路径")
    parser.add_argument("--readme", type=Path, default=DEFAULT_README, help="README 路径")
    parser.add_argument(
        "--discover",
        action="store_true",
        help="扫描 XCPCIO 全量榜单自动发现新比赛并写入配置文件",
    )
    parser.add_argument(
        "--since",
        type=int,
        default=None,
        help="配合 --discover 使用，仅扫描指定年份及以后的赛事（如 --since 2025）",
    )
    parser.add_argument(
        "--include-warmup",
        action="store_true",
        help="配合 --discover 使用，同时扫描热身赛",
    )
    parser.add_argument("--dry-run", action="store_true", help="仅打印结果，不修改 README")
    args = parser.parse_args()

    cfg = json.loads(args.config.read_text(encoding="utf-8"))
    team_names = {str(x).strip() for x in cfg.get("team_names", []) if str(x).strip()}
    organizations = {
        str(x).strip() for x in cfg.get("organizations", []) if str(x).strip()
    }
    contests = [normalize_contest_path(str(c)) for c in cfg.get("contests", [])]

    if not team_names:
        raise SystemExit("错误：records.json 中的 team_names 不能为空。")

    if args.discover:
        discovered = discover_contests(
            team_names,
            organizations,
            since_year=args.since,
            include_warmup=args.include_warmup,
        )
        merged = list(dict.fromkeys(contests + discovered))
        if merged != contests:
            contests = merged
            cfg["contests"] = contests
            if not args.dry_run:
                args.config.write_text(
                    json.dumps(cfg, ensure_ascii=False, indent=2) + "\n",
                    encoding="utf-8",
                )
                print(f"已将新发现的赛事写入 {args.config.name}", file=sys.stderr)

    records: list[dict[str, Any]] = []
    with ThreadPoolExecutor(max_workers=min(8, max(1, len(contests)))) as ex:
        futures = {
            ex.submit(evaluate_contest, p, team_names, organizations): p
            for p in contests
        }
        for fut in as_completed(futures):
            path = futures[fut]
            try:
                hits = fut.result()
                if not hits:
                    print(f"提示：在 {path} 中未匹配到队伍 {sorted(team_names)}", file=sys.stderr)
                records.extend(hits)
            except urllib.error.URLError as e:
                print(f"警告：拉取 {path} 失败：{e}", file=sys.stderr)

    for entry in cfg.get("manual", []):
        if isinstance(entry, dict):
            records.append(normalize_manual(entry))

    md = render_markdown(records)
    if args.dry_run:
        print(md)
        return 0

    update_readme(args.readme, md)
    print(f"已更新 {args.readme.name}（共 {len(records)} 条战绩）。", file=sys.stderr)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
