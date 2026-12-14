import os

from gen import make_case

candidate, brute = "./main", "./brute"
tc = 0

while True:
    tc += 1
    # 两个程序读取同一份输入，发现差异时保留 fail.in 以便复现。
    with open("fail.in", "w") as f:
        f.write(make_case())
    if (
        os.system(f"{candidate} < fail.in > candidate.out")
        or os.system(f"{brute} < fail.in > brute.out")
        or os.system("diff candidate.out brute.out")
    ):
        print("FAIL")
        break
    if tc % 100 == 0:
        print(f"PASS {tc}")
