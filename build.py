#!/usr/bin/env python3
import argparse
from functools import lru_cache
from io import BytesIO
import json
from pathlib import Path
import re
import shutil
import subprocess

from catalog import LOOKUP, PDF_OMITTED, SOURCE_INCLUDE, TOC_CAPACITY, metadata

from matplotlib import rcParams
from matplotlib.font_manager import FontProperties
from matplotlib.mathtext import math_to_image
from reportlab.graphics import renderPDF
from reportlab.lib.pagesizes import A4
from reportlab.pdfbase import pdfmetrics
from reportlab.pdfbase.ttfonts import TTFont, TTFError
from reportlab.pdfgen import canvas
from svglib.svglib import svg2rlg

ROOT = Path(__file__).resolve().parent
WIDTH, HEIGHT = A4
MARGIN = 36
TEXT_WIDTH = WIDTH - 2 * MARGIN
BODY = "Chinese"
MONO = "Courier"
MONO_BOLD = "Courier-Bold"
FENCE = chr(96) * 3
INLINE = re.compile(
    r"(\$[^$]+\$|\x60[^\x60]+\x60|\*\*(?:\$[^$]+\$|\x60[^\x60]+\x60|(?!\*\*).)+\*\*)"
)
SOURCE_SUFFIX = {"C++": ".cpp", "Python": ".py"}
CPP_PREAMBLE = ["#include <bits/stdc++.h>", "using namespace std;"]
CPP_MAIN = "int main() { // PDF: body"
CPP_HIDE_TAGS = ("#if __INCLUDE_LEVEL__ == 0 // PDF: hide", "// PDF: hide")
CPP_ENDHIDE_TAGS = ("#endif // PDF: endhide", "// PDF: endhide")


def register_font(path):
    if path is None:
        candidates = [
            Path("/usr/share/fonts/truetype/wqy/wqy-zenhei.ttc"),
            Path("/usr/share/fonts/windows/msyh.ttc"),
            Path("C:/Windows/Fonts/msyh.ttc"),
        ]
        if shutil.which("fc-match"):
            for family in ("Microsoft YaHei", "WenQuanYi Zen Hei", "Noto Sans SC"):
                match = subprocess.run(
                    ["fc-match", "-f", "%{file}", family],
                    capture_output=True, text=True, check=True,
                ).stdout
                if match:
                    candidates.append(Path(match))
    else:
        candidates = [path]

    for candidate in candidates:
        if candidate.is_file():
            try:
                font = TTFont(BODY, str(candidate))
            except TTFError:
                continue
            if all(ord(ch) in font.face.charWidths for ch in "算法图论"):
                pdfmetrics.registerFont(font)
                return
    raise SystemExit("找不到可嵌入的中文 TrueType 字体，请用 --font 指定字体文件。")


# clang-format 为模板外层命名空间生成带名称的结束注释。
CPP_NS_OPEN = re.compile(r"^namespace (\w+) \{$", re.MULTILINE)
CPP_NS_CLOSE = re.compile(r"^} // namespace (\w+)$", re.MULTILINE)


@lru_cache(maxsize=1)
def module_prefix():
    names = set()
    for path in (ROOT / "templates").rglob("*.cpp"):
        text = path.read_text(encoding="utf-8")
        names.update(set(CPP_NS_OPEN.findall(text)) & set(CPP_NS_CLOSE.findall(text)))
    return re.compile(r"\b(?:" + "|".join(sorted(names)) + r")::", re.ASCII)


def printable_cpp(lines):
    text = "\n".join(lines)
    modules = set(CPP_NS_OPEN.findall(text)) & set(CPP_NS_CLOSE.findall(text))
    prefix = module_prefix()
    for line in lines:
        boundary = CPP_NS_OPEN.fullmatch(line) or CPP_NS_CLOSE.fullmatch(line)
        if boundary and boundary[1] in modules:
            continue
        # 模块内部调用其他模板时保留限定，避免 init/add 等误递归。
        yield line if modules else prefix.sub("", line)


