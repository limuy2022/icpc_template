# 字符串算法 · KMP、Z 函数、Manacher

示例使用 GNU C++17，数组下标和匹配位置均从 0 开始。KMP 的模式串上限为 KMP_CAP，Z 和 Manacher 的串长上限分别为 Z_CAP、MAN_CAP。

## 01 · KMP，找模式串的所有出现位置

[C++ 源码](../templates/03-strings/kmp.cpp)

- prefix_function(s) 把结果写入 pi。 `pi[i]` 是前缀 `s[0..i]` 的最长相等真前后缀长度。KMP 时间$\mathcal{O}(n + m)$，匹配后回退以保留重叠结果。

## 02 · Z 函数，求每个后缀与整串的最长公共前缀

[C++ 源码](../templates/03-strings/z-function.cpp)

- z_function(s) 把结果写入 z，约定 z[0] 为串长。维护闭区间 `[l, r]`，时间$\mathcal{O}(n)$。若用 `pat + sep + text` 匹配，分隔符必须在两串中都未出现。

## 03 · Manacher，奇偶回文半径

[C++ 源码](../templates/03-strings/manacher.cpp)

- palindrome_radius(s,odd) 把半径写入 rad[odd]。奇回文以 i 为中心，长度为 `2*rad[1][i]-1`。偶回文中心在 i-1 与 i 之间，长度为 `2*rad[0][i]`。
- 两种各跑一次，时间$\mathcal{O}(n)$。两组半径之和就是回文子串出现总数，累加用 long long。

# 字符串算法 · 回文自动机 PAM

- **适用问题**：统计本质不同回文子串数、每个回文子串出现次数、以每个位置结尾的最长回文长度、最小回文划分。
- **复杂度**：时间 $\mathcal{O}(n)$，空间 $\mathcal{O}(26n)$，$n \le 2\cdot 10^5$ 稳过。
- **用法**：仅限小写字母；`PAM::init()` → 逐字符 `PAM::extend(ch)` → 结束后调一次 `PAM::propagate()`；本质不同回文数为 `PAM::sz - 2`，节点 `u >= 2` 的长度与出现次数为 `PAM::len[u]`、`PAM::cnt[u]`。

[C++ 源码](../templates/03-strings/pam.cpp)

## 高频应用与转化

- **双回文拼串（最长两段回文之和）**：正反各跑一次 PAM，记下以每个位置结尾的最长回文 `PAM::len[PAM::last]`，枚举断点合并。
- **两串公共回文子串对数**：对两串分别建 PAM，从各自偶根 `0` 和奇根 `1` 同步 DFS 相同字符转移边，累加 `cnt1[u] * cnt2[v]`。
- **$\mathcal{O}(n \log n)$ 最小回文划分 DP**：同一条 fail 链按公差 `diff[u] = len[u] - len[fail[u]]` 最多分 $\mathcal{O}(\log n)$ 组等差数列，维护 `slink[u]` 跳链头批量转移。

# 字符串算法 · AC 自动机

小写英文字母，调用 AC::init() 后插入全部非空模式串，再调用 AC::build()。调用 AC::calc(text) 后在 AC::occ 中读各节点的出现次数。

## 01 · Trie、失败指针、补全转移

[C++ 源码](../templates/03-strings/aho-corasick.cpp)

## 02 · 查询与易错点

[C++ 源码](../templates/03-strings/aho-corasick-example.cpp)

- 保存每个模式的终点编号，查询后用 `AC::occ[endpoint]` 读答案。逆 BFS 序沿 fail 累加，包含重叠出现。
- 节点数不得超过 AC_CAP，含根。AC::build 会补全转移。再次建树前先 AC::init()，重复查询直接调用 AC::calc。
- 设模式总长度为 L、节点数为 S、文本长度为 N。插入$\mathcal{O}(L)$，建图$\mathcal{O}(26S)$，单次计数$\mathcal{O}(N + S)$。
- 适合统计所有模式各自的出现次数。枚举每个匹配的具体位置还需要维护输出链或模式终点信息。

# 字符串算法 · 后缀自动机 SAM

小写英文字母，1-based 状态编号（根为 1，`SAM::fa[1] = 0`，`SAM::ch[u][c] == 0` 表示无转移），零初始化零开销。

## 01 · 构造、克隆与桶排汇总

[C++ 源码](../templates/03-strings/suffix-automaton.cpp)

## 02 · 不同子串数与模式出现次数

[C++ 源码](../templates/03-strings/suffix-automaton-example.cpp)

- 查询模式非空。走不到转移（`v == 0`）即不存在，走完后 `SAM::occ[v]` 是出现次数，包含重叠。
- 新状态 `SAM::occ = 1`，克隆为 `0`；`SAM::propagate()` 用桶排 $\mathcal{O}(S)$ 按 `SAM::len` 降序汇总，构造完后只调用一次。
- 构造与汇总均为 $\mathcal{O}(n)$，空间 $\mathcal{O}(26S)$。预留 `SAM_CAP` 至少为 `2n + 5`。

# 字符串算法 · 广义后缀自动机（GSAM）

