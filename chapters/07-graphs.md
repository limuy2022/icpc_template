# 图论 · 范围、建图与树的重心

按 OI Wiki 图论目录整理。GNU C++17，点编号为 1..n，HLD 位置也为 1..n，区间采用左闭右开。容量、权值用 long long，累加超界时使用 i128。

## 树的重心

- 删除点 u 后的每个连通块大小都不超过原树的一半，则 u 是重心。令子树大小为 size，最大块大小为 $\max(n-\mathrm{size}[u],\max_{v\in\operatorname{child}(u)}\mathrm{size}[v])$。
- 树有一个或两个重心，两个重心必相邻。重心使到全部点的距离之和最小，删除重心适合做点分治。
- 树的直径中心最小化最远距离，树的重心最小化距离总和，两种目标应按题意选择。

[C++ 源码](../templates/07-graphs/tree-centroid.cpp)

- 输入为无自环、无重边的连通无向树，每条边用 add_undirected 加入。tree_centroids(g) 返回个数，编号写入 centroid。时间与空间均为 $\mathcal{O}(n)$。
- 带非负点权时，将大小改为权值和，条件改为每块权值不超过总权一半。负点权不满足这些结论。
- 换根求距离和，根答案为深度总和，从 u 到子节点 v 有 $F(v)=F(u)+n-2\mathrm{size}[v]$。

## 图论模板的边界约定

- 复用常用章的链式前向星。SCC 加有向边（Tarjan 逆拓扑序）。割点与桥的模板成对加边，用 (arc+1)/2 判断父边。
- 本部分共享 ll、i128、u64 类型别名（见数论章）。
- **容量**：n 点 m 边取 GN > n，有向图 GA > m，无向图 GA > 2m。残量弧从 2 编号时 GA > 2m+1，另计超级源汇及附加边。2-SAT 每个变量拆两点，每个二元子句两条弧。

# 图论 · 点分治（树上距离计数）

- **适用问题**：统计带权树上距离不超过 $K$ 的无序点对，时间 $\mathcal{O}(n\log^2 n)$。
- **用法**：先调 `CD::init(n)`，用 `CD::g.add_undirected(u,v,w)` 建树，再调 `CD::centroid_decomp_pairs(n, K)`。

[C++ 源码](../templates/07-graphs/centroid-decomp.cpp)

# 图论 · 树的直径与 $O(1)$ RMQ LCA

- **适用问题**：两次 BFS 求非负权树直径端点；欧拉序 ST 表支持 $\mathcal{O}(1)$ 回答任意两点 LCA。TreeGraph g 双向建边，tree_diameter(g) 返回长度与端点，ELCA::build(g,rt) 后调 ELCA::query(u,v)。

[C++ 源码](../templates/07-graphs/tree-diam-lca.cpp)

# 图论 · 树链剖分 HLD

- **适用问题**：树上两点路径修改/查询、子树修改/查询、在线 $\mathcal{O}(\log n)$ 求 LCA。
- **复杂度**：预处理 $\mathcal{O}(n)$；单次 LCA $\mathcal{O}(\log n)$；路径操作拆成 $\mathcal{O}(\log n)$ 段连续区间，配线段树总计 $\mathcal{O}(\log^2 n)$。
- **用法**：`Graph g(n)` 无向建树 → `HLD::build_hld(g, root)` → `HLD::lca(u, v)` 或 `HLD::path(u, v, callback)`（回调区间为左闭右开 `[l, r)`，子树为 `[HLD::pos[u], HLD::pos[u] + HLD::sub[u])`）。

## 双 DFS 重链剖分

重儿子取子树最大的儿子。重链连续，子树也连续，调用 HLD::build_hld(g,root)，子树 u 对应 $[\mathrm{pos}[u],\mathrm{pos}[u]+\mathrm{sub}[u])$。

[C++ 源码](../templates/07-graphs/hld.cpp)

- 输入为连通树。预处理 $\mathcal{O}(n)$，一次路径拆成 $\mathcal{O}(\log n)$ 段，LCA 为 $\mathcal{O}(\log n)$。
- HLD::path 的段次序和方向适用于和、最大值等交换运算。矩阵积、字符串等需分 u/v 两侧收集，再按方向合并。
- 边权放在较深端点的位置，root 位置放单位元，调用时 edge_values=true，最后一段排除 LCA。

# 图论 · HLD 区间维护与换根

## 区间加、区间和线段树

[C++ 源码](../templates/07-graphs/range-add-sum.cpp)

- 先 HLD::build_hld(g) 与 SEG::init(g.n)，再按原点权 w[u] 对 HLD::pos[u] 单点加入。输入满足 $1\leq l\leq r\leq n+1$，所有和、懒标记及乘积须在 ll 范围内。
- 路径加用 `HLD::path(u,v,[&](int l,int r){SEG::add(l,r,delta);});`。
- 路径和用 `HLD::path(u,v,[&](int l,int r){ans+=SEG::get(l,r);});`。点权子树和用 `SEG::get(HLD::pos[u],HLD::pos[u]+HLD::sub[u])`。
- 本实现路径操作 $\mathcal{O}(\log^2 n)$，固定根的子树操作 $\mathcal{O}(\log n)$。初始逐点加入成本为 $\mathcal{O}(n\log n)$。

## 换根后的子树

- 设预处理根不动、逻辑根改为 r。u=r 时，新子树是整棵树。
- 若 u 不是 r 的祖先，新子树仍是原来的子树区间。祖先关系可用 pos、sub 判断。
- 若 u 是 r 的严格祖先，找到 u 到 r 路径上紧邻 u 的孩子 c，新子树是整棵树去掉 c 的原子树，即至多两个区间。
- 寻找 c 可沿链顶向上跳，或用倍增把 r 提升到 dep[u]+1。处理边权时另核对边界边是否计入。
- 长链剖分按子树最大深度选重儿子，常用于按深度 DP 与 k 级祖先；此处模板按子树大小剖分。

