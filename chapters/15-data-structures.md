# 数据结构 · ST 表与树状数组

## 01 · ST 表（静态区间最值 / GCD）

- **适用问题**：无修改的静态区间最值（RMQ）、区间 GCD，常配后缀数组 `height[]` 查任意两后缀 LCP。
- **复杂度**：预处理 $\mathcal{O}(n \log n)$，单次查询 $\mathcal{O}(1)$，空间 $\mathcal{O}(n \log n)$。
- **用法**：1-based 数组 `a[1..n]` 调 `st_build(a, n)`，查闭区间 `[l, r]` 调 `st_query(l, r)`。

[C++ 源码](../templates/15-data-structures/sparse-table.cpp)

## 02 · 树状数组（单点加 / 前缀和 / 树上倍增第 k 小）

- **适用问题**：单点加区间和、逆序对、二维偏序，以及权值树状数组上 $\mathcal{O}(\log n)$ 查第 $k$ 小（常数极小）。
- **复杂度**：单点修改、前缀和、倍增第 $k$ 小均为 $\mathcal{O}(\log n)$，空间 $\mathcal{O}(n)$。
- **用法**：`bit_init(n)` → `bit_add(i, v)` / `bit_sum(r) - bit_sum(l - 1)`；非负权值表查第 $k$ 小直接调 `bit_kth(k)`。

[C++ 源码](../templates/15-data-structures/fenwick.cpp)

# 数据结构 · 可持久化线段树（主席树）

- **适用问题**：静态区间第 $k$ 小、区间值域内元素个数、历史版本单点/区间查询。
- **复杂度**：建树与单次查询均 $\mathcal{O}(\log V)$，空间 $\mathcal{O}(n \log V)$（`PST_M` 预留 `22 * n` 以上）。
- **用法**：值域离散化到 `[1, M]`；`pst_init()` 后逐个 `pst_rt[i] = pst_update(pst_rt[i - 1], 1, M, val[i])`；查 `[l, r]` 第 $k$ 小调 `pst_kth(pst_rt[l - 1], pst_rt[r], 1, M, k)`。

[C++ 源码](../templates/15-data-structures/persistent-segtree.cpp)

## 高频转化套路

- **在线区间不同数个数**：记 `pre[i]` 为 `a[i]` 上一次出现位置（首次为 0），按 `i` 建主席树插入 `pre[i]`；查 `[l, r]` 内不同数个数即查版本 `(l-1, r]` 中值 `< l` 的元素个数。
- **树上路径第 $k$ 小**：DFS 时每个点从父亲版本继承 `rt[u] = update(rt[fa[u]], val[u])`，查询 $(u, v)$ 路径用 `rt[u] + rt[v] - rt[lca] - rt[fa[lca]]` 同步二分。
- **神秘数（区间最小不能由子集和凑出的正整数）**：维护当前可凑出 `[1, ans]`，每轮在 `[l, r]` 查权值 $\le \text{ans}+1$ 的总和 `s`，若 `s > ans` 则 `ans = s`（否则 `ans+1` 即答案，最多 $\mathcal{O}(\log V)$ 轮）。

# 数据结构 · 李超线段树

- **适用问题**：动态插入直线/线段并查询单点 $x$ 处的最大（或最小）值，替代复杂斜率优化凸包维护。
- **复杂度**：全局直线插入 $\mathcal{O}(\log V)$，区间线段插入 $\mathcal{O}(\log^2 V)$，单点查询 $\mathcal{O}(\log V)$。
- **用法**：`lc_init(n)` → `lc_insert(1, 1, n, ql, qr, {k, b})` 插入定义域 `[ql, qr]` 的直线 → `lc_query(1, 1, n, x)` 查最大值（求最小值改 `>` 为 `<`、初值改 `LLONG_MAX`）。

[C++ 源码](../templates/15-data-structures/li-chao.cpp)

## 高频转化套路

- **斜率优化 DP 无脑替代手写凸包**：把转移 $dp[i] = \min_j (dp[j] + a_i b_j + c_j) + d_i$ 写成直线 $y = b_j x + (dp[j] + c_j)$，在 $x = a_i$ 处查最小值——**即使斜率 $b_j$ 和查询点 $a_i$ 全都不单调也能直接 $\mathcal{O}(n \log V)$ 稳过**，彻底免去维护单调队列/CDQ/动态凸包。
- **树上斜率优化（李超线段树合并）**：对子树各自维护一棵动态开点李超树，向上合并时按普通线段树合并逻辑把其中一棵树的线段插入另一棵，均摊 $\mathcal{O}(n \log V)$。

