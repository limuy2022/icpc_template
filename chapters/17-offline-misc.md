# 离线算法 · 二维数点题型与做法速查

核心模型：平面上给定带权点 $(x_i, y_i, w_i)$，查询矩形 $[x_1, x_2] \times [y_1, y_2]$ 内点权和（计数/最值）。难点常在将问题转化为二维点与矩形，再按「静/动态、离/在线、信息可减性」选型。

## 1. 常见转化套路

- **序列区间 + 值域限制**：点为 $(i, a_i)$，查 $[l, r]$ 中值在 $[u, v]$ 内的个数/和即矩形 $[l, r] \times [u, v]$ 数点。
- **区间不同元素个数（HH 的项链）**：记 $\text{pre}_i$ 为同值上次出现位置，点为 $(i, \text{pre}_i)$，查 $l \le i \le r$ 且 $\text{pre}_i < l$（3 侧矩形）。
- **区间包含 / 被包含 / 有交**：区间 $[L_i, R_i]$ 视作点 $(L_i, R_i)$；被 $[l, r]$ 包含为 $l \le L_i, R_i \le r$；包含 $[l, r]$ 为 $L_i \le l, R_i \ge r$；有交用总数减去 $R_i < l$ 与 $L_i > r$。
- **树上子树 / 双树公共点**：子树 $u$ 压成 DFS 序区间 $[\text{dfn}_u, \text{dfn}_u + \text{sz}_u - 1]$，配深度、点权或另一棵树 DFS 序即成二维点。
- **字符串（SA / AC 自动机）**：SA 匹配区间 + 原串位置限制 $\to$ 点 $(\text{rk}_i, i)$；AC 自动机 fail 树子树 + 文本下标 $\to$ 二维数点。
- **曼哈顿菱形区域**：切比雪夫变换 $(x, y) \to (x+y, x-y)$，把 $|x-x_0|+|y-y_0| \le d$ 化为正矩形再数点。

## 2. 静/动态 × 离/在线选型

- **静态 + 离线（最常用）**：扫描线 + 树状数组（`fenwick.cpp`），$\mathcal{O}((n+q)\log n)$ 时间、$\mathcal{O}(n+q)$ 空间。信息可减（和/计数/异或）时把 $[x_1, x_2]$ 拆成 $x_2$ 与 $x_1-1$ 两个前缀事件；信息不可减（$\max/\min$）但仅 3 侧限制时换线段树即可。
- **静态 + 在线（信息可减）**：主席树（`pSTree`），按 $x$ 排序建版本，版本作差查 $[y_1, y_2]$ 区间和，单次 $\mathcal{O}(\log n)$，空间 $\mathcal{O}(n\log n)$。
- **静态 + 在线（信息不可减 / 卡空间）**：归并树（线段树套有序 `vector`，单次 $\mathcal{O}(\log^2 n)$）或静态 2D K-D Tree（`KDT::rect_sum`，单次 $\mathcal{O}(\sqrt{n})$、空间 $\mathcal{O}(n)$、免离散化）。
- **动态 + 离线**：CDQ 分治三维偏序（`cdq_3d`），以时间 $t$ 为第 1 维、$(x, y)$ 为第 2、3 维，查询拆 4 个前缀，$\mathcal{O}((n+q)\log^2(n+q))$ 时间、$\mathcal{O}(n+q)$ 空间，常数远小于树套树。
- **动态 + 在线**：树套树（`BS`，BIT 套动态开点线段树，$\mathcal{O}(\log^2 n)$ 时间、$\mathcal{O}(n\log^2 n)$ 空间；不可减信息外层换线段树）或动态重构 K-D Tree（$\mathcal{O}(\sqrt{n})$、空间 $\mathcal{O}(n)$，支持矩形打标记）。
- **特殊变体**：坐标 $\le 2000$ 直接用二维前缀和（$\mathcal{O}(1)$）或二维树状数组（$\mathcal{O}(\log X \log Y)$）；矩形加 + 单点查通过二维差分拆成 4 个单点加，化归为上述二维数点。

## 3. 赛场高频坑点

- **同 $x$ 排序优先级**：闭区间 $\le x$ 查询时，同一 $x$ 必须**先加点、后查询**；严格 $< x$ 则先查询、后加点。
- **离散化边界**：只离散化点的 $y$ 时，查询用 `lower_bound(y1)` 与 `upper_bound(y2) - 1` 并特判空区间；更稳妥的做法是把点与查询的 $y$ 一起离散化（1-based，前缀 $0$ 返回 $0$）。
- **重复点与空间**：CDQ 允许相等时须先去重合并权值 `w`；主席树约开 $22n$ 节点，树套树开 $\mathcal{O}(n\log^2 n)$ 节点，空间吃紧优先 CDQ 或 K-D Tree。

# 离线算法 · CDQ 分治（三维偏序）