def read_cpp(source):
    lines = []
    hidden = False
    for number, line in enumerate(source.read_text(encoding="utf-8").splitlines(), 1):
        stripped = line.strip()
        if stripped in CPP_HIDE_TAGS or stripped in CPP_ENDHIDE_TAGS:
            is_hide = stripped in CPP_HIDE_TAGS
            if hidden == is_hide:
                raise SystemExit(f"{source.name}:{number} 的 PDF 隐藏标记不匹配。")
            hidden = is_hide
        elif not hidden:
            lines.append(line)
    if hidden:
        raise SystemExit(f"{source.name} 缺少 PDF: endhide 标记。")
    if lines[:2] == CPP_PREAMBLE:
        lines = lines[2:]
    lines = list(printable_cpp(lines))
    if CPP_MAIN not in lines:
        return lines
    start = lines.index(CPP_MAIN)
    if lines[-1] != "}" or any(line and not line.startswith("#include ")
                                for line in lines[:start]):
        raise SystemExit(f"{source.name} 的示例入口格式不正确。")
    return [line.removeprefix("    ") for line in lines[start + 1:-1]]


def read_catalog(owners=None):
    chapters = sorted((ROOT / "chapters").glob("[0-9][0-9]-*.md"))
    if not chapters:
        raise SystemExit("找不到章节文件：chapters/NN-*.md")
    if owners is None:
        owners, _, _ = metadata()
    catalog = []
    for chapter in chapters:
        pages = []
        code_lang = None
        for number, line in enumerate(chapter.read_text(encoding="utf-8").splitlines(), 1):
            include = SOURCE_INCLUDE.fullmatch(line) if code_lang is None else None
            if code_lang is None and (row := LOOKUP.fullmatch(line)):
                target = owners[(chapter.parent / row[3]).resolve()]
                pages[-1][1].append(("lookup", (row[1], row[2], target)))
                continue
            if include is None and code_lang in (None, "cpp"):
                line = module_prefix().sub("", line)
            if include:
                language, path = include.groups()
                source = (chapter.parent / path).resolve()
                if (source.suffix != SOURCE_SUFFIX[language]
                        or not source.is_relative_to(ROOT / "templates")
                        or not source.is_file()):
                    raise SystemExit(f"{chapter.name}:{number} 找不到模板 {path}")
                body = pages[-1][1]
                body.append(("space", ""))
                lang = "cpp" if language == "C++" else "py"
                lines = (read_cpp(source) if language == "C++" else
                         source.read_text(encoding="utf-8").splitlines())
                for source_line in lines:
                    body.append(("code", (source_line.expandtabs(4), lang)))
                body.append(("space", ""))
            elif line.startswith(FENCE):
                if code_lang is None:
                    tag = line[len(FENCE):].strip().lower()
                    code_lang = ("cpp" if tag in ("c++", "cpp", "c") else
                                 "py" if tag in ("py", "python") else "text")
                else:
                    code_lang = None
                pages[-1][1].append(("space", ""))
            elif code_lang is None and line.startswith("# "):
                pages.append((line[2:], []))
            elif code_lang is not None:
                pages[-1][1].append(("code", (line.expandtabs(4), code_lang)))
            elif line.startswith("## "):
                pages[-1][1].append(("heading", line[3:]))
            else:
                pages[-1][1].append(("text" if line else "space", line))
        if code_lang is not None:
            raise SystemExit(f"{chapter.name} 的代码块没有结束标记。")
        catalog.append((chapter.name, pages))
    return catalog


