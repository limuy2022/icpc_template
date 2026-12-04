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

# 数据结构 · 李超线段树

- **适用问题**：动态插入直线/线段并查询单点 $x$ 处的最大（或最小）值，替代复杂斜率优化凸包维护。
- **复杂度**：全局直线插入 $\mathcal{O}(\log V)$，区间线段插入 $\mathcal{O}(\log^2 V)$，单点查询 $\mathcal{O}(\log V)$。
- **用法**：`lc_init(n)` → `lc_insert(1, 1, n, ql, qr, {k, b})` 插入定义域 `[ql, qr]` 的直线 → `lc_query(1, 1, n, x)` 查最大值（求最小值改 `>` 为 `<`、初值改 `LLONG_MAX`）。

[C++ 源码](../templates/15-data-structures/li-chao.cpp)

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

# 数据结构 · 线段树合并与分裂

- **适用问题**：树上子树信息合并、SAM `endpos` 集合维护、区间局部排序（把区间分裂成多棵权值线段树再按需合并/分裂）。
- **复杂度**：单次分裂 $\mathcal{O}(\log V)$，所有合并均摊总计 $\mathcal{O}(n \log V)$，空间 $\mathcal{O}(n \log V)$。
- **用法**：`sgt_init()` → `sgt_add(rt, 1, V, x, 1)` 插入 → `rt = sgt_merge(rt1, rt2, 1, V)` 合并；`sgt_split_kth(x, y, k)` 保留前 $k$ 小给 `x` 其余给 `y`；`sgt_split_range(x, y, 1, V, ql, qr)` 拆出值域 `[ql, qr]` 到 `y`。

[C++ 源码](../templates/15-data-structures/segtree-merge-split.cpp)