# 图论 · 树上差分与换根 DP

- **适用问题**：批量路径加，最后一次性读取每个点或每条边的总贡献。若边改边查，用 HLD 区间维护。
- **复杂度**：预处理与汇总各 O(n)，每次修改 O(log n)，换根 O(n)，空间 O(n)。
- **用法**：依赖链式前向星与 HLD。非空无向树先 TD::init(g,root)，再逐条 TD::add(u,v,w,edge)，最后只调用一次 TD::finish()，读取 TD::d[u]。同批不要混用点和边。边权记在较深端点，根不代表边。
- **换根**：初始化后可单独调用 TD::reroot()，TD::sum[u] 为从 u 出发的距离和。

[C++ 源码](../templates/07-graphs/tree-diff.cpp)

## 从距离和推广到其他换根状态

先自底向上合并儿子的贡献，再自顶向下传入父侧贡献。向某个儿子传递时排除它自身。可逆的和直接减，最大值维护前两名及来源，一般结合运算用儿子序列的前后缀合并。带边权的距离和转移把变化量乘上该边权。

# 图论 · 树上启发式合并

- **适用问题**：离线回答“每棵子树内颜色种数 / 众数 / 满足某条件的点对数”等无修改子树统计题。
- **复杂度**：时间 $\mathcal{O}(n \log n)$（配合哈希/桶维护单点 $\mathcal{O}(1)$），空间 $\mathcal{O}(n)$，$n \le 2\cdot 10^5$ 稳过。
- **用法**：先建无向树 `g`，调用 `subtree_distinct_colors(g, col, C)` 后读 `subtree_colors[1..n]`；按题只需改 `add`/`del` 维护的统计量。

## DSU on Tree，统计每个子树的不同颜色数

函数内部调用 HLD::build_hld(g)，复用 sub、son、pos、rev。颜色需预先离散化到 $[0,C)$，点 u 的颜色读 col[u]，C 不超过 GN。答案写入 subtree_colors。

[C++ 源码](../templates/07-graphs/dsu-on-tree.cpp)

- 顺序为轻子树算完清空、重子树算完保留、加入轻子树与当前点、读取答案、按 keep 决定是否清空。
- 每个点只会经轻边被重复加入 $\mathcal{O}(\log n)$ 次，单次计数增删 $\mathcal{O}(1)$，总时间 $\mathcal{O}(n\log n)$。
- count 记录当前保留集合中每种颜色的频次。若要维护“频次最大颜色之和”，还要同步维护频次桶或可恢复的最大值。
- 清空时需要同步清空全部辅助信息；只把颜色 count 减回 0，却保留旧最大值，会污染后续子树答案。

## 容器小并大

- 另一种实现为每个子树维护 set/map，合并时把小容器插入大容器，再释放小容器。
- 用有序容器单次插入 $\mathcal{O}(\log n)$，常见总成本 $\mathcal{O}(n\log^2 n)$。必须按容器实际大小决定合并方向。
- 多重计数用 map 记录次数；set 仅能表示是否出现。动态删除、路径查询需另选数据结构，离线子树合并的假设是树结构和询问已知。

# 图论 · 树哈希与同构

- **适用问题**：判断两棵有根树/无根树是否同构、统计本质不同子树个数。
- **复杂度**：时间与空间 $\mathcal{O}(n)$。
- **用法**：有根树直接调 `rooted_tree_hash(g, root, salt)`；无根树先用 `tree_centroids(g)` 求重心（1 或 2 个），对每个重心算哈希后排序比较。

## 无序有根树，双 64 位哈希

对子节点哈希做可交换聚合，避免邻接表次序影响结果。下面返回根处哈希，输入为连通树。

[C++ 源码](../templates/07-graphs/tree-hash.cpp)

- 比较两棵树必须共用同一组 salt，分别用两个独立 salt 得到一对哈希。先比较点数，再比较哈希。
- 无根树求一个或两个重心，分别以重心为根计算哈希，将结果排序后比较。空树须先单独处理。
- 无符号 64 位加乘按 $2^{64}$ 回绕是刻意的模运算。它有碰撞可能，双哈希不能提供确定性同构证明。
- 带点标号时，将标号的混合值作为节点初值；带边标号时，将边标号与对应子树哈希一起混合。
- 有序树的子节点顺序有意义，应按顺序滚动合并；交换求和会丢失次序信息。

## 确定性 AHU 编码

- 自底向上，将一个点的全部子节点类型编号排序，用该编号序列作为 key，分配唯一的新类型编号。
- 两棵树必须共用“序列到编号”的字典。分别建立字典后恰好得到相同整数编号，不能说明同构。
- 无根树仍先取重心。双重心时也可拆掉重心间的边，为两个半树编码后排序成一对。
- 排序版常用 $\mathcal{O}(n\log n)$ 级别时间与 $\mathcal{O}(n)$ 结构空间；字典比较长序列的具体成本要计入。

# 图论 · 欧拉路径与虚树

- **适用问题**：有向图/无向图一笔画（经过每条边恰一次），支持重边与自环。
- **复杂度**：当前弧优化 $\mathcal{O}(V + E)$（不会被菊花图/重边卡成 $\mathcal{O}(E^2)$）。
- **用法**：边表 edges[0..m-1]，euler_path(n,edges,m,directed,path) 成功时写 path[0..m]，失败返回 false。

[C++ 源码](../templates/07-graphs/euler-path.cpp)

## 虚树构建

