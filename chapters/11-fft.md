# 多项式 · 快速傅里叶变换 FFT

- **适用问题**：大整数乘法、两数组和/差卷积（如统计 $a_i + b_j = k$ 对数）、通配符字符串匹配。
- **复杂度**：时间 $\mathcal{O}(N \log N)$，空间 $\mathcal{O}(N)$，$N \le 10^6$ 稳过。
- **用法**：直接调用 `convolution_fft(a, b)` 返回 `vector<long long>`；底层 `fft(a, 1/-1)` 要求长度已是 2 的幂。

## 原地迭代 FFT 与整数卷积

[C++ 源码](../templates/11-fft/fft.cpp)

[C++ 源码](../templates/11-fft/integer-convolution.cpp)

- `inv = 1` 正变换，`-1` 逆变换。卷积长度必须至少为 `len(a) + len(b) - 1` 再补为 2 的幂，否则会循环折回。
- 含负数系数用 `llround` 舍入；结果上界超过 `double` 53 位精度时改用 NTT 或拆系数 FFT。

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

# 多项式 · 任意模数卷积 MTT 与多项式求逆

- **适用问题**：`convolution_mtt` 解决任意模数（如 `10^9+7` 或合数）下的多项式乘法；`poly_inv` 求模 `998244353` 下 $A(x)^{-1} \bmod x^m$（多项式除法/ln/exp 基础）。
- **复杂度**：两者均为 $\mathcal{O}(N \log N)$，$N \le 2\cdot 10^5$ 稳过。
- **用法**：任意模数乘法调 `convolution_mtt(a, b, mod)`（依赖 `fft.cpp`）；多项式求逆调 `poly_inv(a, m)`（要求 `a[0] != 0`，依赖 `ntt.cpp`）。

[C++ 源码](../templates/11-fft/mtt-poly-inv.cpp)
