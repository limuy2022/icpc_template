# 数据结构 · ST 表、笛卡尔树与树状数组

## 01 · ST 表（静态区间最值 / GCD）

- **适用问题**：无修改的静态区间最值（RMQ）、区间 GCD，常配后缀数组 `height[]` 查任意两后缀 LCP。
- **复杂度**：预处理 $\mathcal{O}(n \log n)$，单次查询 $\mathcal{O}(1)$，空间 $\mathcal{O}(n \log n)$。
- **用法**：1-based 数组 `a[1..n]` 调 `RMQ::build(a, n)`，查闭区间 `[l, r]` 调 `RMQ::query(l, r)`。

[C++ 源码](../templates/15-data-structures/sparse-table.cpp)

## 02 · 笛卡尔树

- 线性构建小根堆，中序遍历为原下标序。区间最小值的位置是两端点的 LCA，等值取左。

[C++ 源码](../templates/15-data-structures/cartesian-tree.cpp)

## 03 · 树状数组（单点加 / 前缀和 / 树上倍增第 k 小）

- **适用问题**：单点加区间和、逆序对、二维偏序，以及权值树状数组上 $\mathcal{O}(\log n)$ 查第 $k$ 小（常数极小）。
- **复杂度**：单点修改、前缀和、倍增第 $k$ 小均为 $\mathcal{O}(\log n)$，空间 $\mathcal{O}(n)$。
- **用法**：`BIT::init(n)` → `BIT::add(i, v)` / `BIT::sum(r) - BIT::sum(l - 1)`；非负权值表查第 $k$ 小直接调 `BIT::kth(k)`。

[C++ 源码](../templates/15-data-structures/fenwick.cpp)

# 数据结构 · 二维树状数组与二维差分

- **适用问题**：稠密网格在线单点加、闭矩形求和。坐标范围巨大且仅有少量点时，优先查二维数点专题。
- **复杂度**：初始化 O(nm)，修改或查询 O(log n log m)。静态数组占 8 × BIT2_N × BIT2_M 字节，需 n < BIT2_N、m < BIT2_M。
- **用法**：BIT2::init(n,m) 后 BIT2::add(x,y,v)，BIT2::rect(a,b,c,d) 查行 [a,c]、列 [b,d]。下标从 1 开始。

[C++ 源码](../templates/15-data-structures/fenwick-2d.cpp)

## 矩形加、单点查

改为维护差分数组。左上与右下外侧加，另外两角减。查询 (x,y) 的实际值用 sum(x,y)，不能再用 rect 求原数组矩形和。

```cpp
BIT2::add(a, b, v);
BIT2::add(c + 1, b, -v);
BIT2::add(a, d + 1, -v);
BIT2::add(c + 1, d + 1, v);
```

若所有修改完成后才查，直接在普通差分数组做四角修改，多开一行一列。先对行再对列做一次前缀和恢复各格，再做一轮二维前缀和即可常数时间查矩形。

# 数据结构 · 左偏树与猫树

- **适用问题**：左偏树（`LT`）动态合并小根堆并弹出堆顶；猫树（`CAT`，0-based）对任意结合律运算实现静态 $\mathcal{O}(1)$ 区间查询（无需幂等性）。
- **复杂度**：左偏树单次 $\mathcal{O}(\log n)$；猫树预处理 $\mathcal{O}(n \log n)$、查询 $\mathcal{O}(1)$。

[C++ 源码](../templates/15-data-structures/leftist-tree.cpp)

[C++ 源码](../templates/15-data-structures/cat-tree.cpp)

# 数据结构 · 分块（块状数组）

- **适用问题**：区间加、查询区间内小于给定值的元素个数。
- **复杂度**：块长 $B$ 约为 $\sqrt n$。整块加打标记，散块修改后重排，单次操作 $\mathcal{O}(\sqrt n\log n)$。
- **用法**：`BLK::init(n, a)` 读入 1-based 数组，`BLK::add(l, r, v)` 区间加，`BLK::count_less(l, r, v)` 查闭区间。

[C++ 源码](../templates/15-data-structures/block-array.cpp)

# 数据结构 · 珂朵莉树（ODT）

- **适用问题**：含区间推平操作的随机数据题，均摊段数 $\mathcal{O}(\log n)$。

[C++ 源码](../templates/15-data-structures/odt.cpp)

# 数据结构 · 可持久化线段树（主席树）