- **适用问题**：多模式串集合的公共子串、本质不同子串总数、多串子串出现次数统计。
- **复杂度**：时间与空间均 $\mathcal{O}(\sum |S|)$；仅限小写字母，多测先 `GSAM::init()`，再逐串 `GSAM::insert_trie` 后调 `GSAM::build()` 一次 BFS 建出，避免在线重置 `last` 的坑。

[C++ 源码](../templates/03-strings/general-sam.cpp)

# 字符串算法 · 后缀数组 SA、LCP

- **适用问题**：后缀排序、任意两后缀 LCP、本质不同子串计数、最长重复子串、多串最长公共子串。
- **复杂度**：基数排序倍增 + Kasai 均为 $\mathcal{O}(n \log n)$ / $\mathcal{O}(n)$，空间 $\mathcal{O}(n)$，$n \le 2\cdot 10^5$ 稳过。
- **用法**：0-based，调 `build_sa(s)` 后直接读 `sa[0..n-1]`、`rk[0..n-1]`、`height[0..n-1]`（多测直接重调即可）。

## 01 · 倍增排序 + Kasai 求相邻后缀 LCP

[C++ 源码](../templates/03-strings/suffix-array.cpp)

## 02 · 常用结论与下标

[C++ 源码](../templates/03-strings/suffix-array-example.cpp)

- 串长不超过 SA_CAP，调用 build_sa(s) 后使用数组前 n 项。
- `height[i] = LCP(sa[i-1], sa[i])`，且 height[0] = 0。Kasai 为$\mathcal{O}(n)$，额外空间$\mathcal{O}(n)$。
- 任意两后缀 x、y，若 rk[x] < rk[y]，LCP 为 height[rk[x]+1 .. rk[y]] 的最小值，可配 RMQ。
- x == y 时 LCP = n-x。不同子串总数 = n(n+1)/2 - sum(height)，使用 64 位整数。
- 最长重复子串允许重叠，长度是 max(height)。本模板未追加哨兵字符，空串没有有效数组项。

# 字符串算法 · 后缀树（Ukkonen）

- **适用问题**：在线 $\mathcal{O}(n)$ 构建压缩后缀 Trie，支持本质不同子串计数、字典序第 $k$ 小子串、最长重复子串等。
- **复杂度**：时间 $\mathcal{O}(n \log |\Sigma|)$，空间 $\mathcal{O}(n)$。
- **用法**：1-based（`s[1..n]`、`l[u]` 均为 1-based）；多测先 `STree::init()`，逐字符 `STree::extend(c)`，求不同子串数调 `STree::distinct_substrings()`。

[C++ 源码](../templates/03-strings/suffix-tree.cpp)

# 字符串算法 · 双模防 Hack 字符串哈希

- **适用问题**：$\mathcal{O}(1)$ 判断任意两子串相等、配合二分求 LCP / 回文判定 / 循环节判断。
- **复杂度**：预处理 $\mathcal{O}(n)$，单次查询 $\mathcal{O}(1)$；运行时随机底数 + 双大质数模，免疫常规 Hack。
- **用法**：`DoubleHash H(s);` 后调用 `H.get(l, r)` 取 0-based 半开区间 `[l, r)` 的双哈希 `pair`。

[C++ 源码](../templates/03-strings/string-hash.cpp)

## 高频应用与转化

- **$\mathcal{O}(\log n)$ 求任意两子串 LCP 与比较字典序**：二分公共长度 `mid`，判 `H.get(l1, l1+mid) == H.get(l2, l2+mid)`；找到 LCP 后直接比较下一字符即可比大小。
- **$\mathcal{O}(\log n)$ 求区间最小循环节**：半开子串 $s[l, r)$（长 $L = r - l$）以 $d \mid L$ 为周期 $\iff$ `H.get(l, r - d) == H.get(l + d, r)`；先线性筛出最小质因子，对 $L$ 逐个试除质因子缩周期即可。
- **$\mathcal{O}(1)$ 判两区间是否互为重排（集合/多重集哈希）**：给每个值 $x$ 赋随机 64 位权 `splitmix64(x ^ seed)`，区间和（或异或和）相等即大概率为同一多重集，无需排序。

# 字符串算法 · 序列自动机、Lyndon 分解与最小表示法

## 01 · 序列自动机（子序列匹配与计数，小写字母）

[C++ 源码](../templates/03-strings/seq-automaton.cpp)

## 02 · Lyndon 分解（Duval 算法，$\mathcal{O}(n)$）

[C++ 源码](../templates/03-strings/lyndon-duval.cpp)

## 03 · 最小表示法

`min_representation(s)` 在 $\mathcal{O}(n)$ 时间内返回字典序最小循环移位的起点（0-based）。

[C++ 源码](../templates/03-strings/min-representation.cpp)

# 字符串算法 · Main-Lorentz 平方串查找

- **适用问题**：$\mathcal{O}(n \log n)$ 找出字符串中所有形如 $WW$ 的平方串（tandem repeats）。
- **用法**：`main_lorentz(s)` 返回互不重叠的起点区间 `{l_min, l_max, len}`（0-based），每个 $p\in[l_{\min}, l_{\max}]$ 对应一个合法平方串 $s[p..p+2\text{len}-1]$。

[C++ 源码](../templates/03-strings/main-lorentz.cpp)