- **适用问题**：多组询问每次给 $k$ 个关键点（$\sum k \le 2\cdot 10^5$），把原树压缩成仅含 $\le 2k$ 个点的虚树再跑树形 DP。
- **复杂度**：单次建树 $\mathcal{O}(k \log k)$（依赖 `hld.cpp` 的 `HLD::pos[]` 与 `HLD::lca`）。
- **用法**：先对原树跑 `HLD::build_hld(g, 1)`，调 `auto [nodes, edges] = build_virtual_tree(keys);`，`nodes[0]` 为虚树根。

[C++ 源码](../templates/07-graphs/virtual-tree.cpp)

# 图论 · 强连通分量 SCC

- **适用问题**：有向图缩点成 DAG（之后跑拓扑 DP / 最长路 / 可达统计）、2-SAT 基础模块。
- **复杂度**：Tarjan 单遍 DFS 时间与空间 $\mathcal{O}(V + E)$。
- **用法**：`SCC::init(n)` → `SCC::add(u, v)` 加有向边 → `SCC::build()` → 读 `SCC::cnt` 与 `SCC::id[1..n]`（按逆拓扑序编号，跨分量边满足 `SCC::id[u] > SCC::id[v]`）。

## Tarjan 强连通分量

强连通分量中的任意两点互相可达。将各分量缩成点，得到有向无环图，适合继续做拓扑 DP。

[C++ 源码](../templates/07-graphs/scc.cpp)

- 分量从 1 开始编号。按编号从小到大枚举时，每个分量的所有后继都已处理。
- 原图可以非连通、有自环或重边。构造缩点图时忽略同分量边；若做度数或计数，需要按题意去掉重边。

## Tarjan 版本的 low 判定

- 每点记录 dfn、low 和是否在栈。DFS 子节点回来用 low[v] 更新；遇到仍在栈中的已访问点，用 dfn[v] 更新。
- 当 low[u]=dfn[u]，弹栈直到 u，形成一个 SCC。指向已出栈点的边不能继续降低 low[u]。
- Tarjan 弹栈编号常为逆拓扑序，Kosaraju 也可因遍历方向不同而反转编号。使用 2-SAT 赋值前必须核对本实现的顺序。
- Gabow 用两个栈维护候选根，也能线性求 SCC。选择一种已经验证的实现，缩点后的应用相同。

# 图论 · 2-SAT

- **适用问题**：给定若干二元布尔约束（如“$x_i = a$ 或 $x_j = b$”、“若 $A$ 则 $B$”），判断是否有解并构造一组赋值。
- **复杂度**：时间与空间 $\mathcal{O}(n + m)$（点数 $2n$）。
- **用法**：先 `SCC::init(2 * n)` → 用 `add_or`/`imply`/`force` 加约束 → 调 `solve_2sat(n)`；返回 `true` 时答案在 `sat_value[1..n]`。

## 文字、蕴含图与赋值

变量 x_i 的两个文字编号为 2i-1（假）与 2i（真），i 从 1 开始。要求 2*n < GN，先调用 SCC::init(2*n)。

[C++ 源码](../templates/07-graphs/two-sat.cpp)

- 子句 $A\vee B$ 加边 $\neg A\to B$、$\neg B\to A$。本实现 SCC 编号为逆拓扑序，故选择编号更小的文字为真。
- 同一变量与其否定在同一 SCC 中，当且仅当无解。算法为 $\mathcal{O}(n+m)$，m 为子句数。
- `imply` 同时加入逆否蕴含。只手写一条边而漏掉逆否边，可能让 SCC 判定失去逻辑对应。

## 常见约束翻译

- 至少一个为真，用 `add_or(i,true,j,true)`；不能同时为真，用 `add_or(i,false,j,false)`。
- 恰好一个为真，加入上述两个子句。相等 $x_i=x_j$，加入两个方向的蕴含。
- 强制 x_i=true 用 force(i,true)。形如“不能同时选择状态 a,b”用 add_or(i,!a,j,!b)。
- “至少三个里一个为真”不是一般 2-CNF 子句。不能仅凭引入一个变量就无条件转成等价 2-SAT。
- solve_2sat(n) 返回是否有解。有解时读 sat_value，题目要求字典序最小解时还需要额外处理。

## 例子

[C++ 源码](../templates/07-graphs/two-sat-example.cpp)

## 高频约束与前缀优化建图

- **常用二元约束**：`x == y` 等价 `imply(x,0,y,0); imply(x,1,y,1)`；`x != y` 等价 `add_or(x,0,y,0); add_or(x,1,y,1)`；至少一个为真 `add_or(x,1,y,1)`；至多一个为真 `add_or(x,0,y,0)`。
- **前缀优化建图（一组 $k$ 个点至多选 1 个）**：直接两两连边是 $\mathcal{O}(k^2)$；建前缀虚点 $p_i$ 表示“前 $i$ 个至少选了 1 个”，连 $x_i \to p_i$、$p_{i-1} \to p_i$、$p_{i-1} \to \neg x_i$（并配逆否边），点数边数均降至 $\mathcal{O}(k)$！

# 图论 · 割点、桥与点双连通分量

## 无向图 DFS，支持重边

每个非自环边有唯一编号，两条弧以 (arc+1)/2 取得同一个无向边号。用 CUT::add(g,u,v) 成对加边，它跳过自环。建图后调用 CUT::build_cuts(g)。

[C++ 源码](../templates/07-graphs/undirected-cuts.cpp)

- 时间与空间 $\mathcal{O}(n+m)$。根是割点当且仅当 DFS 树孩子数>1；非根看是否有孩子 low[v]>=tin[u]。
- 树边是桥当且仅当 low[v]>tin[u]。必须按父边编号跳过，重边会提供另一条回到父点的边。

# 图论 · 边双、点双与圆方树

## 边双连通分量