# 数据结构 · 无旋 Treap（FHQ Treap / 文艺平衡树）

- **适用问题**：PBDS 有序树不支持的**序列区间翻转、区间剪切拼接、区间打标记**（也可按权值分裂作普通平衡树）。
- **复杂度**：单次分裂、合并、翻转均期望 $\mathcal{O}(\log n)$，空间 $\mathcal{O}(n)$，$n \le 2\cdot 10^5$ 稳过。
- **用法**：`fhq_init()` 后逐个 `fhq_root = fhq_merge(fhq_root, fhq_node(v))` 建树；翻转 1-based `[l, r]` 调 `fhq_reverse(l, r)`；中序遍历前务必 `fhq_pushdown(u)`。

[C++ 源码](../templates/15-data-structures/fhq-treap.cpp)

# 数据结构 · 莫队算法

- **适用问题**：离线回答大量区间统计询问（区间不同数个数、区间众数/出现次数平方和等单步扩展 $\mathcal{O}(1)$ 的信息）。
- **复杂度**：取块长 $B \approx n / \sqrt{q}$，时间 $\mathcal{O}(n \sqrt{q})$，$n, q \le 10^5$ 稳过；奇偶化排序常数减半。
- **用法**：1-based 数组 `a[1..n]` 与询问列表 `qs` 直接调 `mo_distinct(a, qs, max_val)`；若删除难维护（如区间最大众数），改用**回滚莫队**（每块右端点向右扩展、左端点每次从块尾临时向左扩展再撤销）。

[C++ 源码](../templates/15-data-structures/mo-algorithm.cpp)

## 高频转化套路

- **莫队 + `bitset`（离线查区间内两数差/和/积是否为 $x$）**：维护值域 `bitset<V> bs` 与翻转 `rbs`（`rbs[V - v] = 1`）：
  - 存在 $a - b = x \iff$ `(bs & (bs << x)).any()`；
  - 存在 $a + b = x \iff$ `(bs & (rbs >> (V - x))).any()`；
  - 存在 $a \cdot b = x \iff$ 枚举 $x$ 的约数 $d$ 检查 `bs[d] && bs[x / d]`，总计 $\mathcal{O}(n\sqrt q + qV/w)$。
- **不可删信息（区间众数 / 最大值）**：用**回滚莫队**（左端点按块分组，右端点单调增；每问只从块尾向左临时扩展并用栈记录撤销，避免实现 `del`）。

# 数据结构 · 线段树合并与分裂

- **适用问题**：树上子树信息合并、SAM `endpos` 集合维护、区间局部排序（把区间分裂成多棵权值线段树再按需合并/分裂）。
- **复杂度**：单次分裂 $\mathcal{O}(\log V)$，所有合并均摊总计 $\mathcal{O}(n \log V)$，空间 $\mathcal{O}(n \log V)$。
- **用法**：`sgt_init()` → `sgt_add(rt, 1, V, x, 1)` 插入 → `rt = sgt_merge(rt1, rt2, 1, V)` 合并；`sgt_split_kth(x, y, k)` 保留前 $k$ 小给 `x` 其余给 `y`；`sgt_split_range(x, y, 1, V, ql, qr)` 拆出值域 `[ql, qr]` 到 `y`。

[C++ 源码](../templates/15-data-structures/segtree-merge-split.cpp)

# 数据结构 · 笛卡尔树与带权/可撤销并查集

- **适用问题**：笛卡尔树用于最值分治/直方图矩形；`wdsu_*` 维护势能差约束；`rdsu_*` 按秩合并支持快照回滚（线段树分治必备）。
- **复杂度**：笛卡尔树 $\mathcal{O}(n)$；可撤销并查集单次 $\mathcal{O}(\log n)$、回滚均摊 $\mathcal{O}(1)$。

[C++ 源码](../templates/15-data-structures/cartesian-tree.cpp)

[C++ 源码](../templates/15-data-structures/dsu-advanced.cpp)