def read_pages(config=None, strict=False):
    owners, deps, _ = metadata()
    catalog = read_catalog(owners)
    if config is None:
        config = {}
    if not isinstance(config, dict):
        raise ValueError("配置应为 JSON 对象")
    inc = config.get("chapters", "*")
    exc = config.get("exclude", {})
    titles = {name: {t for t, _ in group} for name, group in catalog}
    for rules in ([exc] if inc == "*" or inc is True else [inc, exc]):
        if not isinstance(rules, dict):
            raise ValueError("chapters 或 exclude 格式错误")
        for name, rule in rules.items():
            if name not in titles:
                raise ValueError(f"未知章节 {name}")
            if isinstance(rule, list):
                unknown = set(rule) - titles[name]
                if unknown or len(rule) != len(set(rule)):
                    raise ValueError(f"{name} 标题重复或失效 {sorted(unknown)}")
            elif rule != "*" and not isinstance(rule, bool):
                raise ValueError(f"{name} 筛选规则错误")
    pages = []
    for ch_name, ch_pages in catalog:
        # 1. 白名单筛选（"*" 或省略代表全选）
        if inc == "*" or inc is True:
            picked = list(ch_pages)
        elif isinstance(inc, dict) and ch_name in inc:
            rule = inc[ch_name]
            if rule == "*" or rule is True:
                picked = list(ch_pages)
            elif isinstance(rule, list):
                wanted = set(rule)
                picked = [p for p in ch_pages if p[0] in wanted]
            else:
                picked = []
        else:
            picked = []
        # 2. 反选黑名单排除
        if picked and ch_name in exc:
            erule = exc[ch_name]
            if erule == "*" or erule is True:
                picked = []
            elif isinstance(erule, list):
                blocked = set(erule)
                picked = [p for p in picked if p[0] not in blocked]
        pages.extend(picked)
    if not pages:
        raise SystemExit("配置未选中任何页面，请检查 JSON 配置文件。")
    selected = {t for t, _ in pages}
    missing = sorted(set().union(*(deps[t] for t in selected)) - selected)
    if missing:
        message = "缺少依赖页 " + "、".join(missing)
        if strict:
            raise ValueError(message)
        import sys
        print(message, file=sys.stderr)
    if strict:
        files = {p for p in (ROOT / "templates").rglob("*") if p.suffix in (".cpp", ".py")}
        if files - owners.keys() - PDF_OMITTED:
            raise ValueError(f"未收录源码 {files - owners.keys() - PDF_OMITTED}")
        for title, body in pages:
            if not any(k != "space" for k, _ in body):
                raise ValueError(f"空白页 {title}")
    return pages


@lru_cache(maxsize=2048)
def formula(tex, size):
    tex = re.sub(r"\\mathcal\s+([A-Za-z])", r"\\mathcal{\1}", tex)
    tex = re.sub(r"\\(le|ge|ne)(?![A-Za-z])", r"\\\1q", tex)
    tex = re.sub(r"\\text\{([^}]*)\}", r"\\mathrm{\1}", tex)
    tex = re.sub(r"\\pmod\{([^}]*)\}", r"\\;(\\mathrm{mod}\\ \1)", tex)
    tex = re.sub(r"\\pmod\s+([A-Za-z0-9]+)", r"\\;(\\mathrm{mod}\\ \1)", tex)
    tex = re.sub(r"\\bmod(?![A-Za-z])", r"\\;\\mathrm{mod}\\;", tex)
    tex = re.sub(r"\\iff(?![A-Za-z])", r"\\Longleftrightarrow", tex)
    tex = re.sub(r"\\mathrel\{([^}]*)\}", r"\1", tex)
    tex = re.sub(r"\\sqrt\s+([A-Za-z0-9])", r"\\sqrt{\1}", tex)
    svg = BytesIO()
    depth = math_to_image(f"${tex}$", svg, prop=FontProperties(size=size),
                          dpi=72, format="svg")
    svg.seek(0)
    return svg2rlg(svg), depth


def inline_items(line, size, bold=False):
    for token in INLINE.split(line):
        if not token:
            continue
        if token.startswith("$") and token.endswith("$"):
            drawing, depth = formula(token[1:-1], size * 1.12)
            factor = min(1, TEXT_WIDTH / drawing.width)
            yield drawing.width * factor, (drawing, depth, factor)
        elif token.startswith("**") and token.endswith("**") and len(token) > 4:
            # 递归展开加粗块内的公式与行内代码，避免直接输出原始 $...$ / `...` 标记。
            yield from inline_items(token[2:-2], size, bold=True)
        elif token.startswith(chr(96)) and token.endswith(chr(96)):
            font = MONO_BOLD if bold else MONO
            font_size = size * 0.94
            inner = token[1:-1]
            yield pdfmetrics.stringWidth(inner, font, font_size), (inner, font, font_size, False)
        else:
            for word in re.findall(r"[A-Za-z0-9_]+|\s+|.", token):
                yield pdfmetrics.stringWidth(word, BODY, size), (word, BODY, size, bold)


