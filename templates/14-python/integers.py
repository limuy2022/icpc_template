import sys
from math import comb, gcd, isqrt, lcm

if hasattr(sys, "set_int_max_str_digits"):
    sys.set_int_max_str_digits(0)

n = int(sys.stdin.buffer.readline())
# 三参数 pow 在乘法过程中取模，避免先构造巨大的完整幂。
print(pow(n, 100, 10**9 + 7))
print(isqrt(n), gcd(n, 12), lcm(n, 12))
print(comb(n, 2))
