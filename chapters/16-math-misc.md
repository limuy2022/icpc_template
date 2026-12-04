# 数学杂项 · 拉格朗日插值与矩阵快速幂

## 01 · 拉格朗日插值（一般点与连续点）

- **适用问题**：已知 $d$ 次多项式的 $d+1$ 个点值，求任意 $f(k) \pmod p$（如自然数幂和 $\sum_{i=1}^n i^d$，其为 $d+1$ 次多项式）。
- **复杂度**：一般点 `lagrange` 为 $\mathcal{O}(n^2)$；连续点 `0..n` 的 `lagrange_consecutive` 为 $\mathcal{O}(n)$。
- **用法**：大质数模 $p$ 下直接调用即可，连续点版本传 `y[0..n]`（长度 $n+1$）。

[C++ 源码](../templates/16-math-misc/lagrange.cpp)

## 02 · 矩阵快速幂

- **适用问题**：线性递推求第 $10^{18}$ 项、图上定长 $k$ 步路径计数、广义矩阵乘法（min-plus 最短路/DP 优化）。
- **复杂度**：$\mathcal{O}(n^3 \log e)$，$n \le 100$、$e \le 10^{18}$ 稳过。
- **用法**：`Mat` 为 `vector<vector<long long>>`，调 `mat_pow(A, e, mod)`（稀疏转移时内层 `if (a[i][t])` 已自动跳过 0）。

[C++ 源码](../templates/16-math-misc/matrix-pow.cpp)

# 数学杂项 · Berlekamp-Massey 与自适应辛普森

## 01 · Berlekamp-Massey（求最短线性递推）

- **适用问题**：打表算出数列前 $2k$ 项后自动推出最短 $k$ 阶线性递推式，配矩阵快速幂直接秒杀复杂计数 DP。
- **复杂度**：$\mathcal{O}(n^2)$（$n$ 为输入项数，模质数 $p$）。
- **用法**：传入前若干项 `s`，返回系数 `c` 满足 $s_i = \sum_{j=0}^{|c|-1} c_j s_{i-1-j} \pmod p$。

[C++ 源码](../templates/16-math-misc/berlekamp-massey.cpp)

## 02 · 自适应辛普森积分

- **适用问题**：求曲边图形面积、多圆面积并、无法解析积分的光滑（或分段光滑）函数定积分。
- **复杂度**：自适应二分，典型精度 `1e-8` 下仅需数千次函数求值。
- **用法**：传入 lambda `f` 与区间 `[l, r]`，调 `integrate(f, l, r, 1e-8)`；有尖点/不连续点时建议按断点分段积分。

[C++ 源码](../templates/16-math-misc/simpson.cpp)

# 数学杂项 · 线性规划（单纯形法）

- **适用问题**：实数线性规划 $\max c^T x\ \text{s.t.}\ Ax \le b,\ x \ge 0$（以及对偶转化后的最小费用/网络流松弛问题）。
- **复杂度**：实践均摊极快（典型 $n, m \le 200$ 毫秒级），已用 Bland 规则防退化死循环。
- **用法**：构造矩阵 `A`（$m \times n$）、右端 `b`（$m$）、目标 `c`（$n$），调 `simplex(A, b, c, ans, x)`；返回 `1` 有最优解、`0` 无解、`-1` 无界。

[C++ 源码](../templates/16-math-misc/simplex.cpp)

# 数学杂项 · 拟阵交（Matroid Intersection）

- **适用问题**：同时满足两个拟阵独立性的最大子集（示例：彩色图最大彩虹森林 = 图拟阵 $\cap$ 划分拟阵）。
- **复杂度**：增广轮数 $\le r$，单轮 $\mathcal{O}(m \cdot \text{oracle})$。

[C++ 源码](../templates/16-math-misc/matroid-inter.cpp)

# 数学杂项 · C++ 压位高精度整数（BigInt）

- **适用问题**：C++ 侧无 Python 时的超大整数加、减、乘、单精度除模与比较（压 9 位 `BASE = 1e9`）。

[C++ 源码](../templates/16-math-misc/bigint.cpp)

# 数学杂项 · Schreier-Sims、杨氏矩阵与格雷码

- **适用问题**：`schreier_sims_order` 求置换群阶数；`rsk_tableau` 构造杨氏矩阵（行长对应前 $k$ 条最长非降子序列长度和）；`gray_encode`/`gray_decode` 格雷码互转。

[C++ 源码](../templates/16-math-misc/schreier-rsk.cpp)
