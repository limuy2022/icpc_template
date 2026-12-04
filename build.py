#!/usr/bin/env python3
import argparse
from functools import lru_cache
from io import BytesIO
from pathlib import Path
import re
import shutil
import subprocess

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
FENCE = chr(96) * 3
INLINE = re.compile(r"(\$[^$]+\$|\x60[^\x60]+\x60|\*\*[^*]+\*\*)")
SOURCE_INCLUDE = re.compile(r"^\[(C\+\+|Python) 源码\]\(([^)]+)\)$")
SOURCE_SUFFIX = {"C++": ".cpp", "Python": ".py"}
CPP_PREAMBLE = ["#include <bits/stdc++.h>", "using namespace std;"]
CPP_MAIN = "int main() { // PDF: body"
CPP_HIDE = "#if __INCLUDE_LEVEL__ == 0 // PDF: hide"
CPP_ENDHIDE = "#endif // PDF: endhide"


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


def read_cpp(source):
    lines = []
    hidden = False
    for number, line in enumerate(source.read_text(encoding="utf-8").splitlines(), 1):
        if line in (CPP_HIDE, CPP_ENDHIDE):
            if hidden == (line == CPP_HIDE):
                raise SystemExit(f"{source.name}:{number} 的 PDF 隐藏标记不匹配。")
            hidden = not hidden
        elif not hidden:
            lines.append(line)
    if hidden:
        raise SystemExit(f"{source.name} 缺少 PDF: endhide 标记。")
    if lines[:2] == CPP_PREAMBLE:
        lines = lines[2:]
    if CPP_MAIN not in lines:
        return lines
    start = lines.index(CPP_MAIN)
    if lines[-1] != "}" or any(line and not line.startswith("#include ")
                                for line in lines[:start]):
        raise SystemExit(f"{source.name} 的示例入口格式不正确。")
    return [line.removeprefix("    ") for line in lines[start + 1:-1]]


def read_pages():
    chapters = sorted((ROOT / "chapters").glob("[0-9][0-9]-*.md"))
    if not chapters:
        raise SystemExit("找不到章节文件：chapters/NN-*.md")
    pages = []
    for chapter in chapters:
        code = False
        for number, line in enumerate(chapter.read_text(encoding="utf-8").splitlines(), 1):
            include = SOURCE_INCLUDE.fullmatch(line) if not code else None
            if include:
                language, path = include.groups()
                source = (chapter.parent / path).resolve()
                if (source.suffix != SOURCE_SUFFIX[language]
                        or not source.is_relative_to(ROOT / "templates")
                        or not source.is_file()):
                    raise SystemExit(f"{chapter.name}:{number} 找不到模板 {path}")
                body = pages[-1][1]
                body.append(("space", ""))
                lines = (read_cpp(source) if language == "C++" else
                         source.read_text(encoding="utf-8").splitlines())
                for source_line in lines:
                    body.append(("code", source_line.expandtabs(4)))
                body.append(("space", ""))
            elif line.startswith(FENCE):
                code = not code
                pages[-1][1].append(("space", ""))
            elif not code and line.startswith("# "):
                pages.append((line[2:], []))
            elif code:
                pages[-1][1].append(("code", line.expandtabs(4)))
            elif line.startswith("## "):
                pages[-1][1].append(("heading", line[3:]))
            else:
                pages[-1][1].append(("text" if line else "space", line))
        if code:
            raise SystemExit(f"{chapter.name} 的代码块没有结束标记。")
    return pages


@lru_cache(maxsize=2048)
def formula(tex, size):
    tex = re.sub(r"\\mathcal\s+([A-Za-z])", r"\\mathcal{\1}", tex)
    tex = re.sub(r"\\(le|ge|ne)(?![A-Za-z])", r"\\\1q", tex)
    tex = re.sub(r"\\text\{([^}]*)\}", r"\\mathrm{\1}", tex)
    tex = re.sub(r"\\pmod\{([^}]*)\}", r"\\;(\\mathrm{mod}\\ \1)", tex)
    tex = re.sub(r"\\pmod\s+([A-Za-z0-9]+)", r"\\;(\\mathrm{mod}\\ \1)", tex)
    tex = re.sub(r"\\bmod(?![A-Za-z])", r"\\;\\mathrm{mod}\\;", tex)
    tex = re.sub(r"\\sqrt\s+([A-Za-z0-9])", r"\\sqrt{\1}", tex)
    svg = BytesIO()
    depth = math_to_image(f"${tex}$", svg, prop=FontProperties(size=size),
                          dpi=72, format="svg")
    svg.seek(0)
    return svg2rlg(svg), depth


def inline_items(line, size):
    for token in INLINE.split(line):
        if token.startswith("$") and token.endswith("$"):
            drawing, depth = formula(token[1:-1], size * 1.12)
            factor = min(1, TEXT_WIDTH / drawing.width)
            yield drawing.width * factor, (drawing, depth, factor)
        else:
            code = token.startswith(chr(96)) and token.endswith(chr(96))
            bold = token.startswith("**") and token.endswith("**")
            font = MONO if code else BODY
            font_size = size * 0.94 if code else size
            inner = token[2:-2] if bold else (token[1:-1] if code else token)
            words = [inner] if code else re.findall(
                r"[A-Za-z0-9_]+|\s+|.", inner
            )
            for word in words:
                yield pdfmetrics.stringWidth(word, font, font_size), (word, font, font_size, bold)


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
        x = MARGIN
        if pdf is not None:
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
        y -= max(leading - upper, lower + 1)
    return y