删掉全部桥后，剩下图的连通块就是边双分量。先对同一张图调用 CUT::build_cuts(g)。edge_bcc(g) 返回分量数，编号写入 ebcc_id。

[C++ 源码](../templates/07-graphs/edge-bcc.cpp)

- 桥两端的分量必不同，把桥连接相应分量，得到桥森林。原图连通时缩点后是一棵树。
- 两点之间所有路径都经过的桥，对应缩点树上两分量之间的路径。桥数可用树上距离求。
- 连通无向图若要添加最少边使其无桥，桥树有 L 个叶子时需要 $\lceil L/2\rceil$ 条；原图已经无桥时为 0。
- 非连通图必须先明确是否同时要求连通，不能把各树的叶子数随意套入连通图公式。

## 点双连通分量

- 第 i 个点双块的顶点在 CUT::ver 的半开区间 [off[i],off[i+1])，0 ≤ i < bc，采用“桥单独为两点块、孤立点为单点块”的约定。
- 一个割点可以属于多个点双块，每条非自环边属于唯一点双块。点双块不应被当作顶点的不相交划分。
- 弹边栈时遇到当前树边才停止；顶点用 stamp 去重，不能在 DFS 搜索过程中把整个点栈随意清空。

## 圆方树（块割森林）

[C++ 源码](../templates/07-graphs/block-cut-forest.cpp)

- 先调用 CUT::build_cuts(g)。原点为 1..n，方点从 n+1 开始。按建成后的点和弧数核对 GN、GA。非连通图得到森林。该“所有原顶点+所有块”的版本中，原图孤立点与它的单点块相连。
- 两原点之间的圆方树路径描述依次经过的割点和点双块。做“必经点”计数时，注意是否排除两个询问端点。
- 块节点的权值或统计含义要单独定义，直接沿树路径求和可能重复计入割点。
- 常见的“只保留割点与块节点”版本省掉非割点圆点，需要记录每个非割点所属块，不能混用两个版本的编号。

# 图论 · 支配树（Lengauer-Tarjan）

- **适用问题**：求有向图从源点 `rt` 出发每个点的直接支配点 `DOM::idom[u]`。DOM::init(n) 后 DOM::g.add(u,v)，最后 DOM::build(rt)。
- **复杂度**：时间 $\mathcal{O}((V + E) \log V)$，空间 $\mathcal{O}(V + E)$。

[C++ 源码](../templates/07-graphs/dominator-tree.cpp)

# 图论 · 最短路（Dijkstra / SPFA / Johnson）

- **适用问题**：链式前向星 SP::WG g。g.init(n) 后 g.add(u,v,w)。非负权 SP::dijkstra(g,s)，负权 SP::spfa(g,src,k)，读 SP::dis[1..n]。
- **复杂度**：单源堆优化 O(n+m log(m+2))，SPFA 最坏 O(nm)。SP::johnson(g,visit) 做一次 SPFA 和 n 次 Dijkstra，visit(s,dis) 当场读该行。负环返回 false，不可达为 SP::INF。

[C++ 源码](../templates/07-graphs/shortest-path.cpp)

# 图论 · 多源 BFS 与 0-1 BFS

- **适用问题**：从任一起点出发，最少换乘、最少破墙、改变方向次数最少。把一次付费动作映射为权 1，免费动作映射为权 0。
- **复杂度**：时间与空间 O(n+m)，多个起点同时入队即可，无需分别跑图。
- **用法**：复用链式前向星 Graph。g.init(n) 后 g.add(u,v,w)，源点填入 src[1..k]，调 BFS01::bfs01(g,src,k)，读 BFS01::dis[v]，不可达为 INT_MAX。首次出队才定型，首次入队就标记会漏掉后来的免费路径。

[C++ 源码](../templates/07-graphs/zero-one-bfs.cpp)

## 建图前先判断状态

- **到最近出口**：有向图反向建边，把所有出口同时入队。全是单位边时用普通队列，首次到达即最优。
- **网格最少转弯**：状态为 (行,列,朝向)。直行免费，换向付费。初始朝向任选时放入四个起点，终点对朝向取最小。
- **同色传送**：每种颜色建一个中转点，进入付费，离开免费，避免同色两两连边。
- **两个不同正权**：不能统一减掉较小权值，路径边数可能不同。一般非负边权用 Dijkstra。

## 最短路计数与必经点

严格正权时按距离递增沿紧边 d[u]+w=d[v] 做 DP，源点方案数置 1。若有零权边，先检查紧边图是否有环。能从源到达且能走到终点的零权环会产生无穷多条最短游走。判断所有最短路的必经点可在紧边图建支配树。

# 图论 · $k$ 短路与同余最短路

- **适用问题**：`kth_shortest_path(g,s,t,k)` 用反图 Dijkstra 估价 + A\* 求第 $k$ 短路；`mod_shortest_path_count(a,n,L)` 求非空正整数集的非负整数组合在 $[0,L]$ 内可表出个数。最小元素须小于 MOD_SP_N，有限距离须小于 SP::INF，答案须能存入 ll。

[C++ 源码](../templates/07-graphs/kth-path.cpp)

## 同余最短路与差分约束转化

- **同余最短路（无限背包凑数计数）**：问 $[L, R]$ 内有多少个 $S$ 能写成 $\sum a_i x_i\ (x_i \ge 0)$；选最小 $a_0$ 作模数建 $0..a_0-1$，连 $r \to (r + a_i) \bmod a_0$ 权 $a_i$，求得 `dis[r]` 后 $[0, X]$ 内可凑出个数为 $\sum_{r} \max(0, \lfloor (X - \text{dis}[r]) / a_0 \rfloor + 1)$。
- **差分约束**：不等式 $x_v - x_u \le w$ 连 $u \to v$ 权 $w$，建超级源连所有点权 $0$，跑最短路得最大解（SPFA 有负环则无解）；求最小解把约束化成 $x_v - x_u \ge w$ 跑最长路。

