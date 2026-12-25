#!/usr/bin/env python3
import argparse
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
import json
from pathlib import Path
import subprocess
import sys
import tempfile
from urllib.parse import parse_qs, urlparse
import webbrowser

from catalog import TOC_CAPACITY, metadata

ROOT = Path(__file__).resolve().parent
CHAPTERS_DIR = ROOT / "chapters"
PROFILES_DIR = ROOT / "profiles"


def scan_catalog():
    chapters = []
    for ch in sorted(CHAPTERS_DIR.glob("[0-9][0-9]-*.md")):
        pages = []
        in_code = False
        for line in ch.read_text(encoding="utf-8").splitlines():
            if line.startswith("```"):
                in_code = not in_code
            elif not in_code and line.startswith("# "):
                pages.append(line[2:].strip())
        chapters.append({"name": ch.name, "pages": pages})
    return chapters


def list_profiles():
    if not PROFILES_DIR.is_dir():
        return []
    return sorted(p.name for p in PROFILES_DIR.glob("*.json"))


def safe_profile_path(name: str) -> Path:
    clean = Path(name).name
    if not clean.endswith(".json"):
        clean += ".json"
    if not clean or clean in (".json", "..json"):
        raise ValueError("无效的配置文件名")
    return PROFILES_DIR / clean


