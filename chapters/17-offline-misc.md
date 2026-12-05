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

## 高频转化套路（“删除转撤销”万能框架）

- **动态图连通性 / 离线加边删边判二分图**：记录每条边的存活时间段 `[l, r]`，挂到时间线段树的 $\mathcal{O}(\log q)$ 个节点上；DFS 时间树时用**可撤销扩展域并查集**（按秩合并、不路径压缩，2 倍点判奇环）进栈加边、回溯弹栈撤销，彻底避开手写 LCT。
- **带删除的异或线性基**：把每个数存活的时间区间挂到时间线段树上，DFS 时按值拷贝（或栈回滚）维护普通 `XorBasis`，在叶子节点回答最大异或值。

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
