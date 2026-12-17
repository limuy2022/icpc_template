# AGENTS.md

本仓库为 ICPC 竞赛纸质/电子模板手册与源码库。任何新增、修改模板、测试、文档或构建脚本的 Agent 必须严格遵守以下规范。

---

## 1. 仓库结构与依赖管理

- `chapters/NN-*.md`：按编号顺序组织的章节文档。**每个一级标题 `# ` 严格对应 1 页 A4**，构建时自动生成前置双栏目录、页码与 PDF 书签。
- `templates/NN-*/`：对应章节的 C++ / Python 模板源码。所有 `.cpp` 必须既可独立编译，也可被测试或示例 `#include`。
- `tests/check.py` 与 `tests/check-*.cpp`：全量独立编译、随机/暴力对拍套件及 Python 脚本验证入口。`check.py` 会自动发现所有 `templates/**/*.cpp` 与 `tests/check-*.cpp`。
- `build.py`：本地 PDF 生成器，输出 `output/pdf/ICPC-Template.pdf`（已在 `.gitignore` 中忽略）。
- `pyproject.toml` / `uv.lock`：Python 依赖统一使用 **`uv`** 管理，禁止重新引入 `requirements.txt`。

---

## 2. C++ 模板详细编码规范（ICPC“短平快”风格）

### 队伍赛场约定

按本队评测环境约定，无需考虑栈溢出，保留自然递归写法。默认容量由选手按题调整。保留 PDF 隐藏命名空间的规则和现有三种预设。无需补充普通线段树、倍增 LCA 或 __int128 读写。
修复算法错误时保留最小回归反例。返回值应能区分无解与合法答案。标明关键数值边界和复杂度成立条件，派生常量尽量从基础容量计算。调整预设或依赖后运行 `uv run build.py --check`，同步核对题意索引。

### 2.1 风格基准与反工程化（核心原则）

- 统一使用 **GNU C++17**，所有模板必须在 `g++ -std=gnu++17 -O2 -fno-exceptions` 下零错误编译。
- 全库以 `templates/07-graphs/dinic.cpp` 为风格基准：**平铺全局数组 + 裸函数 + 简短竞赛命名**。
- **存储优先级**：图优先复用链式前向星，工作数组和稠密矩阵优先用全局静态数组，按实际规模清空。确实需要动态长度时再用 `vector`。
- **尊重队伍手写基准**：`templates/07-graphs/dinic.cpp` 为队伍手写模板，无明确 Bug 时严禁改写其风格。
- 仅在“天然需要多个实例的数据对象”（如 `Point`、`Rat`、`Circle`、`XorBasis`、`DoubleHash`）上使用轻量 `struct`；**算法主体一律优先平铺全局数组 + 裸函数**，不要封装成 `struct Dinic`、`struct MCMF`、`struct DSU`、`struct SuffixAutomaton`。

**正反示例对照**：

```cpp
// ❌ 错误（工程化过度）：冗长返回结构体、optional、OOP 包装、长标识符
struct ModSystem {
    bool consistent;
    int rank;
    vector<ll> solution;
    vector<vector<ll>> nullspace;
};
optional<pair<ll, ll>> crt_merge(ll remainder, ll modulus, ll a, ll m);

// ✅ 正确（ICPC 短平快）：原地修改 + bool / 哨兵值，简短直观
bool crt_merge(ll& r, ll& M, ll a, ll m);              // 无解返回 false
pair<ll, ll> linear_congruence(ll a, ll b, ll m);      // 无解返回 {-1, -1}
int mod_gauss(ll a[][MOD_GN + 1], int m, int n, ll p, ll ans[]); // 无解返回 -1，否则返回秩
```

- **明确禁止的冗余写法**：
  - 禁止 `(void)x;` 之类的警告静音语句。
  - 禁止在 `using namespace std;` 后还混写 `std::vector`、`std::min`、`std::pair`（手写基准 `dinic.cpp` 除外）。
  - 禁止在 `#include <bits/stdc++.h>` 后重复 `#include <functional>` / `<utility>` 等标准库头文件（`<ext/pb_ds/...>` 扩展头除外）。
  - 禁止在循环变量中无意义地使用 `size_t`（统一用 `int`，必要时做 `(int)v.size()` 转换）。
  - 禁止为了复用一行 `using ld = long double;` 而跨章 `#include` 无关模板。

### 2.2 手抄短名与命名空间