- **适用问题**：静态区间第 $k$ 小、区间值域内元素个数、历史版本单点/区间查询。
- **复杂度**：建树与单次查询均 $\mathcal{O}(\log V)$，空间 $\mathcal{O}(n \log V)$（`PST_M` 预留 `22 * n` 以上）。
- **用法**：值域离散化到 `[1, M]`；`PST::init()` 后逐个 `PST::rt[i] = PST::update(PST::rt[i - 1], 1, M, val[i])`；查 `[l, r]` 第 $k$ 小调 `PST::kth(PST::rt[l - 1], PST::rt[r], 1, M, k)`。

[C++ 源码](../templates/15-data-structures/persistent-segtree.cpp)

## 高频转化套路

- **在线区间不同数个数**：记 `pre[i]` 为 `a[i]` 上一次出现位置（首次为 0），按 `i` 建主席树插入 `pre[i]`；查 `[l, r]` 内不同数个数即查版本 `(l-1, r]` 中值 `< l` 的元素个数。
- **树上路径第 $k$ 小**：DFS 时每个点从父亲版本继承 `rt[u] = update(rt[fa[u]], val[u])`，查询 $(u, v)$ 路径用 `rt[u] + rt[v] - rt[lca] - rt[fa[lca]]` 同步二分。
- **神秘数（区间最小不能由子集和凑出的正整数）**：维护当前可凑出 `[1, ans]`，每轮在 `[l, r]` 查权值 $\le \text{ans}+1$ 的总和 `s`，若 `s > ans` 则 `ans = s`（否则 `ans+1` 即答案，最多 $\mathcal{O}(\log V)$ 轮）。

# 数据结构 · 线段树合并与分裂

- **适用问题**：树上子树信息合并、SAM `endpos` 集合维护、区间局部排序（把区间分裂成多棵权值线段树再按需合并/分裂）。
- **复杂度**：单次分裂 $\mathcal{O}(\log V)$，所有合并均摊总计 $\mathcal{O}(n \log V)$，空间 $\mathcal{O}(n \log V)$。
- **用法**：`SGT::init()` → `SGT::add(rt, 1, V, x, 1)` 插入 → `rt = SGT::merge(rt1, rt2, 1, V)` 合并；`SGT::split_kth(x, y, k)` 保留前 $k$ 小给 `x` 其余给 `y`；`SGT::split_range(x, y, 1, V, ql, qr)` 拆出值域 `[ql, qr]` 到 `y`。

[C++ 源码](../templates/15-data-structures/segtree-merge-split.cpp)

# 数据结构 · 吉司机线段树（Segment Tree Beats）

- **适用问题**：区间取 $\min$（`a[i] = min(a[i], v)`）、区间加；`query` 返回 `{sum, hmax}`（区间和与历史最大值，要求元素值 `> SB_NEG`）。
- **复杂度**：仅区间取 $\min$ 均摊 $\mathcal{O}(n \log n)$，叠加区间加均摊 $\mathcal{O}(n \log^2 n)$。

[C++ 源码](../templates/15-data-structures/seg-beats.cpp)

# 数据结构 · 李超线段树

- **适用问题**：动态插入直线/线段并查询单点 $x$ 处的最大（或最小）值，替代复杂斜率优化凸包维护。
- **复杂度**：全局直线插入 $\mathcal{O}(\log V)$，区间线段插入 $\mathcal{O}(\log^2 V)$，单点查询 $\mathcal{O}(\log V)$。
- **用法**：`LC::init(n)` → `LC::insert(1, 1, n, ql, qr, {k, b})` 插入定义域 `[ql, qr]` 的直线 → `LC::query(1, 1, n, x)` 查最大值（求最小值改值比较 `>` 为 `<`、初值改 `LLONG_MAX`、`query` 中 `max` 改 `min`）。

[C++ 源码](../templates/15-data-structures/li-chao.cpp)

## 高频转化套路

- **斜率优化 DP 无脑替代手写凸包**：把转移 $dp[i] = \min_j (dp[j] + a_i b_j + c_j) + d_i$ 写成直线 $y = b_j x + (dp[j] + c_j)$，在 $x = a_i$ 处查最小值——**即使斜率 $b_j$ 和查询点 $a_i$ 全都不单调也能直接 $\mathcal{O}(n \log V)$ 稳过**，彻底免去维护单调队列/CDQ/动态凸包。
- **树上斜率优化（李超线段树合并）**：对子树各自维护一棵动态开点李超树，向上合并时按普通线段树合并逻辑把其中一棵树的线段插入另一棵，均摊 $\mathcal{O}(n \log V)$。