# 图论 · MST 与拓扑排序

- **适用问题**：Kruskal 最小生成树 `mst_kruskal(n,edges,m,ans)`（原地排序，不连通返回 false）、Kahn 拓扑排序 topo_sort(g,ord) 写 ord[1..n]，有环返回 false。

[C++ 源码](../templates/07-graphs/mst-topo.cpp)

## 高频转化套路

- **Borůvka 求解完全图 MST（边权为异或 / 绝对值 / 点权和）**：当边数 $O(n^2)$ 无法显式建图时，每轮为每个连通块用 01-Trie / 线段树找连向外部的最小边并合并，最多 $\lceil \log_2 n \rceil$ 轮即完成。
- **严格次小生成树**：先求 MST，枚举每条非树边 $(u, v, w)$，用树上倍增查路径最大边权 $mx_1$ 与严格次大边权 $mx_2$，用 $w - (w > mx_1 ? mx_1 : mx_2)$ 更新答案。
- **反图拓扑 + 大根堆（菜肴制作 / 让小编号尽量靠前）**：正图小根堆只能求“字典序最小”；若要求“1 尽量靠前、其次 2 尽量靠前”，必须建**反图跑大根堆拓扑**再将序列翻转！

# 图论 · 最小树形图与 Kruskal 重构树

朱刘算法 O(VE) 求最小外向树。两段均改写 edges[0..m-1]，点从 1 编号。
[C++ 源码](../templates/07-graphs/dmst.cpp)

## Kruskal 重构树 · O(E log E) 建树，LCA 点权为最小瓶颈
[C++ 源码](../templates/07-graphs/kruskal-tree.cpp)

# 图论 · 最小斯坦纳树

- **适用问题**：在非负权无向图中求连接全部 $k$ 个指定点的最小权连通子图，可使用其他点。
- **复杂度**：$\mathcal{O}(n \cdot 3^k + m \log m \cdot 2^k)$，适合 $k \le 10$。
- **用法**：顶点从 1 编号，`steiner_tree(g,keys,k)` 传入 ForwardStar<ll> 和 keys[0..k-1]；关键点不连通返回 `-1`。

[C++ 源码](../templates/07-graphs/steiner-tree.cpp)

# 图论 · 二分图最大匹配（Hopcroft-Karp）

- **适用问题**：大规模二分图最大匹配、最小点覆盖、最大独立集、DAG 最小路径覆盖。
- **复杂度**：Hopcroft-Karp 为 $\mathcal{O}(E\sqrt{V})$，空间 $\mathcal{O}(V + E)$，左/右部 $10^5$ 级稀疏图可过。
- **用法**：`Graph g(L)` 仅加左到右边 → 调 `HK::hopcroft_karp(g, R)` 返回最大匹配数，匹配对象存于 `HK::left_match` / `HK::right_match`。

## Hopcroft-Karp，左部与右部分开编号

左点编号 $[1,L]$，右点编号 $[1,R]$，g 只建左到右的边。L、R 均小于 GN。调用 HK::hopcroft_karp(g,R)，匹配记录在 HK::left_match 和 HK::right_match。时间 $\mathcal{O}((L+R+m)\sqrt{L+R})$。

[C++ 源码](../templates/07-graphs/hopcroft-karp.cpp)

- BFS 找最短增广路长度，DFS 只走分层边，一轮求多条最短增广路。匹配中每个点最多关联一条匹配边。
- 下一页给出逐个左点找增广路的匈牙利算法（Kuhn）。
- 也可建单位容量流网，源点到左部、左到右、右部到汇点，最大流值就是最大匹配大小。

# 图论 · 二分图最大匹配（匈牙利算法）与稳定匹配

- **适用问题**：中小规模二分图最大匹配（代码极短，考场最好手敲）。
- **复杂度**：最坏 $\mathcal{O}(Lm)$，$L \le 500$ 稳过，更大用前一页 Hopcroft-Karp。
- **用法**：`Graph g(L)` 仅加左到右边 → 调 `KUHN::kuhn(g, R)` 返回最大匹配数，右点匹配结果在 `KUHN::match[1..R]`（`0` 未匹配）。

## Kuhn，逐个左点找增广路

左部用 Graph(L) 建链式前向星，只加左到右的边。左、右各自从 1 编号，R 小于 GN。返回最大匹配数。KUHN::match[v] 为右点 v 匹配到的左点，0 表示未匹配。

[C++ 源码](../templates/07-graphs/kuhn.cpp)

- 右点尚未匹配时直接占用。右点已匹配时，先尝试给原左点换一个搭档，递归成功后再改匹配。
- 用全局递增时间戳 `KUHN::tim` 标记本轮访问过的右点，每轮最多访问每个右点一次，且免去每轮及多测清空 `KUHN::vis`。
- 时间 $\mathcal{O}(L+R+Lm)$，额外空间 $\mathcal{O}(L+R)$，m 为边数。大图可用前一页的 Hopcroft-Karp。两侧可以交换时，可把点数较少的一侧作为左部。
- 若要恢复左部匹配，从所有已匹配的右点反填即可。带费用的完整指派见带权匹配页。

## 稳定匹配（Gale-Shapley）

填 SM::pref_m 和 SM::pref_w，调 SM::stable_match(n)，读 SM::match_m，时间 $\mathcal{O}(n^2)$。

[C++ 源码](../templates/07-graphs/stable-match.cpp)

# 图论 · 二分图判定与匹配结论

## BFS 染色，检查每个连通分量

[C++ 源码](../templates/07-graphs/bipartite-color.cpp)