def draw_inline_row(pdf, row, x, y):
    for w, item in row:
        if isinstance(item[0], str):
            value, font, zoom, bold = item
            pdf.setFont(font, zoom)
            if bold:
                pdf.saveState()
                pdf.setLineWidth(zoom * 0.035)
                pdf._code.append("2 Tr")
                pdf.drawString(x, y, value)
                pdf.restoreState()
            else:
                pdf.drawString(x, y, value)
        else:
            value, depth, factor = item
            pdf.saveState()
            pdf.translate(x, y - depth * factor)
            pdf.scale(factor, factor)
            renderPDF.draw(value, pdf, 0, 0)
            pdf.restoreState()
        x += w


def paragraph(pdf, text, y, size, leading):
    rows, row, width = [], [], 0
    for w, item in inline_items(text, size):
        if width + w > TEXT_WIDTH and row:
            rows.append(row)
            row, width = [], 0
        if not row and isinstance(item[0], str) and item[0].isspace():
            continue
        row.append((w, item))
        width += w
    if row:
        rows.append(row)
    for row in rows:
        upper, lower = size, 2
        for _, item in row:
            if not isinstance(item[0], str):
                value, depth, factor = item
                upper = max(upper, (value.height - depth) * factor)
                lower = max(lower, depth * factor)
        y -= upper
        if pdf is not None:
            draw_inline_row(pdf, row, MARGIN, y)
        y -= max(leading - upper, lower + 1)
    return y


CODE_RUN = re.compile(r"[\x00-\x7f]+|[^\x00-\x7f]+")

SYN_DEFAULT = (0.12, 0.12, 0.12)
SYN_KW = (0.0, 0.22, 0.72)
SYN_TYPE = (0.08, 0.42, 0.58)
SYN_COMMENT = (0.26, 0.48, 0.30)
SYN_STRING = (0.68, 0.12, 0.12)
SYN_NUMBER = (0.04, 0.45, 0.45)
SYN_PREPROC = (0.48, 0.12, 0.56)

CPP_KW = {
    "alignas", "alignof", "auto", "bool", "break", "case", "catch", "char",
    "class", "const", "constexpr", "continue", "decltype", "default", "delete",
    "do", "double", "else", "enum", "explicit", "extern", "false", "float",
    "for", "friend", "goto", "if", "inline", "int", "long", "mutable",
    "namespace", "new", "noexcept", "nullptr", "operator", "private",
    "protected", "public", "return", "short", "signed", "sizeof", "static",
    "struct", "switch", "template", "this", "throw", "true", "try", "typedef",
    "typename", "union", "unsigned", "using", "virtual", "void", "while",
}
CPP_TYPES = {
    "ll", "i128", "u64", "u128", "ull", "ld", "int64_t", "uint64_t", "size_t",
    "string", "string_view", "vector", "array", "pair", "tuple", "set",
    "multiset", "map", "unordered_map", "unordered_set", "queue", "deque",
    "stack", "priority_queue", "bitset", "optional", "regex", "smatch",
    "sregex_iterator", "istringstream", "stringstream", "mt19937",
    "mt19937_64", "random_device", "uniform_int_distribution",
    "uniform_real_distribution", "Point", "Circle", "Graph", "ForwardStar",
    "Rat", "Mat", "C", "HLine", "Line", "Rect", "XorBasis", "DoubleHash",
    "OrderedSet", "Heap", "HashMap", "TupleHash", "SplitMix",
}
PY_KW = {
    "False", "None", "True", "and", "as", "assert", "break", "class",
    "continue", "def", "del", "elif", "else", "except", "finally", "for",
    "from", "global", "if", "import", "in", "is", "lambda", "nonlocal", "not",
    "or", "pass", "raise", "return", "try", "while", "with", "yield",
}
PY_BUILTINS = {
    "abs", "all", "any", "dict", "enumerate", "float", "int", "len", "list",
    "map", "max", "min", "open", "pow", "print", "range", "reversed", "set",
    "sorted", "str", "sum", "tuple", "zip", "Decimal", "Fraction", "date",
    "datetime", "timedelta",
}