CODE_RUN = re.compile(r"[\x00-\x7f]+|[^\x00-\x7f]+")


def code_line_width(line, size):
    return sum(
        pdfmetrics.stringWidth(run, MONO if run.isascii() else BODY, size)
        for run in CODE_RUN.findall(line)
    )


def layout(pdf, title, body, scale):
    y = paragraph(pdf, title, HEIGHT - 31, 21, 27) - 5
    max_unit = max((code_line_width(line, 1.0) for kind, line in body if kind == "code"), default=0.6)
    code_size = min(9.25 * scale, (TEXT_WIDTH - 10) / max(0.6, max_unit))
    if code_size < 7.5:
        raise ValueError("代码行过长，请在 Markdown 源文件中断行。")
    for kind, line in body:
        if kind == "space":
            y -= 3 * scale
        elif kind == "code":
            y -= 10.2 * scale
            if pdf is not None:
                x = MARGIN + 10
                for run in CODE_RUN.findall(line):
                    font = MONO if run.isascii() else BODY
                    pdf.setFont(font, code_size)
                    pdf.drawString(x, y + 2, run)
                    x += pdfmetrics.stringWidth(run, font, code_size)
        elif kind == "heading":
            y = paragraph(pdf, line, y, 13 * scale, 17 * scale) - 2
        else:
            y = paragraph(pdf, line, y, 9.6 * scale, 13 * scale)
    return y


def draw_footer(pdf, page_no, total_pages):
    pdf.setLineWidth(0.5)
    pdf.line(MARGIN, 32, WIDTH - MARGIN, 32)
    pdf.setFont(MONO, 8)
    pdf.drawString(MARGIN, 20, "ICPC / GNU C++17")
    pdf.setFont("Helvetica", 8)
    pdf.drawRightString(WIDTH - MARGIN, 20, f"{page_no} / {total_pages}")


def draw_toc(pdf, pages):
    gap = 22
    col_w = (TEXT_WIDTH - gap) / 2
    y_top, y_bot, row_h = HEIGHT - 76, 44, 15.0
    rows_per_col = int((y_top - y_bot) // row_h)
    per_page = rows_per_col * 2
    toc_pages = max(1, (len(pages) + per_page - 1) // per_page)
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
        chunk = pages[tp * per_page:(tp + 1) * per_page]
        for idx, (title, _) in enumerate(chunk):
            page_no = toc_pages + tp * per_page + idx + 1
            col = idx // rows_per_col
            row = idx % rows_per_col
            x0 = MARGIN + col * (col_w + gap)
            y = y_top - row * row_h
            num_str = str(page_no)
            num_w = pdfmetrics.stringWidth(num_str, "Helvetica-Bold", font_size)
            max_title_w = col_w - num_w - 10
            label = title
            while pdfmetrics.stringWidth(label, BODY, font_size) > max_title_w and len(label) > 1:
                label = label[:-1]
            if label != title:
                label = label[:-1] + "…"
            title_w = pdfmetrics.stringWidth(label, BODY, font_size)
            pdf.setFont(BODY, font_size)
            pdf.drawString(x0, y, label)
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
            pdf.linkRect("", f"page-{page_no}", (x0, y - 2, x0 + col_w, y + 9), Border="[0 0 0]")
        key = f"toc-{tp + 1}"
        pdf.bookmarkPage(key)
        if tp == 0:
            pdf.addOutlineEntry("目录", key)
        draw_footer(pdf, tp + 1, total_pages)
        pdf.showPage()
    return toc_pages, total_pages


def build_pdf(pages):
    rcParams["mathtext.fontset"] = "stix"
    rcParams["svg.fonttype"] = "path"
    stream = BytesIO()
    pdf = canvas.Canvas(stream, pagesize=A4, invariant=True)
    pdf.setTitle("ICPC Template")
    toc_pages, total_pages = draw_toc(pdf, pages)
    for number, (title, body) in enumerate(pages, 1):
        page_no = toc_pages + number
        try:
            for scale in (1, 0.97, 0.94, 0.91, 0.88):
                if layout(None, title, body, scale) >= 43:
                    break
            else:
                raise ValueError("内容放不进一页，请压缩内容或拆分标题。")
            layout(pdf, title, body, scale)
        except ValueError as exc:
            raise SystemExit(f"第 {page_no} 页《{title}》：{exc}") from exc
        key = f"page-{page_no}"
        pdf.bookmarkPage(key)
        pdf.addOutlineEntry(f"{page_no}. {title}", key)
        draw_footer(pdf, page_no, total_pages)
        pdf.showPage()
    pdf.save()
    return stream.getvalue()


def main():
    parser = argparse.ArgumentParser(description="从章节 Markdown 生成 ICPC 赛场模板 PDF")
    parser.add_argument("--font", type=Path, help="中文 TrueType 字体文件（TTF 或 TTC）")
    args = parser.parse_args()
    register_font(args.font)
    content = build_pdf(read_pages())
    output = ROOT / "output" / "pdf" / "ICPC-Template.pdf"
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_bytes(content)
    print(output)


if __name__ == "__main__":
    main()
