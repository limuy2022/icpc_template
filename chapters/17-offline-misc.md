# 离线算法 · CDQ 分治（三维偏序）

- **适用问题**：三维偏序、动态点权矩形求和、斜率优化 DP 转移。
- **复杂度**：时间 $\mathcal{O}(n \log^2 n)$，空间 $\mathcal{O}(n)$。

[C++ 源码](../templates/17-offline-misc/cdq-divide.cpp)

# 离线算法 · 整体二分与线段树分治

## 01 · 整体二分（带修区间第 $k$ 小）

- **复杂度**：时间 $\mathcal{O}((n + q) \log n \log V)$，空间 $\mathcal{O}(n + q)$。

[C++ 源码](../templates/17-offline-misc/parallel-binsearch.cpp)

# 离线算法 · 线段树分治（时间轴分治）

- **适用问题**：动态加边/删边维护图连通性、二分图判定等「只易加、难删」问题（依赖 `rdsu_*`）。
- **复杂度**：时间 $\mathcal{O}((m + T) \log T \log n)$，空间 $\mathcal{O}(m \log T + n)$。

[C++ 源码](../templates/17-offline-misc/seg-divide.cpp)

# 离线算法 · 带修莫队与回滚莫队

- **适用问题**：`mo_modifiable` 支持单点修改（块长 $n^{2/3}$，$\mathcal{O}(n^{5/3})$）；`mo_rollback_mode` 解决只易加不易删问题（如区间最大众数）。

[C++ 源码](../templates/17-offline-misc/mo-mod-rollback.cpp)

# 离线算法 · 树上莫队

- **适用问题**：欧拉括号序配合 LCA 处理树上路径不同点权统计问题。
- **复杂度**：时间 $\mathcal{O}(n \sqrt{q})$，空间 $\mathcal{O}(n \log n)$。

[C++ 源码](../templates/17-offline-misc/mo-tree.cpp)

# 杂项 · 珂朵莉树（ODT）

- **适用问题**：含区间推平操作的随机数据题，均摊段数 $\mathcal{O}(\log n)$。

[C++ 源码](../templates/17-offline-misc/odt.cpp)

# 杂项 · 0/1 分数规划与模拟退火

- **适用问题**：`frac_programming_k` 最大化 $\sum a_i / \sum b_i$；`simulated_annealing_fermat` 求解连续/组合最优化近似极值。

[C++ 源码](../templates/17-offline-misc/frac-sa.cpp)

# 杂项 · 悬线法、约瑟夫、多数投票与 Kahan 求和

- **覆盖条目**：悬线法（$\mathcal{O}(nm)$）、约瑟夫问题（$\mathcal{O}(k \log n)$）、Boyer-Moore 主元素投票、Kahan-Neumaier 补偿求和。

[C++ 源码](../templates/17-offline-misc/misc-basic.cpp)

# 杂项 · 表达式求值与 Garsia-Wachs

- **覆盖条目**：C++ 递归下降表达式求值（支持 `+ - * / ()`）、Garsia-Wachs 相邻石子合并。

[C++ 源码](../templates/17-offline-misc/misc-expr-gw.cpp)
