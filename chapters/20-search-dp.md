# 搜索 · Dancing Links X（精确覆盖）

- **适用问题**：数独、$N$ 皇后、拼图覆盖等精确覆盖问题（选若干行使每列恰有一个 `1`）。
- **用法**：`DLX::init(cols)` → 逐行 `DLX::add_row(r, cols)` → `DLX::dance()` 返回是否有解，选中行号存于 `DLX::ans`。

[C++ 源码](../templates/20-search-dp/dlx.cpp)

# 搜索 · 折半搜索与 Alpha-Beta 剪枝

- **适用问题**：`mitm_max_subset` 用折半搜索处理 $n \le 40$ 子集和上界问题（$\mathcal{O}(2^{n/2} \cdot n)$）；`alpha_beta` 为博弈树剪枝搜索通用框架。

[C++ 源码](../templates/20-search-dp/search-tricks.cpp)

# 动态规划 · 决策单调性、Slope Trick 与 WQS 二分

- **适用问题**：`dnc_dp` 离线分治优化满足四边形不等式的分层 DP（$\mathcal{O}(Kn\log n)$）；`slope_trick_nondec` 维护分段凸函数斜率；`wqs_max_k_subarrays` 用带权二分去掉「恰好选 $K$ 段」维度。

[C++ 源码](../templates/20-search-dp/dp-opt.cpp)

# 动态规划 · 单调队列多重背包与数位 DP

- **适用问题**：`bounded_knapsack` 用单调队列将多重背包降至 $\mathcal{O}(nV)$；`digit_dp_count` 为数位 DP 记忆化搜索通用骨架。

[C++ 源码](../templates/20-search-dp/dp-knapsack-digit.cpp)

# 动态规划 · 动态 DP（DDP）与轮廓线/插头 DP

## 01 · 动态 DP（$(\max, +)$ 矩阵线段树维护最大权独立集）

[C++ 源码](../templates/20-search-dp/dynamic-dp.cpp)

## 02 · 轮廓线 DP（$n \times m$ 网格骨牌覆盖计数）

[C++ 源码](../templates/20-search-dp/plug-dp.cpp)