- 无向图为二分图当且仅当没有奇环。自环直接破坏二分性，重边不影响判定。调用 bipartite_color(g) 判定，有解时读 color。时间 $\mathcal{O}(n+m)$。
- 一般图的匹配不能直接使用二分图算法。给定固定左右部时，先核对每条边都跨越左右部。

## 最小点覆盖与最大独立集

- Kőnig 定理，二分图最小点覆盖大小等于最大匹配大小。最大独立集大小为总点数减最小点覆盖大小。
- 先对同一张图调用 HK::hopcroft_karp(g,R)。从所有未匹配左点出发，沿“左到右走非匹配边，右到左走匹配边”搜索。
- 可达左点集合为 Z_L、可达右点集合为 Z_R，最小点覆盖为 $(L\setminus Z_L)\cup Z_R$。

[C++ 源码](../templates/07-graphs/minimum-vertex-cover.cpp)

- Hall 定理，左部存在全覆盖匹配当且仅当任意 $S\subseteq L$ 均满足 $|N(S)|\geq|S|$。
- DAG 最小顶点不交路径覆盖，拆左右副本，每条有向边接左 u 到右 v，答案为 $n-|M|$。一般有向图先满足 DAG 条件。
- DM 分解可按交替可达与强连通性划分最大匹配结构。关键点/边是否属于所有最大匹配，不能仅凭当前一次匹配是否选中判断。

# 图论 · 二分图带权匹配 Hungarian

- **适用问题**：稠密二分图最小权/最大权完美匹配（指派问题），比费用流快一个数量级。
- **复杂度**：时间 $\mathcal{O}(n^2 m)$（方阵 $\mathcal{O}(n^3)$），空间 $\mathcal{O}(n + m)$，$n, m \le 500$ 稳过。
- **用法**：`KM::init(n, m)` → 填 1-based 矩阵 `KM::w[1..n][1..m]`（求最大权取负）→ 调 `KM::hungarian(n, m)` 返回最小总权，方案在 `KM::assignment[1..n]`。

## 最小费用矩形指派

先 `KM::init(n, m)`，填写 1-based 权矩阵 `KM::w[1..n][1..m]`（$n \le m \le \text{KM\_CAP}$），调用 `KM::hungarian(n, m)` 返回最小总费用，每行所选列写入 `KM::assignment`。

[C++ 源码](../templates/07-graphs/hungarian.cpp)

- 时间 $\mathcal{O}(n^2m)$，方阵为 $\mathcal{O}(n^3)$，额外空间 $\mathcal{O}(n+m)$。可以有负费用。
- 最大总权值将 `KM::w` 取反后最小化；缺边用足够大的有限惩罚（`KM::init` 默认 `1LL << 50`）或改用费用流。

# 图论 · 一般图最大匹配（带花树 Blossom）

- **适用问题**：非二分图（含奇环）的无向图最大匹配（如两两配对问题）。
- **复杂度**：时间 $\mathcal{O}(V^3)$，空间 $\mathcal{O}(V + E)$，$V \le 500$ 稳过。
- **用法**：`Graph g(n)` 用 `add_undirected` 加边 → 调 `BL::blossom(g)` 返回最大匹配数，每个点的配对存于 `BL::match[1..n]`（`0` 表示未匹配）。

[C++ 源码](../templates/07-graphs/blossom.cpp)

# 图论 · 网络流 Dinic 最大流

[C++ 源码](../templates/07-graphs/dinic.cpp)

- 每条有向边连续调用 `add(u,v,w); add(v,u,0);`，保证 `i^1` 找到反向弧。
- 按 1-based 使用时，点号为 1 到 209，最多 5004 条原始边（按题调大数组）。多测清空 `head` 并设 `cnt = 1`。
- 头文件放在宏前，入口用 `signed main()`。拼接其他模板时注意 `#define int long long` 的作用范围。
- 一般时间界 $\mathcal{O}(V^2E)$。`dinic()` 返回本次新增流量，继续调用会沿用残量。

# 图论 · 最小割、建模与流算法选用

## 取出最小割

- 运行 `dinic()` 到无增广路后，最后一次失败的 `bfs()` 已在 `depth[]` 中标记出残量网络从 `s` 可达的所有点：**`depth[u] >= 0` 即为源侧 S，其余为汇侧 T**，无需再单独 BFS。
- 原始边从 S 指向 T 的满流正向弧构成一组最小割；原始边 `i` 的流量为 `line[i^1].val`。

## 常用模型

- 边容量直接建边；点容量把点 u 拆成 u_in→u_out，容量为点上限，其他边按入出端相接。
- 无向割边容量 c 可建两个方向各为 c 的原始边，跨任一 s-t 割只计算从 S 到 T 的方向。
- 最大权闭合子图，将正权点接源点，负权点接汇点，依赖 u 选中必须选 v 时加 u→v 的足够大容量边。答案为正权和减最小割。
- 二元选择问题通常把两个状态放在割两侧，跨侧惩罚写为边容量。先验证每个状态组合的割贡献，避免源侧/汇侧含义颠倒。
- 若要最小割中割边数最少，可将每条容量改为 $cB+1$，取 B 大于任意割可能包含的边数，确保容量优先；同时检查溢出。
- “无限容量”只需严格大于所有有限可行割的容量上界，按题目构造，不要盲目设为 LLONG_MAX 后参与加法。

## 高频经典建模速查