# 数据结构 · 树套树（BIT 套权值线段树）

- **适用问题**：带单点修改的区间第 $k$ 小（值域离散化到 `[1, V]`）。
- **复杂度**：单点修改与区间第 $k$ 小均 $\mathcal{O}(\log n \log V)$，空间 $\mathcal{O}((n+q)\log n \log V)$（节点池 `BS_M` 需按 $(n+2q)\log n\log V$ 估算）。
- **用法**：`BS::init(n, V)` → 初始插入 `BS::add(i, a[i], 1)` → 单点改值先 `BS::add(i, old, -1)` 再 `BS::add(i, nw, 1)` → 查询 `BS::kth(l, r, k)`（须保证 `1 <= k <= 区间元素数`）。

[C++ 源码](../templates/15-data-structures/bit-segtree.cpp)

# 数据结构 · 2D K-D Tree

- **适用问题**：二维静态点集矩形区域点权求和、平面最近欧氏距离查询。
- **复杂度**：建树 $\mathcal{O}(n \log n)$，矩形查询 $\mathcal{O}(\sqrt{n})$，平面最近点平均 $\mathcal{O}(\log n)$。

[C++ 源码](../templates/15-data-structures/kd-tree.cpp)

# 数据结构 · 普通与可持久化 01-Trie

## 集合最大异或（T01）

非负 31 位整数。先 `T01::init()`，再 `T01::insert(x)`，非空时用 `T01::max_xor(x)` 查询。每次操作走 31 层。

[C++ 源码](../templates/15-data-structures/binary-trie.cpp)

## 区间最大异或（PTR）

默认存低 30 位。先 `PTR::init()`，令 `rt[0] = 0`，依次 `rt[i] = PTR::insert(rt[i-1], a[i])`。非空区间 $[l,r]$ 调 `PTR::max_xor(rt[l-1], rt[r], x)`。每次插入新建 `PTR_B + 2` 个节点。

[C++ 源码](../templates/15-data-structures/persistent-trie.cpp)

# 数据结构 · 普通并查集与带权并查集

## 普通并查集（DSU）

- **适用问题**：只加边的连通性、连通块大小。路径压缩配合按大小合并，单次均摊 $\mathcal{O}(\alpha(n))$。
- **用法**：点号 1..n，先调 `DSU::init(n)`。`DSU::unite(a, b)` 返回是否成功合并，`DSU::find(a) == DSU::find(b)` 判连通，`DSU::sz[DSU::find(a)]` 取块大小。

[C++ 源码](../templates/15-data-structures/dsu.cpp)

## 带权并查集（WDSU）

- **适用问题**：维护势能差，判断新约束与已有约束是否矛盾。
- **用法**：先调 `WDSU::init(n)`。`WDSU::unite(x, y, w)` 表示 $pot[x]-pot[y]=w$，返回假表示矛盾。
- 查询先对两点调用 `find`。根相同时，`d[x] - d[y]` 为两点势能差。

[C++ 源码](../templates/15-data-structures/dsu-weighted.cpp)

# 数据结构 · 可撤销并查集（按大小 / 按高度）

- **适用问题**：线段树分治、搜索回溯。以下两版二选一，均不做路径压缩。
- **复杂度**：查找、合并 $\mathcal{O}(\log n)$，每撤销一次成功合并 $\mathcal{O}(1)$。
- **用法**：`init(n)` 后记 `int snap = top;`，执行若干次 `unite(x, y)` 后用 `rollback(snap)` 恢复。`comps` 为连通块数，合并失败不入栈。

## 按大小合并（RDSU）

非根的 `sz` 不变，栈只存子根。需要连通块大小时读 `sz[find(x)]`。

[C++ 源码](../templates/15-data-structures/dsu-rollback.cpp)

## 按高度合并（HDSU）

单点高度为 0，等高合并时父根才增高。点号从 1 开始，负号记录这次增高。

[C++ 源码](../templates/15-data-structures/dsu-height.cpp)

# 数据结构 · 可持久化并查集

- **适用问题**：保留历史版本连通性，支持回退到任意版本查询/合并（可持久化数组 + 按秩合并）。
- **复杂度**：单次查询/合并 $\mathcal{O}(\log^2 n)$，空间 $\mathcal{O}((n+q)\log n)$。

- **用法**：`rt[0] = init(n)`，从版本 `v` 合并用 `rt[i] = unite(rt[v], x, y)`，查询用 `same(rt[v], x, y)`；`find(rt, x)` 返回线段树叶节点号，根顶点号为 `fa[u]`。

