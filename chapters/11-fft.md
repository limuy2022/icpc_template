# 多项式 · 快速傅里叶变换 FFT

- **适用问题**：大整数乘法、两数组和/差卷积（如统计 $a_i + b_j = k$ 对数）、通配符字符串匹配。
- **复杂度**：时间 $\mathcal{O}(N \log N)$，空间 $\mathcal{O}(N)$，$N \le 10^6$ 稳过。
- **用法**：直接调用 `convolution_fft(a, b)` 返回 `vector<long long>`；底层 `fft(a,n,1/-1)` 要求 n 为不超过 FFT_N 的二次幂。

## 原地迭代 FFT 与整数卷积

[C++ 源码](../templates/11-fft/fft.cpp)

[C++ 源码](../templates/11-fft/integer-convolution.cpp)

- `inv = 1` 正变换，`-1` 逆变换。卷积长度必须至少为 `len(a) + len(b) - 1` 再补为 2 的幂，否则会循环折回。
- 含负数系数用 `llround` 舍入；受长卷积浮点误差累积影响，结果超过约 $10^{14}$ 时改用 NTT 或拆系数 FFT。

# 多项式 · 快速数论变换 NTT

- **适用问题**：模 `998244353` 下的多项式乘法、生成函数计数、背包卷积（零浮点误差）。
- **复杂度**：时间 $\mathcal{O}(N \log N)$，空间 $\mathcal{O}(N)$，$N \le 10^6$ 稳过。
- **用法**：系数取模到 `[0, 998244353)` 后直接调 `convolution_ntt(a, b)`；底层 `ntt(a, 1/-1)` 要求长度是 2 的幂。

## 模 `998244353` 原地迭代 NTT 与多项式乘法

$998244353 = 119 \cdot 2^{23} + 1$，原根 $g = 3$，无浮点精度误差，适合精确模意义多项式乘法。

[C++ 源码](../templates/11-fft/ntt.cpp)

- 其他常用 NTT 模数：`1004535809`（$479 \cdot 2^{21} + 1, g = 3$）、`469762049`（$7 \cdot 2^{26} + 1, g = 3$）。
- 任意模数乘法可用三模 NTT + CRT 合并，或拆系数 FFT（$B \approx 2^{15}$）。
- 相关运算可将其中一序列反转后卷积；大整数乘法按小进制拆系数卷积后再统一进位。

# 多项式 · 快速沃尔什变换 FWT

- **适用问题**：集合幂级数 OR / AND / XOR 位运算卷积（$c_k = \sum_{i \oplus j = k} a_i b_j$），状压 DP 转移加速。
- **复杂度**：时间 $\mathcal{O}(N \log N)$，空间 $\mathcal{O}(N)$（$N = 2^k \le 2^{20}$ 稳过）。
- **用法**：对长度 $2^k$ 的 `a, b` 调 `fwt_*(a, 1)`、`fwt_*(b, 1)`，逐项相乘 `a[i] = 1LL * a[i] * b[i] % FWT_MOD`，再调 `fwt_*(a, -1)`。

[C++ 源码](../templates/11-fft/fwt.cpp)

## 高频转化套路

- **高维前缀和（SOS DP）**：求 $F[S] = \sum_{T \subseteq S} a[T]$ 直接调用一次 `fwt_or(a, 1)` 即可（求超集和 $T \supseteq S$ 调 `fwt_and(a, 1)`）。
- **子集卷积（要求 $i \mid j = k$ 且 $i \cap j = \emptyset$）**：按 `popcount` 将 $a, b$ 拆成 $n+1$ 层 $A_p, B_p$，每层做 `fwt_or(..., 1)`，点值按层做 $\mathcal{O}(n^2)$ 卷积 $C_{p+q}[s] \mathrel{+}= A_p[s] B_q[s]$，最后每层 `fwt_or(..., -1)` 并取 `C[popcount(s)][s]`，总计 $\mathcal{O}(n^2 2^n)$。
- **异或 $k$ 次幂**：求从集合选 $k$ 个数异或和为 $x$ 的方案数，直接 `fwt_xor(a, 1)` 后对每个点值做快速幂 `pow_mod(a[i], k)`，再 `fwt_xor(a, -1)`。

# 多项式 · 任意模数卷积 MTT 与多项式求逆

- **适用问题**：`convolution_mtt` 解决任意模数（如 `10^9+7` 或合数）下的多项式乘法；`poly_inv` 求模 `998244353` 下 $A(x)^{-1} \bmod x^m$（多项式除法/ln/exp 基础）。
- **复杂度**：两者均为 $\mathcal{O}(N \log N)$，$N \le 2\cdot 10^5$ 稳过。
- **用法**：任意模数乘法调 `convolution_mtt(a, b, mod)`（复用 `fft.cpp` 的 `Cpx<long double>`，补齐长度不超过 `MTT_N` 和 `FFT_N`）；多项式求逆调 `poly_inv(a, m)`（要求 `a[0] != 0`，依赖 `ntt.cpp`）。