- **黑白染色最大权独立集（网格不相邻取数）**：将二分图/棋盘黑白染色，$S \to$ 白点（容量 $w_u$），黑点 $\to T$（容量 $w_v$），互斥相邻点连白 $\to$ 黑（容量 $\infty$）。最小割 = 最小点权覆盖，**最大权独立集 = 总点权 − 最小割**。
- **文理分科（二元选择 + 集合额外收益）**：选 A 得 $a_i$、选 B 得 $b_i$（$S \to i$ 连 $a_i$，$i \to T$ 连 $b_i$）。若集合 $P$ 全选 A 额外奖 $e_A$，新建虚点 $x$ 连 $S \to x$ 权 $e_A$ 且 $x \to i\ (i \in P)$ 权 $\infty$；全选 B 同理建 $y \to T$ 权 $e_B$ 且 $i \to y$ 权 $\infty$。**最大总收益 = 所有收益之和 − 最小割**。
- **切糕模型（变量取值 $1..R$，相邻差 $\le D$）**：每个点 $i$ 拆链 $S \to (i,1) \to \dots \to (i,R) \to T$，边 $(i,k) \to (i,k+1)$ 容量为选 $k$ 的代价 $v(i,k)$；约束 $x_u - x_v \le D$ 时对 $k > D$ 连 $(u,k) \to (v, k-D)$ 权 $\infty$，最小割即最小代价。
- **DAG 路径覆盖与最大反链**：每点拆 $u_{out} \to v_{in}$ 权 $1$，最小不相交路径覆盖 $= n - \text{maxflow}$；允许点相交时先 Floyd 传递闭包再拆点（等于最长反链大小，Dilworth 定理）。
- **最大密度子图（0/1 分数规划）**：二分答案 $g$ 判 $\max(|E'| - g|V'|) > 0$，可建 $S \to u$ 权 $U$、$u \to T$ 权 $U + 2g - \deg(u)$、无向原边双方向权 $1$（取 $U > m$），最小割 $< Un$ 则可行。
- **混合图欧拉回路**：无向边先任意定向，算 $d_u = \text{out}_u - \text{in}_u$（有奇数无解）。允许反悔的无向边建反向容量 $1$；$d_u > 0$ 连 $S \to u$ 权 $d_u/2$，$d_u < 0$ 连 $u \to T$ 权 $-d_u/2$，满流即有解。
- **多源多汇与时间分层图**：多源多汇建超级源汇；带时间步的疏散/调度问题按时间拆点 $(u, t)$，原地等待连 $(u, t) \to (u, t+1)$。

## 算法边界

- Ford-Fulkerson 每次找一条增广路，整数容量时间依赖最大流值 F。Edmonds-Karp 每次 BFS 找最短路，$\mathcal{O}(VE^2)$。
- Dinic 一轮分层后求阻塞流。ISAP 用到汇点的距离标号和 GAP；Push-Relabel 维护预流、高度与活动点，HLPP 加最高标号和全局重标号优化。
- 有理/浮点容量须重新设计正残量判断与停止条件。浮点容量还需选定误差阈值。

# 图论 · 最小费用流（Primal-Dual 势能 Dijkstra）

## 势能 Dijkstra + 首次可选 SPFA，允许负费用边

要求 s 与 t 不同且无可达负费用环。存在负权边时自动跑一次 SPFA 初始化势能，后续全用 `priority_queue` Dijkstra 增广，防卡常。

[C++ 源码](../templates/07-graphs/min-cost-flow.cpp)

- 先 `MCF::init(n)`，用 `MCF::add(u, v, cap, cost)` 加边（上限 `GN`/`GA` 见常用章）。返回 `{流量, i128 费用}`。
- `limit = K` 限流 $K$ 单位；`allow_stop = true` 在 `h[t] >= 0` 时停增广（最小费用任意流）；最大费用将边权取负。

# 图论 · 费用流 8 大变种与负环/上下界费用流

## 常见变种速查（小改动直接改 `min-cost-flow.cpp`）

- **1. 最小费用最大流**：默认 `MCF::min_cost_flow(s, t)`（无负环时自动首轮 SPFA 支持负权边）。
- **2. 限流最小费用流（恰好流 $K$）**：传 `MCF::min_cost_flow(s, t, K)`，检查返回流量是否等于 $K$。
- **3. 最大费用最大流**：加边时把 `cost` 取负，答案费用取负。
- **4. 最小费用任意流 / 最大收益可行流（不要求流满）**：传 `allow_stop = true`（`h[t] >= 0` 立即停止增广）。
- **5. 凸费用边（如流量 $f$ 费用 $af^2$）**：拆成容量 1、费用为差分 $c(k)-c(k-1)$ 的平行边（容量大时满流再动态加下一条）。
- **6. 多路增广（同价最短路极多时提速）**：每轮 Dijkstra 后在零改权边（`cost + h[u] - h[v] == 0`）上跑一次带 `vis[]` 防零环的 DFS。
- **7 & 8. 含负费用环最小费用流 & 上下界最小费用可行流/最大流**：使用下方 `BMCF`（负权边预满流转全正权上下界流，无下界负环流只需传 `lo = 0`）。

[C++ 源码](../templates/07-graphs/min-cost-flow-ext.cpp)

# 图论 · 上下界网络流

## Primal-Dual 路线

- 势能 h 给边改权 $c'(u,v)=c(u,v)+h(u)-h(v)$。所有可达正残量边的改权非负，才可用 Dijkstra。
- 初始费用全非负时 h=0 即可。存在负费用边时先求一次源点最短路作为初始势能，仍要求无可达负费用环。
- 一轮 Dijkstra 得距离 d，所有可达点更新 $h(v)\leftarrow h(v)+d(v)$。不可达点保持原值，不把 INF 加入势能。
- 从 s 到 t 的原始单位路费为 $d(t)-h(s)+h(t)$，此处 h 是更新前的势能。沿最短路增广，再在残量网络重复。
- 零改权边形成可行最短路结构，可一次发送多条最短路上的流。势能、距离、总费用应按数值范围选宽整数。

## 无源汇上下界可行流