- **适用问题**：三维偏序。cdq_3d(pts,n,max_c,res) 按输入顺序写 res[0..n-1]，第三维从 1 开始，n、max_c 均小于 CDQ_N。
- **复杂度**：时间 $\mathcal{O}(n \log^2 n)$，空间 $\mathcal{O}(n)$。

[C++ 源码](../templates/17-offline-misc/cdq-divide.cpp)

# 离线算法 · 整体二分（带修区间第 $k$ 小）

- **复杂度**：时间 $\mathcal{O}((n + q) \log n \log V)$，空间 $\mathcal{O}(n + q)$。

- **容量**：n < PB_N，初始插入、修改拆成的增删及查询合计不超过 PB_M。

[C++ 源码](../templates/17-offline-misc/parallel-binsearch.cpp)

# 离线算法 · 线段树分治（时间轴分治）

- **适用问题**：动态加边/删边维护图连通性、二分图判定等「只易加、难删」问题。
- **复杂度**：时间 $\mathcal{O}((m + T) \log T \log n)$，空间 $\mathcal{O}(m \log T + n)$。

- **用法**：见数据结构章「可撤销并查集」。默认按大小合并（`RDSU`），改用按高度版时换成 `HDSU`。

[C++ 源码](../templates/17-offline-misc/seg-divide.cpp)

## 高频转化套路（“删除转撤销”万能框架）

- **动态图连通性 / 离线加边删边判二分图**：记录每条边的存活时间段 `[l, r]`，挂到时间线段树的 $\mathcal{O}(\log q)$ 个节点上；DFS 时间树时用**可撤销扩展域并查集**（按秩合并、不路径压缩，2 倍点判奇环）进栈加边、回溯弹栈撤销，彻底避开手写 LCT。
- **带删除的异或线性基**：把每个数存活的时间区间挂到时间线段树上，DFS 时按值拷贝（或栈回滚）维护普通 `XorBasis`，在叶子节点回答最大异或值。

# 离线算法 · 普通莫队

- **适用问题**：离线回答大量区间统计询问（区间不同数个数、区间众数/出现次数平方和等单步扩展 $\mathcal{O}(1)$ 的信息）。
- **复杂度**：取块长 $B \approx n / \sqrt{q}$，时间 $\mathcal{O}(n \sqrt{q})$，$n, q \le 10^5$ 稳过；奇偶化排序常数减半。
- **用法**：1-based 数组 `a[1..n]` 与询问列表 `qs` 直接调 `mo_distinct(a, qs, max_val)`；若删除难维护（如区间最大众数），改用**回滚莫队**（每块右端点向右扩展、左端点每次从块尾临时向左扩展再撤销）。

[C++ 源码](../templates/17-offline-misc/mo-algorithm.cpp)

## 高频转化套路

- **莫队 + `bitset`（离线查区间内两数差/和/积是否为 $x$）**：维护值域 `bitset<V> bs` 与翻转 `rbs`（`rbs[V - v] = 1`）：
  - 存在 $a - b = x \iff$ `(bs & (bs << x)).any()`；
  - 存在 $a + b = x \iff$ `(bs & (rbs >> (V - x))).any()`；
  - 存在 $a \cdot b = x \iff$ 枚举 $x$ 的约数 $d$ 检查 `bs[d] && bs[x / d]`，总计 $\mathcal{O}(n\sqrt q + qV/w)$。
- **不可删信息（区间众数 / 最大值）**：用**回滚莫队**（左端点按块分组，右端点单调增；每问只从块尾向左临时扩展并用栈记录撤销，避免实现 `del`）。

# 离线算法 · 带修莫队与回滚莫队

- **适用问题**：`mo_modifiable` 支持单点修改（块长 $n^{2/3}$，$\mathcal{O}(n^{5/3})$）；`mo_rollback_mode` 解决只易加不易删问题（如区间最大众数）。

[C++ 源码](../templates/17-offline-misc/mo-mod-rollback.cpp)

# 离线算法 · 树上莫队

- **适用问题**：MoTree 双向建边，mo_tree_distinct(tree,col,qs,max_val) 统计路径颜色数。点数、询问数、最大颜色均小于 MOT_N。
- **复杂度**：时间 $\mathcal{O}(n \sqrt{q})$，空间 $\mathcal{O}(n \log n)$。

[C++ 源码](../templates/17-offline-misc/mo-tree.cpp)

# 杂项 · 悬线法、约瑟夫、多数投票与 Kahan 求和

- **覆盖条目**：悬线法（$\mathcal{O}(nm)$）、约瑟夫问题（$\mathcal{O}(k \log n)$）、Boyer-Moore 主元素投票、Kahan-Neumaier 补偿求和。

[C++ 源码](../templates/17-offline-misc/misc-basic.cpp)

# 杂项 · 表达式求值与 Garsia-Wachs

- **覆盖条目**：C++ 递归下降表达式求值（支持 `+ - * / ()`）、Garsia-Wachs 相邻石子合并。

[C++ 源码](../templates/17-offline-misc/misc-expr-gw.cpp)
