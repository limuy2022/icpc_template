import math, random, subprocess, sys
from pathlib import Path
from gen import make_case

candidate, brute = "./main", "./brute"
limit, eps = 2.0, None  # 浮点题可改 eps 为 1e-6
seed = int(sys.argv[1]) if len(sys.argv) > 1 else random.getrandbits(64)
random.seed(seed)


def run(cmd, name, data):
    # 每次都保留标准输出，超时也能查看已经写出的内容。
    with open(name, "wb") as out:
        try:
            r = subprocess.run([cmd], input=data, stdout=out, timeout=limit)
        except subprocess.TimeoutExpired:
            return "TLE " + cmd
    if r.returncode:
        return f"RE {cmd} ({r.returncode})"


def equal(a, b):
    if eps is None:
        return a == b
    # 浮点模式只适合纯数字输出，同时限制相对误差和绝对误差的比较尺度。
    x, y = a.split(), b.split()
    try:
        return len(x) == len(y) and all(
            math.isfinite(float(u)) and math.isfinite(float(v))
            and math.isclose(float(u), float(v), rel_tol=eps, abs_tol=eps)
            for u, v in zip(x, y))
    except ValueError:
        return False


tc = 0
while True:
    tc += 1
    data = make_case().encode()
    Path("fail.in").write_bytes(data)
    a, b = Path("candidate.out"), Path("brute.out")
    b.write_bytes(b"")  # 待测程序失败时不能留下上轮的参考输出
    err = run(candidate, a, data) or run(brute, b, data)
    if err or not equal(a.read_bytes(), b.read_bytes()):
        print(f"FAIL {err or 'WA'} seed={seed} case={tc}")
        sys.exit(1)
    if tc % 100 == 0:
        print(f"PASS {tc} seed={seed}", flush=True)