每条原始边满足下界 l、上界 r，$0\leq l\leq r$。先令流量为下界，再为可调整量建容量 r-l 的边。

```text
balance[u] -= l; balance[v] += l for each original u -> v
add residual edge u -> v with capacity r-l; save its edge ID
create super source SS and super sink TT
if balance[v] > 0: add SS -> v with capacity balance[v]
if balance[v] < 0: add v -> TT with capacity -balance[v]
feasible iff maxflow(SS,TT) equals sum of positive balances
original flow on edge = l + reverse residual of its saved edge
```

- balance[v] 为下界造成的“流入减流出”。正值需要额外向外发送，因此由 SS 输入补偿；负值向 TT 输出补偿。
- 每条原边即使容量上界相同也单独保存编号。r<l 可立即判无解，balance 求和与超级源总容量须防溢出。

## 有源汇可行流、最大流、最小流

- 额外加入 t→s 的足够大容量边，再按上面做可行循环流。该辅助边上的流量是找到的一组可行 s-t 流值 base。
- 判可行后，删除 SS、TT 的所有边和 t→s 辅助边，必须把相应正反残量都清零，保留原边当前残量。
- 上下界最大流为 base+原残量网络上的 maxflow(s,t)。
- 上下界最小流为 base-原残量网络上的 maxflow(t,s)。若要求流值非负，可将反向增广 limit 设为 base。
- 上述 t→s 辅助边建模针对非负 s-t 流值。若问题允许负流值，需要重新定义可行流方向与辅助结构。
- 下界还带费用时，先计入固定费用 $\sum_e l_e c_e$，再解剩余模型；普通最大流的可行性过程不自动保证费用最优。

## 费用流经典建模套路

- **区间 $k$ 重覆盖（最多 $k$ 个区间重叠，最大化权值和）**：离散化端点 $1..m$，连链边 $i \to i+1$（容量 $k$、费用 $0$）；每个区间 $[l, r]$ 连 $l \to r$（容量 $1$、费用 $-w$），跑 $1 \to m$ 最小费用流取负。
- **餐巾计划（资源消耗与延迟循环复用）**：每天拆旧点 $i$（产废）与新点 $i'$（需新）：$S \to i$ 与 $i' \to T$ 均为 $(r_i, 0)$；买新连 $S \to i'\ (\infty, p)$；洗 $d$ 天连 $i \to (i+d)'\ (\infty, c)$；留到明天连 $i \to i+1\ (\infty, 0)$。
- **修车 / 等待时间（倒数第 $k$ 个完成贡献 $k \cdot t_{i,j}$）**：工人 $j$ 拆成 $(j, k)$，任务 $i$ 连 $(j, k)$ 权 $(1, k \cdot t_{i,j})$，$(j, k) \to T$ 权 $(1, 0)$；规模大时先只建 $k=1$，满流后再动态加入 $k+1$。
- **网格 $K$ 次取数（每格权只拿一次）**：每格拆 $u_{in} \to u_{out}$ 连两条边：$(1, -w)$ 与 $(\infty, 0)$；向右下连 $(\infty, 0)$，限流 $K$ 跑最小费用流。
- **志愿者招募（不等式差分转流守恒）**：第 $i$ 天需求 $\ge a_i$、每类人覆盖 $[l_j, r_j]$ 代价 $c_j$；加松弛变量化等式后做相邻差分，正项连 $S \to i$、负项连 $i \to T$，第 $j$ 类人连 $l_j \to r_j+1\ (\infty, c_j)$，松弛变量连 $i+1 \to i\ (\infty, 0)$。

# 图论 · 上下界网络流（续）

- **适用问题**：无源汇可行流（`BF::feasible`）、有源汇上下界最大流/最小流（`BF::solve(s, t, is_min)`），自包含 Dinic 零宏污染。

[C++ 源码](../templates/07-graphs/bounded-flow.cpp)

# 图论 · Stoer-Wagner 全局最小割

- **用法**：无向非负权矩阵 g[][SW_N] 会被改写，用 `stoer_wagner(n, g)` 求全局最小割，时间 $\mathcal{O}(V^3)$。多次询问指定点对的最小割时，见最小割树。

[C++ 源码](../templates/07-graphs/stoer-wagner.cpp)

# 图论 · 最小割树（Gomory-Hu Tree）

- **适用问题**：仅需 $V-1$ 次最大流建出完整 Gomory-Hu 割树：树上路径最小边权为任意两点最小割，且删去任一树边所得两点集划分即对应原图最小割。

[C++ 源码](../templates/07-graphs/gomory-hu.cpp)

# 图论 · 三元环、四元环计数与最小环

- **适用问题**：无向简单图双向建边，count_cycles(g) 返回三元环数与四元环数（$\mathcal{O}(m\sqrt{m})$）与无向正权图 Floyd 最小环（$\mathcal{O}(V^3)$）。

[C++ 源码](../templates/07-graphs/cycle-counting.cpp)

# 图论 · 弦图判定与最大团

无向简单图双向建边，mcs_chordal(g,peo) 成功时写 peo[1..n]。最大团另用从 0 编号的邻接掩码。

[C++ 源码](../templates/07-graphs/chordal-clique.cpp)

# 图论 · LGV 引理（DAG 不相交路径计数）

- **适用问题**：DAG 上点不交路径族的带符号计数，模素数 p。只有恒等配对可行时才直接得到方案数。
- **注意**：若两个起点都能直达两个终点，路径矩阵全为 1，两种配对一正一负，行列式为 0。
- **复杂度**：lgv_paths(dag,A,B,k,p) 用 Graph，k 次拓扑 DP 加消元，$O(k(n+m)+k^3)$。

[C++ 源码](../templates/07-graphs/lgv-lemma.cpp)