HTML = r"""<!doctype html>
<html lang="zh-CN">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>ICPC 模板构建器</title>
<style>
  :root {
    --bg: #f6f8fa; --card: #ffffff; --border: #d8dee4; --text: #1f2328;
    --muted: #656d76; --accent: #0969da; --accent-hover: #0550ae;
    --ok: #1a7f37; --err: #cf222e; --soft: #eef4ff;
  }
  * { box-sizing: border-box; }
  body {
    margin: 0; font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", "Microsoft YaHei", sans-serif;
    background: var(--bg); color: var(--text); line-height: 1.5;
  }
  header {
    position: sticky; top: 0; z-index: 10; background: var(--card);
    border-bottom: 1px solid var(--border); padding: 12px 24px;
    display: flex; flex-wrap: wrap; align-items: center; gap: 12px; justify-content: space-between;
  }
  .title { font-size: 18px; font-weight: 700; display: flex; align-items: center; gap: 10px; }
  .badge {
    font-size: 13px; font-weight: 600; padding: 4px 10px; border-radius: 999px;
    background: var(--soft); color: var(--accent);
  }
  .bar { display: flex; flex-wrap: wrap; gap: 8px; align-items: center; }
  input, select, button {
    font: inherit; font-size: 13px; border-radius: 6px; border: 1px solid var(--border);
    padding: 6px 10px; background: #fff; color: var(--text);
  }
  button { cursor: pointer; font-weight: 500; }
  button:hover { background: #f3f4f6; }
  button.primary { background: var(--accent); color: #fff; border-color: var(--accent); }
  button.primary:hover { background: var(--accent-hover); }
  button:disabled { opacity: 0.6; cursor: wait; }
  main { max-width: 1120px; margin: 18px auto 48px; padding: 0 20px; }
  .panel {
    background: var(--card); border: 1px solid var(--border); border-radius: 10px;
    padding: 14px 16px; margin-bottom: 14px;
  }
  .grid-meta { display: grid; grid-template-columns: 1fr 1.3fr 1fr 1fr; gap: 10px; }
  .field label { display: block; font-size: 12px; color: var(--muted); margin-bottom: 4px; }
  .field input, .field select { width: 100%; }
  .toolbar {
    display: flex; flex-wrap: wrap; gap: 8px; align-items: center; justify-content: space-between;
    margin-top: 12px; padding-top: 12px; border-top: 1px solid var(--border);
  }
  .search { min-width: 240px; flex: 1; max-width: 380px; }
  .chapter {
    background: var(--card); border: 1px solid var(--border); border-radius: 10px;
    margin-bottom: 10px; overflow: hidden;
  }
  .ch-head {
    display: flex; align-items: center; gap: 10px; padding: 10px 14px;
    background: #fafbfc; border-bottom: 1px solid var(--border); user-select: none;
  }
  .ch-head.collapsed { border-bottom: none; }
  .ch-name { font-weight: 600; font-size: 14px; flex: 1; cursor: pointer; }
  .ch-count { font-size: 12px; color: var(--muted); }
  .ch-toggle { font-size: 12px; color: var(--muted); cursor: pointer; padding: 2px 6px; }
  .pages {
    display: grid; grid-template-columns: repeat(auto-fill, minmax(310px, 1fr));
    gap: 6px 14px; padding: 10px 16px;
  }
  .pages.hidden { display: none; }
  .page-item {
    display: flex; align-items: center; gap: 8px; font-size: 13px; cursor: pointer;
    padding: 3px 4px; border-radius: 4px;
  }
  .page-item:hover { background: var(--soft); }
  .page-item.filtered { display: none; }
  #status {
    margin-top: 10px; font-size: 13px; white-space: pre-wrap; padding: 10px 12px;
    border-radius: 8px; display: none; font-family: ui-monospace, SFMono-Regular, monospace;
  }
  #status.ok { display: block; background: #dafbe1; color: var(--ok); border: 1px solid #aceebb; }
  #status.err { display: block; background: #ffebe9; color: var(--err); border: 1px solid #ffcecb; }
  @media (max-width: 760px) { .grid-meta { grid-template-columns: 1fr; } }
</style>
</head>
<body>
<header>
  <div class="title">
    <span>ICPC 模板 PDF 构建器</span>
    <span class="badge" id="counter">加载中…</span>
  </div>
  <div class="bar">
    <select id="profileSelect"><option value="">-- 选择预设 --</option></select>
    <button onclick="loadSelectedProfile()">加载预设</button>
    <button onclick="saveProfile()">保存为 JSON</button>
    <button class="primary" id="buildBtn" onclick="buildPdf()">一键编译 PDF</button>
  </div>
</header>
<main>
  <div class="panel">
    <div class="grid-meta">
      <div class="field">
        <label>预设文件名（保存在 profiles/）</label>
        <input id="profileName" value="custom.json" placeholder="例如 cacc.json">
      </div>
      <div class="field">
        <label>输出 PDF 路径（相对仓库根目录）</label>
        <input id="outputPath" value="output/pdf/ICPC-Template.pdf">
      </div>
      <div class="field">
        <label>PDF 文档标题</label>
        <input id="docTitle" value="ICPC Template">
      </div>
      <div class="field">
        <label>保存模式</label>
        <select id="saveMode">
          <option value="exclude">反选黑名单（新增章节自动纳入）</option>
          <option value="include">白名单（仅含已勾选）</option>
        </select>
      </div>
    </div>
    <div class="toolbar">
      <input class="search" id="search" placeholder="搜索题意或算法（如破墙、不同子串、NTT）" oninput="applyFilter()">
      <div class="bar">
        <button onclick="selectAll(true)">全选</button>
        <button onclick="selectAll(false)">清空</button>
        <button onclick="toggleAll(false)">全部展开</button>
        <button onclick="toggleAll(true)">全部折叠</button>
      </div>
    </div>
    <div id="deps" hidden>
      <span id="missing"></span>
      <button onclick="addDependencies()">补齐依赖</button>
    </div>
    <div id="status"></div>
  </div>
  <div id="tree"></div>
</main>
<script>
let catalog = [], keywords = {}, deps = {}, capacity, missing = [];
let selected = {}; // chapterName -> Set(pageTitles)

async function init() {
  const res = await fetch('/api/catalog');
  const data = await res.json();
  catalog = data.chapters;
  keywords = data.keywords;
  deps = data.dependencies;
  capacity = data.capacity;
  refreshProfileList(data.profiles);
  for (const ch of catalog) selected[ch.name] = new Set(ch.pages);
  renderTree();
  updateCounter();
}

function refreshProfileList(profiles) {
  const sel = document.getElementById('profileSelect');
  const cur = sel.value;
  sel.innerHTML = '<option value="">-- 选择预设 --</option>';
  for (const p of profiles) {
    const opt = document.createElement('option');
    opt.value = opt.textContent = p;
    sel.appendChild(opt);
  }
  if (profiles.includes(cur)) sel.value = cur;
}

function renderTree() {
  const root = document.getElementById('tree');
  root.innerHTML = '';
  for (const ch of catalog) {
    const card = document.createElement('div');
    card.className = 'chapter';
    card.dataset.chapter = ch.name;

    const head = document.createElement('div');
    head.className = 'ch-head';

    const cb = document.createElement('input');
    cb.type = 'checkbox';
    cb.dataset.chCb = ch.name;
    cb.onchange = () => {
      selected[ch.name] = cb.checked ? new Set(ch.pages) : new Set();
      syncChapterUI(ch.name);
      updateCounter();
    };

    const nameEl = document.createElement('span');
    nameEl.className = 'ch-name';
    nameEl.textContent = ch.name;

    const cntEl = document.createElement('span');
    cntEl.className = 'ch-count';
    cntEl.dataset.chCnt = ch.name;

    const tog = document.createElement('span');
    tog.className = 'ch-toggle';
    tog.textContent = '收起';

    const list = document.createElement('div');
    list.className = 'pages';

    const flip = () => {
      const hidden = list.classList.toggle('hidden');
      head.classList.toggle('collapsed', hidden);
      tog.textContent = hidden ? '展开' : '收起';
    };
    nameEl.onclick = flip;
    tog.onclick = flip;

    for (const title of ch.pages) {
      const label = document.createElement('label');
      label.className = 'page-item';
      label.dataset.text = ([ch.name, title, ...keywords[title]].join(' ')).toLowerCase();
      const pcb = document.createElement('input');
      pcb.type = 'checkbox';
      pcb.dataset.page = title;
      pcb.onchange = () => {
        if (pcb.checked) selected[ch.name].add(title);
        else selected[ch.name].delete(title);
        syncChapterUI(ch.name);
        updateCounter();
      };
      const span = document.createElement('span');
      span.textContent = title;
      label.append(pcb, span);
      list.appendChild(label);
    }

    head.append(cb, nameEl, cntEl, tog);
    card.append(head, list);
    root.appendChild(card);
    syncChapterUI(ch.name);
  }
}

function syncChapterUI(chName) {
  const ch = catalog.find(c => c.name === chName);
  const set = selected[chName] || new Set();
  const card = document.querySelector(`.chapter[data-chapter="${CSS.escape(chName)}"]`);
  if (!card) return;
  const cb = card.querySelector(`input[data-ch-cb]`);
  cb.checked = set.size === ch.pages.length && ch.pages.length > 0;
  cb.indeterminate = set.size > 0 && set.size < ch.pages.length;
  card.querySelector(`span[data-ch-cnt]`).textContent = `${set.size} / ${ch.pages.length} 页`;
  for (const pcb of card.querySelectorAll('input[data-page]')) {
    pcb.checked = set.has(pcb.dataset.page);
  }
}

function updateCounter() {
  let content = 0, tocRows = 0, lastTitle = null;
  for (const ch of catalog) {
    const set = selected[ch.name] || new Set();
    for (const title of ch.pages) {
      if (!set.has(title)) continue;
      content++;
      if (!(title.endsWith('（续）') && lastTitle === title.slice(0, -3))) {
        tocRows++;
        lastTitle = title;
      }
    }
  }
  const toc = content > 0 ? Math.max(1, Math.ceil(tocRows / capacity)) : 0;
  const total = content + toc;
  document.getElementById('counter').textContent =
    `正文 ${content} 页 + 目录 ${toc} 页 = 共 ${total} 页 · 双面 ${Math.ceil(total / 2)} 张`;
  const have = new Set(Object.values(selected).flatMap(s => [...s]));
  const needed = new Set(have);
  // Set 的迭代会访问新加入的元素，直到依赖全部找齐。
  for (const title of needed) for (const dep of deps[title]) needed.add(dep);
  missing = [...needed].filter(title => !have.has(title));
  document.getElementById('deps').hidden = !missing.length;
  document.getElementById('missing').textContent = '缺少依赖页 ' + missing.join('、');
}

function addDependencies() {
  for (const ch of catalog) {
    for (const title of ch.pages) if (missing.includes(title)) selected[ch.name].add(title);
    syncChapterUI(ch.name);
  }
  updateCounter();
}

function selectAll(flag) {
  for (const ch of catalog) {
    selected[ch.name] = flag ? new Set(ch.pages) : new Set();
    syncChapterUI(ch.name);
  }
  updateCounter();
}

function toggleAll(collapse) {
  for (const card of document.querySelectorAll('.chapter')) {
    const list = card.querySelector('.pages');
    const head = card.querySelector('.ch-head');
    const tog = card.querySelector('.ch-toggle');
    list.classList.toggle('hidden', collapse);
    head.classList.toggle('collapsed', collapse);
    tog.textContent = collapse ? '展开' : '收起';
  }
}

function applyFilter() {
  const q = document.getElementById('search').value.trim().toLowerCase();
  for (const card of document.querySelectorAll('.chapter')) {
    let any = false;
    for (const item of card.querySelectorAll('.page-item')) {
      const hit = !q || item.dataset.text.includes(q);
      item.classList.toggle('filtered', !hit);
      if (hit) any = true;
    }
    card.style.display = any ? '' : 'none';
    if (q && any) {
      card.querySelector('.pages').classList.remove('hidden');
      card.querySelector('.ch-head').classList.remove('collapsed');
      card.querySelector('.ch-toggle').textContent = '收起';
    }
  }
}

function exportConfig() {
  const mode = document.getElementById('saveMode').value;
  const base = {
    title: document.getElementById('docTitle').value.trim() || 'ICPC Template',
    output: document.getElementById('outputPath').value.trim() || 'output/pdf/ICPC-Template.pdf',
  };
  if (mode === 'exclude') {
    const exclude = {};
    for (const ch of catalog) {
      const set = selected[ch.name] || new Set();
      if (set.size === ch.pages.length) continue;
      if (set.size === 0) exclude[ch.name] = '*';
      else exclude[ch.name] = ch.pages.filter(p => !set.has(p));
    }
    base.chapters = '*';
    if (Object.keys(exclude).length > 0) base.exclude = exclude;
    return base;
  }
  const chapters = {};
  for (const ch of catalog) {
    const set = selected[ch.name] || new Set();
    if (set.size === 0) continue;
    if (set.size === ch.pages.length) chapters[ch.name] = '*';
    else chapters[ch.name] = ch.pages.filter(p => set.has(p));
  }
  base.chapters = chapters;
  return base;
}

function showStatus(ok, msg) {
  const el = document.getElementById('status');
  el.className = ok ? 'ok' : 'err';
  el.textContent = msg;
}

async function loadSelectedProfile() {
  const name = document.getElementById('profileSelect').value;
  if (!name) return;
  const res = await fetch('/api/profile?name=' + encodeURIComponent(name));
  if (!res.ok) return showStatus(false, '加载失败：' + await res.text());
  const cfg = await res.json();
  document.getElementById('profileName').value = name;
  if (cfg.title) document.getElementById('docTitle').value = cfg.title;
  if (cfg.output) document.getElementById('outputPath').value = cfg.output;
  const inc = cfg.chapters === undefined ? '*' : cfg.chapters;
  const exc = cfg.exclude || {};
  document.getElementById('saveMode').value =
    (inc === '*' || cfg.exclude) ? 'exclude' : 'include';
  for (const ch of catalog) {
    let set;
    if (inc === '*' || inc === true) {
      set = new Set(ch.pages);
    } else {
      const rule = inc[ch.name];
      if (rule === '*' || rule === true) set = new Set(ch.pages);
      else if (Array.isArray(rule)) set = new Set(rule.filter(p => ch.pages.includes(p)));
      else set = new Set();
    }
    const erule = exc[ch.name];
    if (erule === '*' || erule === true) set.clear();
    else if (Array.isArray(erule)) erule.forEach(p => set.delete(p));
    selected[ch.name] = set;
    syncChapterUI(ch.name);
  }
  updateCounter();
  showStatus(true, `已加载预设：profiles/${name}`);
}

async function saveProfile() {
  const name = document.getElementById('profileName').value.trim() || 'custom.json';
  const res = await fetch('/api/save', {
    method: 'POST', headers: {'Content-Type': 'application/json'},
    body: JSON.stringify({name, config: exportConfig()}),
  });
  const data = await res.json();
  if (!res.ok) return showStatus(false, data.error || '保存失败');
  refreshProfileList(data.profiles);
  document.getElementById('profileSelect').value = data.saved_name;
  showStatus(true, `已保存配置：${data.path}\n命令行构建：uv run build.py --config ${data.path}`);
}

async function buildPdf() {
  const btn = document.getElementById('buildBtn');
  btn.disabled = true;
  showStatus(true, '正在编译 PDF，请稍候…');
  try {
    const res = await fetch('/api/build', {
      method: 'POST', headers: {'Content-Type': 'application/json'},
      body: JSON.stringify({config: exportConfig()}),
    });
    const data = await res.json();
    if (data.ok) showStatus(true, `编译成功！输出文件：${data.output}`);
    else showStatus(false, `编译失败：\n${data.error || data.stderr || data.stdout}`);
  } catch (e) {
    showStatus(false, '请求异常：' + e);
  } finally {
    btn.disabled = false;
  }
}

init();
</script>
</body>
</html>
"""