1. **模板内部禁止重复添加模块前缀**。数组、计数器、辅助函数和入口函数直接用短名。SCC 写 `dfn`、`low`、`cnt`、`dfs`、`init`，不要写 `scc_dfn`、`scc_low`、`scc_count`、`scc_dfs`、`scc_init`，也不要在模块内部反复写 `SCC::`。保留能说明操作含义的名称（如 `max_xor`）及 §2.3 的容量常量。
2. **禁止遮蔽 `std::` 常用标识符**：在 `using namespace std;` 下，严禁将变量/数组命名为 `next`、`prev`、`reverse`、`left`、`right`、`rank`、`count`、`hash`、`min`、`max`、`y0`、`y1`（数学库 `<cmath>` 历史符号）。
3. **统一短竞赛变量名**：
   - 点数/边数/长度：`n, m, k, q, len`
   - 树/图常用：`u, v, w, p, fa, dep, dfn, low, sz, son, top, head, cnt, cur, dis, pre, vis`
   - 指针/区间：`l, r, mid, ql, qr, lo, hi, piv`

多个模板会被同一个测试文件同时 `#include`。容易重名的模块用短命名空间隔开，内部仍用平铺数组和裸函数。`#include` 和独立编译用的 `main` 放在命名空间外。示例节选自并查集：

```cpp
namespace DSU {
constexpr int DSU_N = 200005;
int fa[DSU_N], sz[DSU_N];
void init(int n) {
    iota(fa + 1, fa + n + 1, 1);
    fill_n(sz + 1, n, 1);
}
int find(int x) {
    return fa[x] == x ? x : fa[x] = find(fa[x]);
}
} // namespace DSU
```

- **外部调用**：测试、示例和章节用法写 `DSU::init(n)`、`DSU::find(x)`。一个模块调用另一个模块时也写清归属，例如线段树分治中调用 `RDSU::init(N)`。改名时同步更新所有调用处。
- **PDF 手抄版**：外层的 `namespace DSU {` 和 `} // namespace DSU` 必须分别顶格独占一行，名称一致。`build.py` 自动隐藏这两行，并在章节用法和无模块外壳的示例中省去已识别的模块限定。模块内部对其他模块的限定会保留，以免同名调用误递归。

### 2.3 类型、常量与下标约定

- **下标约定**：
  - **1-based**：图论顶点、并查集、树状数组、ST 表、主席树、李超树、线段树合并/分裂、FHQ Treap 位置、KM 矩阵、莫队数组。
  - **0-based**：字符串下标、KMP、Z 函数、Manacher、后缀数组、双模哈希、多项式 FFT/NTT/FWT/MTT、高斯消元列号。
- **整数别名**：通用别名 `ll = long long`、`i128 = __int128_t`、`u64 = unsigned long long`、`u128 = __uint128_t` 定义在 `templates/05-number-theory/modular-arithmetic.cpp`，后续模板直接复用；**严禁在新模板中使用 `#define int long long`** 污染全局宏。
- **数组容量常量**：使用 `constexpr int XXX_N = ...;`（或 `XXX_CAP`）统一放在模板顶部，方便赛场按题一键修改；严禁把像 `210`、`10010` 这样的魔数写死在多处逻辑里。

### 2.4 多测安全与初始化红线

- 每个使用全局状态的模板**必须**提供 `init(...)`（如 `init(n)`），或在入口函数开头完成状态重置，确保同一进程连续跑多组测试时**零脏数据残留**。
- **按实际规模 `n` 清空**：多测重置必须使用 `fill_n(arr + 1, n, 0)` 或只清空已用下标，**严禁**在多测函数内对 $2\times 10^5$ 级静态数组做整块 `memset(arr, 0, sizeof(arr))`（会被 $\sum n \le 2\cdot 10^5$ 的多测卡成 TLE）。
- **静态数组禁止未初始化即读**：如矩阵类静态数组（如 KM 模块的 `w`）必须提供 `init(n, m, def)` 显式赋值；树上离线/拓扑序循环上界必须使用实际访问数 `used` 而非 `n`，防止非连通图读到上一组数据的残留 `order[]`。
- **避免启动期大规模构造开销**：自动机/字典树节点数组（如 SAM/PAM/Trie）采用 **1-based（或 `0` 表示空边）+ 零初始化**，禁止写带 `fill_n(go, 26, -1)` 的默认构造函数导致程序启动就写爆几百万字节。

### 2.5 性能常数、防 Hack 与精度红线

