from ast import literal_eval
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import os
import random
import re
import runpy
import subprocess
import sys
import tempfile


ROOT = Path(__file__).resolve().parents[1]
STANDALONE_ONLY = {
    "templates/02-common/float128.cpp",
    "templates/02-common/long-double.cpp",
}


def run(args, data="", cwd=ROOT):
    return subprocess.run(
        args, input=data, cwd=cwd, text=True, stdout=subprocess.PIPE,
        check=True, timeout=60,
    ).stdout


def check_cpp(source, scratch, sanitize=False):
    binary = scratch / f"{'san-' if sanitize else ''}{source.stem}"
    flags = [os.environ.get("CXX", "g++"), "-std=gnu++17", "-O2",
             "-fno-exceptions", "-I", str(ROOT)]
    if sanitize:
        flags += ["-fsanitize=undefined", "-fno-sanitize-recover=all"]
        if source.stem != "check-pbds":
            flags.append("-D_GLIBCXX_DEBUG")
    run(flags + [str(source), "-o", str(binary)])
    data, expected = {
        "long-double": ("3.9\n", "2.000000000000000000\n"),
        "float128": ("3.9\n", "2\n"),
    }.get(source.stem, ("", ""))
    assert run([binary], data) == expected, source


def check_coverage(standalone, comparisons):
    included = set()
    for suite in comparisons:
        for inc in re.findall(r'#include\s+"([^"]+)"', suite.read_text()):
            if inc.startswith("templates/"):
                included.add(inc)
    uncovered = []
    for path in standalone:
        rel = path.relative_to(ROOT).as_posix()
        if rel in included or rel in STANDALONE_ONLY or path.stem.endswith("-example"):
            continue
        if "// PDF: body" in path.read_text():
            continue
        uncovered.append(rel)
    assert not uncovered, f"Uncovered algorithm templates: {uncovered}"