CPP_TOK = re.compile(
    r'(?P<comment>//.*$|/\*.*?\*/)'
    r'|(?P<string>R"\(.*?\)"|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\')'
    r'|(?P<number>\b(?:0[xX][0-9a-fA-F]+|0[bB][01]+|\d+(?:\.\d*)?(?:[eE][+-]?\d+)?)[uUlLfFqQ]*\b)'
    r'|(?P<ident>\b[A-Za-z_][A-Za-z0-9_]*\b)'
)
PY_TOK = re.compile(
    r'(?P<comment>#.*$)'
    r'|(?P<string>[fFrRbB]?"(?:\\.|[^"\\])*"|[fFrRbB]?\'(?:\\.|[^\'\\])*\')'
    r'|(?P<number>\b(?:0[xX][0-9a-fA-F]+|0[bB][01]+|\d+(?:\.\d*)?(?:[eE][+-]?\d+)?)\b)'
    r'|(?P<ident>\b[A-Za-z_][A-Za-z0-9_]*\b)'
)


def highlight_line(line, lang):
    if lang == "text" or not line:
        return [(line, SYN_DEFAULT, False)]
    if lang == "cpp" and line.lstrip().startswith("#"):
        pos = line.find("//")
        if pos != -1:
            return [(line[:pos], SYN_PREPROC, False), (line[pos:], SYN_COMMENT, False)]
        return [(line, SYN_PREPROC, False)]
    pattern = CPP_TOK if lang == "cpp" else PY_TOK
    kw_set = CPP_KW if lang == "cpp" else PY_KW
    type_set = CPP_TYPES if lang == "cpp" else PY_BUILTINS
    tokens, last = [], 0
    for m in pattern.finditer(line):
        if m.start() > last:
            tokens.append((line[last:m.start()], SYN_DEFAULT, False))
        kind, text = m.lastgroup, m.group()
        if kind == "comment":
            tokens.append((text, SYN_COMMENT, False))
        elif kind == "string":
            tokens.append((text, SYN_STRING, False))
        elif kind == "number":
            tokens.append((text, SYN_NUMBER, False))
        elif text in kw_set:
            tokens.append((text, SYN_KW, True))
        elif text in type_set:
            tokens.append((text, SYN_TYPE, False))
        else:
            tokens.append((text, SYN_DEFAULT, False))
        last = m.end()
    if last < len(line):
        tokens.append((line[last:], SYN_DEFAULT, False))
    return tokens


def code_line_width(line, size):
    return sum(
        pdfmetrics.stringWidth(run, MONO if run.isascii() else BODY, size)
        for run in CODE_RUN.findall(line)
    )


def layout(pdf, title, body, scale, numbers):
    y = paragraph(pdf, title, HEIGHT - 31, 21, 27) - 5
    max_unit = max((code_line_width(line[0], 1.0) for kind, line in body if kind == "code"), default=0.6)
    code_size = min(9.25 * scale, (TEXT_WIDTH - 10) / max(0.6, max_unit))
    if code_size < 7.5:
        raise ValueError("代码行过长，请在 Markdown 源文件中断行。")
    for i, (kind, item) in enumerate(body):
        if kind == "space":
            y -= 3 * scale
        elif kind == "code":
            line, lang = item
            y -= 10.2 * scale
            if pdf is not None:
                x = MARGIN + 10
                pdf.saveState()
                for seg, rgb, bold in highlight_line(line, lang):
                    pdf.setFillColorRGB(*rgb)
                    for run in CODE_RUN.findall(seg):
                        font = (MONO_BOLD if bold else MONO) if run.isascii() else BODY
                        pdf.setFont(font, code_size)
                        pdf.drawString(x, y + 2, run)
                        x += pdfmetrics.stringWidth(run, font, code_size)
                pdf.restoreState()
        elif kind == "lookup":
            problem, method, target = item
            number = numbers.get(target)
            size = 9.2 * scale
            y -= 18 * scale
            for value, width in ((problem, 246), (method, TEXT_WIDTH - 292)):
                if pdfmetrics.stringWidth(value, BODY, size) > width:
                    raise ValueError(f"索引文字过长 {value}")
            if pdf is not None:
                pdf.saveState()
                pdf.setFont(BODY, size)
                pdf.setFillColorRGB(.12, .17, .22)
                pdf.drawString(MARGIN, y, problem)
                pdf.setFillColorRGB(.06, .32, .42)
                pdf.drawString(MARGIN + 251, y, method)
                pdf.setFont("Helvetica-Bold", size)
                pdf.drawRightString(WIDTH - MARGIN, y, str(number) if number else "-")
                pdf.setStrokeColorRGB(.83, .87, .89)
                pdf.line(MARGIN, y - 4, WIDTH - MARGIN, y - 4)
                if number:
                    pdf.linkRect("", f"page-{number}", (MARGIN, y-4, WIDTH-MARGIN, y+11), Border="[0 0 0]")
                pdf.restoreState()
        elif kind == "heading":
            if i and body[i - 1][0] == "lookup":
                y -= 12 * scale
            y = paragraph(pdf, item, y, 13 * scale, 17 * scale) - 2
        else:
            y = paragraph(pdf, item, y, 9.6 * scale, 13 * scale)
    return y