1. **防 Hack（必做）**：
   - 使用 `__gnu_pbds::gp_hash_table` 或 `unordered_map` 存整数键时，**必须**配带运行期随机种子（默认 `random_device{}()`，沙箱兜底可选 `chrono::steady_clock`）的 `SplitMix64` 自定义哈希；`unordered_map` 须提前 `reserve`。
   - 字符串哈希**必须**使用运行期随机底数 + 双大质数模（如 `1000000007` 与 `1000000009`）。
2. **杜绝热循环慢操作**：
   - $O(n^3)$（高斯消元、矩阵树）与 $O(n \log n)$ / $O(n^{3/4})$ 内层循环中，禁止出现两次 `__int128` 软除法（`__modti3`/`__divti3`），优先合并为单次取模或提示 $p < 2^{31}$ 时使用 64 位乘法；矩阵消元内层必加 `if (!a[i][col]) continue;` 跳过零元。
   - 后缀数组必须为 $O(n \log n)$ 基数排序倍增，禁止使用 $O(n \log^2 n)$ 的 `std::sort`。
   - 数论块状筛（Lucy / Min_25）内层查状态必须用双数组 `id1[v]` / `id2[n / v]` 实现 $O(1)$ 索引，禁止内层查 `unordered_map` / `map`。
   - FFT 必须使用自定义 `struct C { double x, y; }` 并在每层预计算/直接算单位根，禁止使用带 NaN/Inf 分支的 `std::complex<long double>` 与循环内 `w *= root` 累乘。
   - 费用流使用 Primal-Dual 势能 Dijkstra（有负权边时仅首轮 SPFA 初始化势能），禁止仅提供易被卡的裸 SPFA。
   - 递归分治（如最近点对、Burnside 分拆）中禁止在每层递归内部临时堆分配 `vector`，须提到递归外部复用 `clear()`。
3. **计算几何与浮点精度**：
   - 所有浮点判零、判等、符号判定**必须**使用 `sgn(x)`，严禁对计算结果写 `x == 0`、`a.x == b.x` 或 `den == 0`。
   - `std::sort` 比较器**必须**满足严格弱序（如精确 `a.x < b.x` 或 `a.ang < b.ang`），严禁在比较器里用 `sgn(a - b) < 0` 破坏传递性。
   - `sqrtl(max(0.0L, ...))`、`acosl(clamp(..., -1.0L, 1.0L))` 防止浮点微负越界产生 `NaN`。
4. **随机数种子**：模板中的 `mt19937` / `mt19937_64` 与防 Hack 哈希统一用 `random_device{}()` 一次性播种（简短、现代 Linux 评测机真随机）；严禁在循环内反复调用 `random_device`；测试文件 `tests/check-*.cpp` 必须使用固定种子保证对拍可复现。其他随机数用法（`chrono::steady_clock` 兜底、`xorshift64`、`uniform_*_distribution`）见第 18 章。

### 2.6 格式与注释规范

- 严格遵守根目录 `.clang-format`（LLVM、4 空格缩进、**88 列宽上限**、`SortIncludes: Never`）。
- **源码必须解释算法原理和关键实现细节**。新增或修改 C++、Python 模板时，在关键步骤前或行尾用简短中文说明为什么这样写。即使章节已有原理介绍，单独看源码也应能理解关键操作。
- 优先解释状态含义、维护的不变量、转移或剪枝成立的条件、操作顺序及边界陷阱。修改实现时同步核对注释，避免逐行复述代码。例：可撤销并查集在入栈处写 `// 非根的大小不再更新，按后进先出撤销时只需记住子根。`
- 注释支持中英文混排（`build.py` 按 ASCII 等宽字体与中文字体分段渲染），但注意中文字符在 PDF 中约占 1.67 个 ASCII 字符宽度，**带中文注释的代码行总长度建议控制在 70 字符以内**，避免触发 `build.py` 的超宽行报错。

---

## 3. 模板文件与 `build.py` 特殊标记协议

### 3.1 纯算法模板骨架

每个纯算法 `.cpp` 必须遵循以下固定结构：

```cpp
#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../05-number-theory/modular-arithmetic.cpp" // 仅填写必需依赖
#endif // PDF: endhide
// 模板正文（构建 PDF 时自动省略前两行与 hide 块）
...
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
```

### 3.2 可执行示例骨架（`PDF: body`）

用于展示用法的示例文件（如 `01-pbds-stl/stl-*.cpp`）：

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "ordered-tree.cpp" // 可选：入口前只允许 #include 和空行