def check_python(scratch):
    examples = {
        "integers": ("12\n", f"{pow(12, 100, 10**9 + 7)}\n3 12 12\n66\n"),
        "parse-text": (" score : -42\n", "score -42\n"),
        "parse-date": ("", "2024-02-29 30\nTrue 29\n2024-02-29\n2024-02-05\n2024-02-01\n"),
        "time-demo": ("", "2025-01-02 00:15:00\n88200\n1 00:15\n"),
        "fractions-demo": ("", "23/30 -17/30 1/15 3/20\n"
                           "True [Fraction(1, 10), Fraction(1, 4), Fraction(2, 3)]\n"
                           "-7/3\n-2 -3 -2 -2\n311/99\n"),
        "decimal-demo": ("", "1.414213562373095048801688724209698078569671875376948073176679"
                         "7379907324784621070388503875343276415727\n"
                         "0.69314718055994530942 7.38905609893065022723\n"
                         "0.666666666666666666666666666667\n2.35\n2.34\n"),
    }
    directory = ROOT / "templates/14-python"
    for name, (data, expected) in examples.items():
        assert run([sys.executable, directory / f"{name}.py"], data) == expected, name
    sg = run([sys.executable, directory / "enumerate-sg.py"]).splitlines()
    assert sg[-1] == "[0, 1, 0, 1, 2, 3, 2, 0, 1, 0, 1, 2, 3, 2, 0]"
    assert [len(items) for items in map(literal_eval, sg[:3])] == [6, 3, 9]

    stress = ROOT / "templates/13-stress"
    assert run([sys.executable, stress / "gen.py"]) == ""
    gen_copy = scratch / "gen_cli.py"
    gen_copy.write_text((stress / "gen.py").read_text().replace('return ""', "return array_case()"))
    gen_cli_out = run([sys.executable, gen_copy])
    assert gen_cli_out.endswith("\n") and not gen_cli_out.endswith("\n\n"), repr(gen_cli_out)
    generators = runpy.run_path(str(stress / "gen.py"))
    random.seed(1301)
    for _ in range(100):
        n, *values = map(int, generators["array_case"]().split())
        assert n == len(values) and all(-10 <= x <= 10 for x in values)
        n, *values = map(int, generators["permutation_case"]().split())
        assert sorted(values) == list(range(1, n + 1))
        length, word = generators["string_case"]().split()
        assert len(word) == int(length) and set(word) <= set("abc")
        header, *edges = generators["tree_case"]().splitlines()
        n = int(header)
        assert len(edges) == n - 1
        adj = {i: [] for i in range(1, n + 1)}
        for edge in edges:
            u, v = map(int, edge.split())
            assert 1 <= u <= n and 1 <= v <= n and u != v
            adj[u].append(v)
            adj[v].append(u)
        seen, stack = {1}, [1]
        while stack:
            u = stack.pop()
            for v in adj[u]:
                if v not in seen:
                    seen.add(v)
                    stack.append(v)
        assert len(seen) == n
        header, *edges = generators["graph_case"]().splitlines()
        n, m = map(int, header.split())
        pairs = {tuple(map(int, edge.split())) for edge in edges}
        assert m == len(edges) == len(pairs)
        assert all(1 <= u < v <= n for u, v in pairs)
    (scratch / "gen.py").write_text("def make_case(): return '42\\n'\n")
    for name, body in [("main", "cat"), ("brute", "echo 43")]:
        entry = scratch / name
        entry.write_text(f"#!/bin/sh\n{body}\n")
        entry.chmod(0o755)
    trial = scratch / "stress.py"
    trial.write_bytes((stress / "stress.py").read_bytes())
    def failure(reason):
        result = subprocess.run([sys.executable, trial, "42"], cwd=scratch,
                                capture_output=True, text=True, timeout=5)
        assert result.returncode == 1
        assert result.stdout == f"FAIL {reason} seed=42 case=1\n"
    failure("WA")
    assert (scratch / "fail.in").read_text() == "42\n"
    (scratch / "brute").write_text("#!/bin/sh\nexit 1\n")
    failure("RE ./brute (1)")
    (scratch / "brute").write_text("#!/bin/sh\nexec sleep 3\n")
    failure("TLE ./brute")

    # Verify templates/19-heuristic-opt/bench.py
    bench_dir = scratch / "bench"
    (bench_dir / "cases").mkdir(parents=True)
    (bench_dir / "cases/01.in").write_text("10\n")
    (bench_dir / "cases/02.in").write_text("30\n")
    main_bin = bench_dir / "main"
    main_bin.write_text("#!/bin/sh\ncat\n")
    main_bin.chmod(0o755)
    bench_script = bench_dir / "bench.py"
    bench_script.write_bytes((ROOT / "templates/19-heuristic-opt/bench.py").read_bytes())
    bench_out = run([sys.executable, bench_script, "--save"], cwd=bench_dir)
    assert bench_out.startswith("ok=2/2 avg=20.00 sum=40.0 min=10.00(01.in)"), bench_out
    assert "saved baseline" in bench_out
    bench_cmp = run([sys.executable, bench_script], cwd=bench_dir)
    assert "vs base: avg +0.00 | W/T/L=0/2/0" in bench_cmp
    (bench_dir / "cases/01.in").write_text("")
    (bench_dir / "cases/02.in").write_text("NaN")
    invalid = run([sys.executable, bench_script, "--save"], cwd=bench_dir)
    assert invalid.count("INVALID") == 2
    assert "saved baseline" not in invalid, bench_cmp
    (bench_dir / "cases/01.in").write_text("10\n")
    (bench_dir / "cases/02.in").write_text("30\n")
    (bench_dir / "base.json").unlink()
    passthrough = run([sys.executable, bench_script, "--", "--save"], cwd=bench_dir)
    assert "saved baseline" not in passthrough and not (bench_dir / "base.json").exists(), passthrough


def main():
    standalone = sorted((ROOT / "templates").rglob("*.cpp"))
    comparisons = sorted((ROOT / "tests").glob("check-*.cpp"))
    check_coverage(standalone, comparisons)
    with tempfile.TemporaryDirectory(prefix="icpc-check-") as directory:
        scratch = Path(directory)
        tasks = [(s, False) for s in standalone] + [(c, True) for c in comparisons]
        with ThreadPoolExecutor(max_workers=min(6, os.cpu_count() or 1)) as pool:
            for _ in pool.map(lambda item: check_cpp(item[0], scratch, item[1]), tasks):
                pass
        check_python(scratch)
    print(f"PASS: {len(standalone)} standalone C++, "
          f"{len(comparisons)} comparison suites (UBSan+Debug), 10 Python scripts")


if __name__ == "__main__":
    main()