[C++ 源码](../templates/11-fft/mtt-poly-inv.cpp)

# 多项式 · 除法、取模与对数（ln）

- **适用问题**：多项式求导、积分、带余除法取模与 $\ln A(x) \bmod x^m$。
- **复杂度**：均为 $\mathcal{O}(N \log N)$（依赖 `ntt.cpp` 与 `mtt-poly-inv.cpp`）。
- **用法**：`poly_div_mod(a, b)` 返回 `{q, r}`；`poly_ln(a, m)` 要求 `a[0] == 1`。

[C++ 源码](../templates/11-fft/poly-div-ln.cpp)

# 多项式 · 指数、开根与快速幂（exp / sqrt / pow）

- **适用问题**：牛顿迭代求 $\exp A(x)$、$\sqrt{A(x)}$ 与 $A(x)^k \bmod x^m$。
- **复杂度**：均为 $\mathcal{O}(N \log N)$（依赖 `poly-div-ln.cpp`）。
- **用法**：`poly_exp` 要求 `a[0] == 0`；`poly_sqrt` 要求 `a[0] == 1`；`poly_pow` 自动处理前导零与 `a[0] != 1`。

[C++ 源码](../templates/11-fft/poly-exp-sqrt-pow.cpp)

# 多项式 · 多点求值与快速插值

- **适用问题**：对 $m$ 个任意点一次性求 $f(x_i)$，或由 $m$ 个点值反求唯一 $m-1$ 次插值多项式。
- **复杂度**：时间 $\mathcal{O}(N \log^2 N)$，空间 $\mathcal{O}(N \log N)$。
- **用法**：依赖 `fft.cpp`、`ntt.cpp`、`mtt-poly-inv.cpp` 与 `poly-div-ln.cpp`；快速插值要求 `xs` 两两不同。

[C++ 源码](../templates/11-fft/poly-eval-interp.cpp)

# 多项式 · 平移与 Chirp Z 变换

- **适用问题**：`poly_taylor_shift` 求 $f(x+c)$；`poly_value_shift` 由 $f(0..n-1)$ 求 $f(c..c+m-1)$；`chirp_z` 求等比数列点值 $f(c^0), f(c^1), \dots, f(c^{m-1})$。
- **复杂度**：三者均为 $\mathcal{O}(N \log N)$（依赖 `ntt.cpp`）。

[C++ 源码](../templates/11-fft/poly-shift-czt.cpp)

# 多项式 · 分治 NTT、幂级数复合与拉格朗日反演

- **适用问题**：`cdq_ntt` 解决半在线卷积 $f_i = \sum_{j=1}^i f_{i-j} g_j$；`poly_comp` 计算 $f(g(x)) \bmod x^m$（Brent-Kung 分块）；`lagrange_inversion_nth` 求复合逆单项 $[x^n] f^{-1}(x)$。
- **复杂度**：分治 NTT 为 $\mathcal{O}(N \log^2 N)$；复合为 $\mathcal{O}(N \sqrt{N} \log N + N^2)$；单点拉格朗日反演为 $\mathcal{O}(N \log N)$。

[C++ 源码](../templates/11-fft/poly-cdq-comp.cpp)

# 多项式 · 线性递推（Berlekamp-Massey 与 Bostan-Mori）

## 01 · Berlekamp-Massey（求最短线性递推）

- **适用问题**：已知数列满足至多 $k$ 阶线性递推，用前 $2k$ 项求最短递推式。
- **复杂度**：$\mathcal{O}(n^2)$（$n$ 为输入项数，模质数 $p$）。
- **用法**：传入前若干项 `s`，返回系数 `c` 满足 $s_i = \sum_{j=0}^{|c|-1} c_j s_{i-1-j} \pmod p$。

[C++ 源码](../templates/11-fft/berlekamp-massey.cpp)

## 02 · Bostan-Mori（求第 n 项）

- **适用问题**：给定前 $k$ 项与递推式 $a_n = \sum_{j=1}^k c_j a_{n-j}$，求超大下标 $a_n \bmod 998244353$。接上面的 BM 时取相同模数，将初值和系数从 `vector<ll>` 转成 `vector<int>`。
- **复杂度**：时间 $\mathcal{O}(k \log k \log n)$，空间 $\mathcal{O}(k)$。
- **用法**：`linear_recurrence(a, c, n)` 中 `c[0]` 对应 $a_{n-1}$ 的系数；也可直接调 `bostan_mori(P, Q, n)` 求 $[x^n] P(x)/Q(x)$。

[C++ 源码](../templates/11-fft/bostan-mori.cpp)
