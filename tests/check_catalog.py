"""题意检索、预设筛选和跨页依赖的回归检查。"""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import build
import gui
from catalog import metadata


class CatalogTest(unittest.TestCase):
    def test_lookup(self):
        _, _, keywords = metadata()
        titles = {p for ch in gui.scan_catalog() for p in ch["pages"]}
        self.assertEqual(titles, set(keywords))
        rows = [item for _, body in build.read_pages() for kind, item in body
                if kind == "lookup"]
        self.assertTrue(rows)
        for question, method, target in rows:
            self.assertIn(question, keywords[target])
            self.assertIn(method, keywords[target])

    def test_dependencies(self):
        cfg = {"chapters": {"07-graphs.md": ["图论 · 2-SAT"]}}
        with self.assertRaisesRegex(ValueError, "强连通分量"):
            build.read_pages(cfg, strict=True)
        cfg["chapters"]["07-graphs.md"].append("图论 · 强连通分量 SCC")
        with self.assertRaisesRegex(ValueError, "链式前向星"):
            build.read_pages(cfg, strict=True)
        cfg["chapters"]["02-common.md"] = "*"
        self.assertTrue(build.read_pages(cfg, strict=True))

    def test_stale_rules(self):
        for key in ("chapters", "exclude"):
            with self.assertRaisesRegex(ValueError, "失效"):
                build.read_pages({key: {"07-graphs.md": ["旧标题"]}})

    def test_toc_continuation_merge(self):
        pages = [
            ("计算几何 · 半平面交", []),
            ("计算几何 · 半平面交（续）", []),
            ("计算几何 · 圆与切线（续）", []),
        ]
        self.assertEqual(
            build.toc_entries(pages),
            [
                ("计算几何 · 半平面交", 0, 1),
                ("计算几何 · 圆与切线（续）", 2, 2),
            ],
        )


if __name__ == "__main__":
    unittest.main()