def draw_footer(pdf, page_no, total_pages):
    pdf.setLineWidth(0.5)
    pdf.line(MARGIN, 32, WIDTH - MARGIN, 32)
    pdf.setFont(MONO, 8)
    pdf.drawString(MARGIN, 20, "ICPC / GNU C++17")
    pdf.setFont("Helvetica", 8)
    pdf.drawRightString(WIDTH - MARGIN, 20, f"{page_no} / {total_pages}")


def toc_entries(pages):
    entries = []
    for idx, (title, _) in enumerate(pages):
        if title.endswith("（续）") and entries and title[:-3] == entries[-1][0]:
            entries[-1] = (entries[-1][0], entries[-1][1], idx)
        else:
            entries.append((title, idx, idx))
    return entries


def draw_toc(pdf, pages):
    gap = 22
    col_w = (TEXT_WIDTH - gap) / 2
    y_top, y_bot, row_h = HEIGHT - 76, 44, 15.0
    rows_per_col = TOC_CAPACITY // 2
    per_page = rows_per_col * 2
    entries = toc_entries(pages)
    toc_pages = max(1, (len(entries) + per_page - 1) // per_page)
    total_pages = toc_pages + len(pages)
    font_size = 8.4
    dot_w = pdfmetrics.stringWidth(".", MONO, font_size)
    for tp in range(toc_pages):
        heading = "目录" if toc_pages == 1 else f"目录（{tp + 1}/{toc_pages}）"
        paragraph(pdf, heading, HEIGHT - 31, 20, 26)
        pdf.saveState()
        pdf.setStrokeColorRGB(0.82, 0.82, 0.82)
        pdf.setLineWidth(0.5)
        mid_x = MARGIN + col_w + gap / 2
        pdf.line(mid_x, y_bot, mid_x, y_top + 10)
        pdf.restoreState()
        chunk = entries[tp * per_page:(tp + 1) * per_page]
        for idx, (title, start_idx, end_idx) in enumerate(chunk):
            p1 = toc_pages + start_idx + 1
            p2 = toc_pages + end_idx + 1
            col = idx // rows_per_col
            row = idx % rows_per_col
            x0 = MARGIN + col * (col_w + gap)
            y = y_top - row * row_h
            num_str = str(p1) if p1 == p2 else f"{p1}-{p2}"
            num_w = pdfmetrics.stringWidth(num_str, "Helvetica-Bold", font_size)
            max_title_w = col_w - num_w - 10
            items = list(inline_items(title, font_size))
            title_w = sum(w for w, _ in items)
            if title_w > max_title_w:
                ellipsis = next(inline_items("…", font_size))
                while items and title_w + ellipsis[0] > max_title_w:
                    title_w -= items.pop()[0]
                items.append(ellipsis)
                title_w += ellipsis[0]
            draw_inline_row(pdf, items, x0, y)
            dots_space = max_title_w - title_w - 2
            if dots_space > dot_w * 2:
                pdf.saveState()
                pdf.setFillColorRGB(0.65, 0.65, 0.65)
                pdf.setFont(MONO, font_size)
                dots = "." * int(dots_space / dot_w)
                pdf.drawRightString(x0 + col_w - num_w - 4, y, dots)
                pdf.restoreState()
            pdf.setFont("Helvetica-Bold", font_size)
            pdf.drawRightString(x0 + col_w, y, num_str)
            pdf.linkRect("", f"page-{p1}", (x0, y - 2, x0 + col_w, y + 9), Border="[0 0 0]")
        key = f"toc-{tp + 1}"
        pdf.bookmarkPage(key)
        if tp == 0:
            pdf.addOutlineEntry("目录", key)
        draw_footer(pdf, tp + 1, total_pages)
        pdf.showPage()
    return toc_pages, total_pages


def build_pdf(pages, doc_title="ICPC Template"):
    rcParams["mathtext.fontset"] = "stix"
    rcParams["svg.fonttype"] = "path"
    stream = BytesIO()
    pdf = canvas.Canvas(stream, pagesize=A4, invariant=True)
    pdf.setTitle(doc_title)
    toc_pages, total_pages = draw_toc(pdf, pages)
    numbers = {t: i for i, (t, _) in enumerate(pages, toc_pages + 1)}
    for number, (title, body) in enumerate(pages, 1):
        page_no = toc_pages + number
        try:
            for scale in (1, 0.97, 0.94, 0.91, 0.88):
                if layout(None, title, body, scale, numbers) >= 43:
                    break
            else:
                raise ValueError("内容放不进一页，请压缩内容或拆分标题。")
            layout(pdf, title, body, scale, numbers)
        except ValueError as exc:
            raise SystemExit(f"第 {page_no} 页《{title}》：{exc}") from exc
        key = f"page-{page_no}"
        pdf.bookmarkPage(key)
        # PDF 书签只能使用纯文本。
        bookmark = re.sub(r"\$([^$]+)\$", r"\1", title)
        pdf.addOutlineEntry(f"{page_no}. {bookmark}", key)
        draw_footer(pdf, page_no, total_pages)
        pdf.showPage()
    pdf.save()
    return stream.getvalue()


def main():
    parser = argparse.ArgumentParser(description="从章节 Markdown 生成 ICPC 赛场模板 PDF")
    parser.add_argument("--font", type=Path, help="中文 TrueType 字体文件（TTF 或 TTC）")
    parser.add_argument("--config", type=Path, help="JSON 筛选配置文件（按章/专题页筛选）")
    parser.add_argument("-o", "--output", type=Path, help="输出 PDF 路径")
    parser.add_argument("--list", action="store_true", help="列出所有章节与专题页标题")
    parser.add_argument("--check", action="store_true", help="检查预设、索引与模板依赖")
    args = parser.parse_args()
    if args.check:
        profiles = [args.config] if args.config else sorted((ROOT / "profiles").glob("*.json"))
        for path in profiles:
            pages = read_pages(json.loads(path.read_text(encoding="utf-8")), strict=True)
            print(f"{path.name} 通过，正文 {len(pages)} 页")
        return
    if args.list:
        total = 0
        for ch_name, ch_pages in read_catalog():
            print(f"{ch_name} ({len(ch_pages)} 页)")
            for title, _ in ch_pages:
                total += 1
                print(f"  - {title}")
        print(f"合计 {total} 页正文")
        return
    config = None
    if args.config:
        config = json.loads(args.config.read_text(encoding="utf-8"))
    register_font(args.font)
    doc_title = (config or {}).get("title") or "ICPC Template"
    pages = read_pages(config)
    content = build_pdf(pages, doc_title=doc_title)
    default_out = (config or {}).get("output") or "output/pdf/ICPC-Template.pdf"
    output = args.output if args.output else Path(default_out)
    if not output.is_absolute():
        output = ROOT / output
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_bytes(content)
    print(output)


if __name__ == "__main__":
    try:
        main()
    except ValueError as exc:
        raise SystemExit(str(exc)) from exc
