"""供构建器和本地 GUI 共用的源码归属、依赖和题意关键词。"""
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parent
SOURCE_INCLUDE = re.compile(r"^\[(C\+\+|Python) 源码\]\(([^)]+)\)$")
LOOKUP = re.compile(r"^- (.+?) → \[(.+)\]\((\.\./templates/[^)]+)\)$")
TOC_CAPACITY = 96
# 保留在 templates/ 中供编译与对拍复用，但从 PDF 呈现中移除的基础源码。
PDF_OMITTED = {
    (ROOT / "templates/02-common/forward-star.cpp").resolve(),
}


def metadata():
    owners, deps, keywords, rows = {}, {}, {}, []
    for chapter in sorted((ROOT / "chapters").glob("[0-9][0-9]-*.md")):
        code = False
        title = None
        for line in chapter.read_text(encoding="utf-8").splitlines():
            if line.startswith("```"):
                code = not code
            elif not code and line.startswith("# "):
                title = line[2:]
                if title in deps:
                    raise ValueError(f"重复标题 {title}")
                deps[title] = set()
                keywords[title] = []
            elif not code and (match := SOURCE_INCLUDE.fullmatch(line)):
                path = (chapter.parent / match[2]).resolve()
                if path in owners:
                    raise ValueError(f"重复收录 {path.name}")
                owners[path] = title
            elif not code and (match := LOOKUP.fullmatch(line)):
                rows.append(match.groups())
            elif not code and chapter.name == "00-index.md" and line.startswith("- "):
                raise ValueError(f"索引格式错误 {line}")
    for problem, method, path in rows:
        source = (ROOT / "chapters" / path).resolve()
        if source not in owners:
            raise ValueError(f"索引未找到源码对应页 {path}")
        keywords[owners[source]].extend([problem, method])
    for omitted in PDF_OMITTED:
        if not omitted.is_file():
            raise ValueError(f"PDF 排除项不存在 {omitted.name}")
        if omitted in owners:
            raise ValueError(f"已从 PDF 排除的源码仍被收录 {omitted.name}")
    for path, title in owners.items():
        includes = re.findall(r'^#include "([^"]+)"', path.read_text(encoding="utf-8"), re.M)
        if path.name == "stress.py":
            includes.append("gen.py")
        for inc in includes:
            dep = (path.parent / inc).resolve()
            if dep in PDF_OMITTED:
                continue
            if dep not in owners:
                raise ValueError(f"{path.name} 缺少依赖页 {inc}")
            if owners[dep] != title:
                deps[title].add(owners[dep])
    return owners, deps, keywords
