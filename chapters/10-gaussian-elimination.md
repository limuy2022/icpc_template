# 线性代数 · 实数高斯消元

- **适用问题**：带环随机游走期望 DP、线性方程组求解、矩阵求逆与实数行列式。
- **复杂度**：时间 $\mathcal{O}(mn\min(m, n))$，空间 $\mathcal{O}(mn)$，方阵 $n \le 400$ 稳过。
- **用法**：静态增广矩阵 a[][REAL_GN+1]，前 m 行第 n 列为常数。原地调用 `int r = real_gauss(a,m,n,ans);`；`r == -1` 无解，否则 `r` 为秩、`ans[0..n-1]` 为特解。

## 矩形方程组、秩与特解

[C++ 源码](../templates/10-gaussian-elimination/real-gauss.cpp)

- 返回 `-1` 表示出现 $0 = b \ne 0$ 无解；有解且 `rank == n` 为唯一解，`rank < n` 时有 `n - rank` 个自由变量。
- 选列绝对值最大主元可减轻误差，默认 `eps = 1e-9L`，需结合数据尺度调整。
- 矩阵求逆对 `[A | I]` 同步消元；实数行列式累乘消元前主元，交换两行取负。

## 高频应用与提速转化

- **带环图随机游走期望 DP**：设 $E[u]$ 为从 $u$ 到终点 $t$ 的期望步数，$E[t] = 0$，其余 $E[u] - \frac{1}{\deg(u)}\sum_{(u,v)} E[v] = 1$，直接建增广矩阵丢进 `real_gauss`。
- **树上随机游走 $\mathcal{O}(n)$ 消元**：将每个点表示为 $E[u] = k_u E[\text{fa}_u] + b_u$，自底向上一趟 DFS 即可消出所有系数，彻底避开 $\mathcal{O}(n^3)$。
- **带状矩阵优化**：若方程只涉及相邻 $W$ 个变量（如网格宽度 $W$），主元消元时内层只循环后 $W$ 行与 $W$ 列，复杂度降至 $\mathcal{O}(n W^2)$。

# 线性代数 · 素数模与异或高斯消元

## 01 · 素数模高斯消元

mod_gauss(a,m,n,p,ans) 原地消元，a[][MOD_GN+1]，p 为质数。返回秩（无解返回 `-1`），有解时解数为 $p^{n - r}$。若需合数模行列式见计数章 `determinant_mod`，单个线性同余见数论章。

[C++ 源码](../templates/10-gaussian-elimination/modular-gauss.cpp)

## 02 · 异或高斯消元（GF(2), `bitset`）

增广矩阵第 `0..n-1` 位为系数，第 `n` 位为右端项，最大变量数 `XOR_N = 1005`。xor_gauss(a,m,n,ans) 原地消元，高位清零。

[C++ 源码](../templates/10-gaussian-elimination/xor-gauss.cpp)

- 有解时解数为 $2^{n - r}$；常用于开关灯/网格翻转模型。若需最少操作次数，可在自由元较少时枚举零空间组合。

# 线性代数 · 任意模数行列式与特征多项式

- **适用问题**：`det_any_mod` 用辗转相除消元求任意正模数行列式（$\mathcal{O}(n^3 + n^2\log M)$）；`char_poly` 用 Hessenberg 约化求模素数特征多项式 $\det(xI - A)$（$\mathcal{O}(n^3)$）。

两者均原地修改 a[][CP_N]，传 (a,n,模数)。特征多项式低次在前，结果在下次调用时覆盖。

[C++ 源码](../templates/10-gaussian-elimination/det-charpoly.cpp)
