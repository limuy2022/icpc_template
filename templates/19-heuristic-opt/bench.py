from concurrent.futures import ProcessPoolExecutor
import math, json, subprocess, sys, time
from pathlib import Path

BIN, TL = "./main", 2.0
CASES = sorted(Path("cases").glob("*.in"))
BASE = Path("base.json")
OPTS = sys.argv[1:sys.argv.index("--")] if "--" in sys.argv else sys.argv[1:]
EXTRA = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []


def calc_score(inp: str, out: str, err: str) -> float:
    # 按题意填写计分（若程序把分数打到 stderr 可改读 err）
    return float(out.strip().splitlines()[-1])


def run_one(path: Path):
    inp, t0 = path.read_text(), time.perf_counter()
    try:
        r = subprocess.run([BIN, *EXTRA], input=inp, text=True,
                           capture_output=True, timeout=TL)
    except subprocess.TimeoutExpired:
        return path.name, None, TL * 1000, "TLE"
    dt = (time.perf_counter() - t0) * 1000
    if r.returncode != 0:
        return path.name, None, dt, f"RE({r.returncode})"
    try:
        score = calc_score(inp, r.stdout, r.stderr)
        if math.isfinite(score):
            return path.name, score, dt, "OK"
    except (ValueError, IndexError):
        pass
    return path.name, None, dt, "INVALID"


if __name__ == "__main__":
    if not CASES:
        sys.exit("没有找到 cases/*.in")
    with ProcessPoolExecutor() as pool:
        rows = list(pool.map(run_one, CASES))
    ok = [x for x in rows if x[1] is not None]
    bad = [x for x in rows if x[1] is None]
    cur = {k: s for k, s, _, _ in ok}
    avg = sum(cur.values()) / max(1, len(cur))
    worst = min(ok, key=lambda x: x[1], default=("-", 0, 0, ""))
    slow = max(rows, key=lambda x: x[2], default=("-", 0, 0, ""))
    print(f"ok={len(ok)}/{len(rows)} avg={avg:.2f} sum={sum(cur.values()):.1f} "
          f"min={worst[1]:.2f}({worst[0]}) max_ms={slow[2]:.1f}({slow[0]})")
    if bad:
        print("FAIL:", ", ".join(f"{k}:{st}" for k, _, _, st in bad[:5]))
    # 只比较两次都成功跑出的同名样例，避免把缺失结果当作零分。
    if BASE.is_file() and cur:
        old = json.loads(BASE.read_text())
        diffs = [(cur[k] - old[k], k) for k in cur if k in old]
        if diffs:
            w = sum(d > 1e-9 for d, _ in diffs)
            l = sum(d < -1e-9 for d, _ in diffs)
            d_avg = sum(d for d, _ in diffs) / len(diffs)
            drop = min(diffs)
            print(f"vs base: avg {d_avg:+.2f} | W/T/L={w}/{len(diffs)-w-l}/{l} "
                  f"| worst_drop={drop[0]:+.2f}({drop[1]})")
    if "--save" in OPTS and not bad:
        BASE.write_text(json.dumps(cur, indent=2))
        print(f"saved baseline -> {BASE}")