[C++ 源码](../templates/15-data-structures/persistent-dsu.cpp)

# 数据结构 · 无旋 Treap（文艺平衡树 / 序列维护）

- **适用问题**：PBDS 有序树不支持的**序列区间翻转、区间剪切平移、区间插入删除与懒标记维护**。
- **复杂度**：$O(n)$ 笛卡尔树建树；单次分裂、合并、翻转、剪切均期望 $\mathcal{O}(\log n)$，$n \le 2\cdot 10^5$ 稳过。
- **用法**：`FHQ::init()` → `FHQ::root = FHQ::build(a, n)`（1-based）→ `FHQ::flip_range(l, r)` / `FHQ::move(l, r, p)`；删除子树可调 `FHQ::recycle(u)` 复用空间；若同时维护区间加/推平/翻转，推平覆盖加标记，且维护**不对称信息（最大前后缀、区间哈希）**时翻转须同步 `swap(pre, suf)`。

[C++ 源码](../templates/15-data-structures/fhq-treap.cpp)

# 数据结构 · 无旋 Treap（维护 fa 指针反查节点位置）

- **适用问题**：序列维护中既要支持**区间翻转/剪切**，又要**给定节点编号反查其当前排名**（如“把编号 `id` 移到队首/查 `id` 排第几”）。
- **复杂度**：单次 `FP::pos(u)` 沿 `FP::fa` 上跳并自顶向下下传路径懒标记，期望 $\mathcal{O}(\log n)$。
- **用法**：`FP::init()` 后记录新建节点编号 `id[i] = FP::node(v)` 并合并进 `FP::root`；随时调用 `FP::pos(id[i])` 得当前 1-based 位置。要点：`FP::split` 必须清零分离根的 `FP::fa`，`FP::pos` 统计前必须先自顶向下 `FP::down`。

[C++ 源码](../templates/15-data-structures/fhq-pos.cpp)

# 数据结构 · 无旋 Treap（权值分裂、前驱后继与重叠合并）

- **适用问题**：动态多重集的排名、第 $k$ 小、前驱后继及值域重叠合并。
- **复杂度**：常规操作期望 $\mathcal{O}(\log n)$；`FV::merge_overlap` 合并大小为 $m \le n$ 的两棵树均摊 $\mathcal{O}(m \log(n / m))$。
- **用法**：`FV::init()` 后各根置 0。查询无需分裂（`kth` 须保证 `1 <= k <= sz[u]`），合并用 `rt = FV::merge_overlap(x, y)`。

[C++ 源码](../templates/15-data-structures/fhq-val.cpp)

# 数据结构 · 可持久化无旋 Treap（权值版）

- **适用问题**：可持久化多重集。修改期望 $\mathcal{O}(\log n)$ 时间与空间，查询不克隆。
- **用法**：`PFHQ::init()` 后令 `rt[0] = 0`，修改返回新根，查询传版本根。

[C++ 源码](../templates/15-data-structures/persistent-fhq.cpp)

# 数据结构 · 可持久化文艺平衡树（可持久化懒标记与区间复制）

- **适用问题**：历史版本插删、翻转、区间和与复制。单次期望 $\mathcal{O}(\log n)$ 时间与空间。
- **用法**：`PRP::init()` 后按版本存根。翻转先克隆再改，复制用 `split` 拆出区间再 `merge`。

[C++ 源码](../templates/15-data-structures/persistent-rope.cpp)

# 数据结构 · Splay 树

- **适用问题**：动态维护有序集合（插入、删除、排名、第 $k$ 小，越界返回 `INT_MIN`），也是 LCT 的底层辅助树。
- **复杂度**：所有操作均摊 $\mathcal{O}(\log n)$。

[C++ 源码](../templates/15-data-structures/splay.cpp)

# 数据结构 · Link Cut Tree（动态树）

- **适用问题**：动态森林连边（`LCT::link`）、删边（`LCT::cut`）、连通性判定、单点改权与路径异或和。
- **复杂度**：所有操作均摊 $\mathcal{O}(\log n)$，空间 $\mathcal{O}(n)$。

[C++ 源码](../templates/15-data-structures/lct.cpp)

# 数据结构 · 析合树

- **适用问题**：维护排列的所有连续段（值域连续子区间）结构与连续段总数。
- **复杂度**：构建 $\mathcal{O}(n \log n)$，空间 $\mathcal{O}(n)$。

[C++ 源码](../templates/15-data-structures/divide-combine-tree.cpp)