# 数据结构 · 左偏树与猫树

- **适用问题**：左偏树（`lt_*`）动态合并小根堆并弹出堆顶；猫树（`cat_*`）对任意结合律运算实现静态 $\mathcal{O}(1)$ 区间查询（无需幂等性）。
- **复杂度**：左偏树单次 $\mathcal{O}(\log n)$；猫树预处理 $\mathcal{O}(n \log n)$、查询 $\mathcal{O}(1)$。

[C++ 源码](../templates/15-data-structures/leftist-tree.cpp)

[C++ 源码](../templates/15-data-structures/cat-tree.cpp)

# 数据结构 · 分块（块状数组）与可持久化 01-Trie

- **适用问题**：分块（`blk_*`）支持区间加与区间查询小于 $v$ 的个数；可持久化 01-Trie（`ptr_*`）求区间最大异或值。
- **复杂度**：分块单次 $\mathcal{O}(\sqrt{n \log n})$；可持久化 01-Trie 单次 $\mathcal{O}(\log V)$。

[C++ 源码](../templates/15-data-structures/block-array.cpp)

[C++ 源码](../templates/15-data-structures/persistent-trie.cpp)

# 数据结构 · 吉司机线段树（Segment Tree Beats）

- **适用问题**：区间取 $\min$（`a[i] = min(a[i], v)`）、区间加，同时维护区间和、最大值与历史最大值。
- **复杂度**：仅区间取 $\min$ 均摊 $\mathcal{O}(n \log n)$，叠加区间加均摊 $\mathcal{O}(n \log^2 n)$。

[C++ 源码](../templates/15-data-structures/seg-beats.cpp)

# 数据结构 · Splay 树

- **适用问题**：动态维护有序集合（插入、删除、排名、第 $k$ 小），也是 LCT 的底层辅助树。
- **复杂度**：所有操作均摊 $\mathcal{O}(\log n)$。

[C++ 源码](../templates/15-data-structures/splay.cpp)

# 数据结构 · 可持久化并查集

- **适用问题**：保留历史版本连通性，支持回退到任意版本查询/合并（可持久化数组 + 按秩合并）。
- **复杂度**：单次查询/合并 $\mathcal{O}(\log^2 n)$，空间 $\mathcal{O}((n+q)\log n)$。

[C++ 源码](../templates/15-data-structures/persistent-dsu.cpp)

# 数据结构 · 可持久化无旋 Treap

- **适用问题**：历史版本插入、删除与第 $k$ 小查询（分裂合并时路径复制）。
- **复杂度**：单次操作期望 $\mathcal{O}(\log n)$，空间 $\mathcal{O}(q \log n)$。

[C++ 源码](../templates/15-data-structures/persistent-fhq.cpp)

# 数据结构 · 树套树（BIT 套权值线段树）

- **适用问题**：带单点修改的区间第 $k$ 小（值域离散化到 `[1, V]`）。
- **复杂度**：单点修改与区间第 $k$ 小均 $\mathcal{O}(\log n \log V)$，空间 $\mathcal{O}((n+q)\log n \log V)$。

[C++ 源码](../templates/15-data-structures/bit-segtree.cpp)

# 数据结构 · 2D K-D Tree

- **适用问题**：二维静态点集矩形区域点权求和、平面最近欧氏距离查询。
- **复杂度**：建树 $\mathcal{O}(n \log n)$，矩形查询 $\mathcal{O}(\sqrt{n})$，平面最近点平均 $\mathcal{O}(\log n)$。

[C++ 源码](../templates/15-data-structures/kd-tree.cpp)

# 数据结构 · Link Cut Tree（动态树）

- **适用问题**：动态森林连边（`lct_link`）、删边（`lct_cut`）、连通性判定、单点改权与路径异或和。
- **复杂度**：所有操作均摊 $\mathcal{O}(\log n)$，空间 $\mathcal{O}(n)$。

[C++ 源码](../templates/15-data-structures/lct.cpp)

# 数据结构 · 析合树

- **适用问题**：维护排列的所有连续段（值域连续子区间）结构与连续段总数。
- **复杂度**：构建 $\mathcal{O}(n \log n)$，空间 $\mathcal{O}(n)$。

[C++ 源码](../templates/15-data-structures/divide-combine-tree.cpp)
