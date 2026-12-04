from concurrent.futures import ProcessPoolExecutor
from pathlib import Path
import subprocess, time

BIN = "./main"
CASES = sorted(Path("cases").glob("*.in"))


def calc_score(inp: str, out: str) -> float:
    # 按题目计分规则填写：输入样例文本与程序输出，返回该点得分
    return float(out.strip().splitlines()[-1])


def run_one(path: Path):
    inp = path.read_text()
    t0 = time.perf_counter()
    res = subprocess.run([BIN], input=inp, text=True, capture_output=True, timeout=10)
    dt = (time.perf_counter() - t0) * 1000
    if res.returncode != 0:
        return path.name, -1.0, dt
    return path.name, calc_score(inp, res.stdout), dt


if __name__ == "__main__":
    with ProcessPoolExecutor() as pool:
        rows = list(pool.map(run_one, CASES))
    scores = [s for _, s, _ in rows]
    worst = min(rows, key=lambda x: x[1])
    slowest = max(rows, key=lambda x: x[2])
    print(f"cases={len(rows)} avg={sum(scores)/max(1,len(scores)):.2f} "
          f"min={worst[1]:.2f}({worst[0]}) max_ms={slowest[2]:.1f}({slowest[0]})")