class Handler(BaseHTTPRequestHandler):
    def log_message(self, fmt, *args):
        pass

    def send_json(self, code, payload):
        body = json.dumps(payload, ensure_ascii=False).encode("utf-8")
        self.send_response(code)
        self.send_header("Content-Type", "application/json; charset=utf-8")
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        self.wfile.write(body)

    def do_GET(self):
        parsed = urlparse(self.path)
        if parsed.path == "/":
            body = HTML.encode("utf-8")
            self.send_response(200)
            self.send_header("Content-Type", "text/html; charset=utf-8")
            self.send_header("Content-Length", str(len(body)))
            self.end_headers()
            self.wfile.write(body)
        elif parsed.path == "/api/catalog":
            _, dependencies, keywords = metadata()
            self.send_json(200, {
                "chapters": scan_catalog(), "profiles": list_profiles(),
                "dependencies": {k: sorted(v) for k, v in dependencies.items()},
                "keywords": keywords, "capacity": TOC_CAPACITY,
            })
        elif parsed.path == "/api/profile":
            name = parse_qs(parsed.query).get("name", [""])[0]
            try:
                path = safe_profile_path(name)
                if not path.is_file():
                    return self.send_json(404, {"error": "预设文件不存在"})
                self.send_json(200, json.loads(path.read_text(encoding="utf-8")))
            except Exception as exc:
                self.send_json(400, {"error": str(exc)})
        else:
            self.send_json(404, {"error": "Not found"})

    def do_POST(self):
        length = int(self.headers.get("Content-Length", "0"))
        data = json.loads(self.rfile.read(length).decode("utf-8"))
        parsed = urlparse(self.path)
        if parsed.path == "/api/save":
            try:
                path = safe_profile_path(data.get("name", ""))
                PROFILES_DIR.mkdir(parents=True, exist_ok=True)
                path.write_text(
                    json.dumps(data["config"], ensure_ascii=False, indent=2) + "\n",
                    encoding="utf-8",
                )
                self.send_json(200, {
                    "saved_name": path.name,
                    "path": str(path.relative_to(ROOT)),
                    "profiles": list_profiles(),
                })
            except Exception as exc:
                self.send_json(400, {"error": str(exc)})
        elif parsed.path == "/api/build":
            cfg = data.get("config", {})
            if not cfg.get("chapters") and not cfg.get("exclude"):
                return self.send_json(400, {"ok": False, "error": "请至少勾选一页内容"})
            with tempfile.NamedTemporaryFile("w", suffix=".json", encoding="utf-8",
                                             delete=False) as tmp:
                json.dump(cfg, tmp, ensure_ascii=False, indent=2)
                tmp_path = Path(tmp.name)
            try:
                proc = subprocess.run(
                    [sys.executable, str(ROOT / "build.py"), "--config", str(tmp_path)],
                    cwd=ROOT, capture_output=True, text=True, timeout=120,
                )
                if proc.returncode == 0:
                    self.send_json(200, {"ok": True, "output": proc.stdout.strip()})
                else:
                    self.send_json(200, {
                        "ok": False, "stdout": proc.stdout, "stderr": proc.stderr,
                    })
            finally:
                tmp_path.unlink(missing_ok=True)
        else:
            self.send_json(404, {"error": "Not found"})


def main():
    parser = argparse.ArgumentParser(description="启动 ICPC 模板可视化勾选与构建 GUI")
    parser.add_argument("--port", type=int, default=8765, help="监听端口（默认 8765）")
    parser.add_argument("--no-browser", action="store_true", help="不自动打开浏览器")
    args = parser.parse_args()
    server = ThreadingHTTPServer(("127.0.0.1", args.port), Handler)
    url = f"http://127.0.0.1:{args.port}"
    print(f"GUI 已启动：{url}（按 Ctrl+C 退出）", flush=True)
    if not args.no_browser:
        webbrowser.open(url)
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        pass


if __name__ == "__main__":
    main()