int main() { // PDF: body
    // 正文统一缩进 4 空格，构建 PDF 时仅展开此处并还原缩进
    // 注意：GCC 16 下 <bits/stdc++.h> 不传递包含 <cassert>，
    // 示例校验请写 if (...) return 1; 而不要直接写 assert(...)
}
```

### 3.3 `build.py` 排版与公式约束

- 单页高度自动在缩放档位 `(1, 0.97, 0.94, 0.91, 0.88)` 中选择；**单页代码建议不超过 65 行**，否则需精简或拆分 `# ` 标题页。
- 行内公式由 `matplotlib.mathtext` 离线转 SVG（`build.py` 已自动兼容 `\le`/`\ge`/`\ne`、`\pmod`、`\bmod`、`\text{...}`、`\sqrt x`），但仍应避免使用复杂宏（如 `\begin{cases}`、`\binom` 嵌套过深、`\mathbb` 以外的生僻字体），每次改文档后必须实跑 `uv run build.py` 确认零解析错误。

---

## 4. 章节 Markdown 规范（`chapters/NN-*.md`）

1. **一页一专题**：每个 `# 标题` 独占 1 页 A4；`## 小节` 用于同页内分块。
2. **同类模板集中放置**。新增前先搜索 `templates/` 和 `chapters/` 中已有的同类算法、别名与变种。
   - 同一算法的基础版、进阶版和不同实现放在同一专题目录，手册优先同页，放不下就连续排页。原理与对应源码也应同页或紧邻。禁止为了填补空白把变种放到无关专题。
   - 例如普通、带权、可撤销、可持久化并查集在数据结构章连续排列，两种可撤销写法同页。线段树分治等应用页只需注明依赖及专题名称。
   - 移动文件或调整标题时，同步更新源码和测试的 `#include`、章节链接、跨章引用及 `profiles/*.json` 中的筛选项。
3. **严禁硬编码页码**：禁止在正文出现“见第 XX 页”。前置双栏目录与全书页码由 `build.py` 自动生成并对齐，跨章引用一律写章节名或函数名。
4. **赛场速查三要素**：只要单页空间允许，必须在模板源码前写清三行速查：
   ```markdown
   - **适用问题**：能解决哪类竞赛题、典型模型。
   - **复杂度**：时间/空间复杂度及大致可过的数据范围（如 $n \le 2\cdot 10^5$）。
   - **用法**：初始化 → 建图/传参 → 读结果（含下标与多测要点）。
   ```
   避免大段教材式原理推导。
5. **源码引入语法**：单独一行 `[C++ 源码](../templates/...)` 或 `[Python 源码](../templates/...)`，路径相对于当前 `chapters/*.md`。

---

## 5. 对拍与测试规范（`tests/`）

1. **任何新增或改动逻辑的算法必须有暴力对拍**：
   - 在对应的 `tests/check-*.cpp`（或新建 `tests/check-<topic>.cpp`，`check.py` 会自动执行）中编写测试。
   - 测试文件开头显式 `#include <cassert>`，使用**固定随机种子**（保证可复现），并包含：
     - **随机小数据与暴力/STL 参照实现逐项对拍**（如树状数组/主席树/线段树分裂合并 vs `multiset`/排序、带花树 vs 状压 DP、朱刘算法 vs 枚举有向生成树、半平面交 vs 逐条裁剪、多项式/FWT/MTT vs $O(n^2)$ 暴力）。
     - **边界与极端用例**（空输入、$n=1$、重复元素、负权/负数、无解/无界、多测连续调用不串数据）。
2. **禁止破坏独立编译**：修改某模板依赖或签名后，必须确保 `templates/` 下所有 `.cpp` 仍能单独编译通过且返回码为 0。

---

## 6. 提交前强制核对清单（Pre-Commit Checklist）

涉及模板或章节时，提交前先核对以下两项：

- [ ] 同类实现和讲解已集中排列，受影响的手册配置能选中预期专题，目录与源码引用正确。
- [ ] 源码中的关键原理和实现细节已有准确、简短的注释，并在 PDF 对应代码处正常显示。

每次完成代码或文档改动后，提交前必须依次执行并全部通过：

```sh
# 1. 格式化并校验 88 列宽
find templates -name '*.cpp' -exec clang-format -i {} +
find templates -name '*.cpp' -exec clang-format --dry-run --Werror {} +

# 2. 全量独立编译 + 全部暴力对拍套件 + Python 脚本验证
python3 tests/check.py

# 3. 使用 uv 构建 PDF，校验公式解析、单页不溢出、代码不超宽、目录对齐
uv run build.py
```

全部 `PASS` 且成功输出 `output/pdf/ICPC-Template.pdf` 后，方可提交。
