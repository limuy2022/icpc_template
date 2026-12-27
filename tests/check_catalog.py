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
        self.assertTrue(build.read_pages(cfg, strict=True))
        cfg2 = {"chapters": {"08-counting.md": ["组合计数 · 康托展开与阶乘进制"]}}
        with self.assertRaisesRegex(ValueError, "基础、模算术与共用函数"):
            build.read_pages(cfg2, strict=True)
        cfg2["chapters"]["05-number-theory.md"] = ["数论 · 基础、模算术与共用函数"]
        with self.assertRaisesRegex(ValueError, "BIT 第 k 小"):
            build.read_pages(cfg2, strict=True)
        cfg2["chapters"]["15-data-structures.md"] = ["数据结构 · 笛卡尔树、BIT 第 k 小与二维差分"]
        self.assertTrue(build.read_pages(cfg2, strict=True))

    def test_pdf_hide_markers(self):
        root = Path(__file__).resolve().parents[1]
        mod = "\n".join(build.read_cpp(root / "templates/05-number-theory/modular-arithmetic.cpp"))
        for hidden in ("ll norm(", "ll mul_mod(", "ll pow_mod("):
            self.assertNotIn(hidden, mod)
        for kept in ("ll exgcd(", "ll inverse(", "i128 floor_div("):
            self.assertIn(kept, mod)

        fast = "\n".join(build.read_cpp(root / "templates/02-common/fast-io-ternary.cpp"))
        for hidden in ("sliding_window_min", "largest_histogram"):
            self.assertNotIn(hidden, fast)
        for kept in ("struct FastIO", "struct FastIn", "ternary_max"):
            self.assertIn(kept, fast)

        algo = "\n".join(build.read_cpp(root / "templates/01-pbds-stl/stl-algorithms.cpp"))
        for hidden in (r"\bsort\(", r"\bunique\(", r"\blower_bound\(", r"\bupper_bound\(", r"\breverse\("):
            self.assertNotRegex(algo, hidden)
        for kept in ("binary_search(", "nth_element(", "partial_sort(", "rotate(", "make_heap("):
            self.assertIn(kept, algo)

        bit = "\n".join(build.read_cpp(root / "templates/15-data-structures/fenwick.cpp"))
        for hidden in ("void init(", "void add(", "long long sum("):
            self.assertNotIn(hidden, bit)
        self.assertIn("int kth(", bit)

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
