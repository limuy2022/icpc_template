# 计算几何 · 二维基础与精度

按 OI Wiki 计算几何目录的 13 个专题编排，覆盖二维与三维基础、距离、Pick、三角剖分、凸包、扫描线、卡壳、半平面交、最近点对、最小圆覆盖、反演与有理数。

## 点、向量与共用函数

[C++ 源码](../templates/06-geometry/point.cpp)

- cross(B-A,C-A)>0 表示 C 在 A→B 左侧，正向多边形为逆时针。dot 为 0 表示垂直，cross 为 0 表示平行。
- 整数坐标优先用整数叉积。先提升再相减，如 (i128(b.x)-a.x)*(i128(c.y)-a.y)，否则减法可能先溢出。
- EPS 必须结合坐标尺度与误差要求选择。叉积有长度平方量纲，点积与长度的阈值不能盲目混用。
- sort 的比较器必须严格弱序，不能用“差小于 EPS 则相等”的规则排序。排序用精确字典序，几何判定另用 EPS。
- 求角度优先 atan2(cross,dot)。acos 的参数先 clamp 到 [-1,1]。零向量没有方向或夹角。

## 三角形与极角序

- $S=\frac{1}{2}|\operatorname{cross}(B-A,C-A)|$，正弦定理 $\frac{a}{\sin A}=2R$，余弦定理 $\cos A=\frac{b^2+c^2-a^2}{2bc}$。
- 三边 a,b,c，半周长 s，面积 $\sqrt{s(s-a)(s-b)(s-c)}$。内切半径 r=面积/s，外接半径 $R=\frac{abc}{4S}$。
- 极角排序先分上半平面（y>0 或 y=0 且 $x\geq0$），再按叉积正负比较，同向按长度破平局。零向量单独放置。
- 角度跨越$-\pi $与$\pi $的断点，直接比较 atan2 前先确定使用的区间。浮点精度允许时 atan2 排序较易核对。

来源范围按 OI Wiki Team 计算几何目录核对，2026-11-05。以下几何代码共享 Point 与基础函数，使用前按数据范围设置精度。

# 计算几何 · 精度陷阱、NaN 与防炸指南

## 01 · 炸出 `NaN` / `Inf` 的常见源头与防线

- **`sqrt` 微负炸 `NaN`**：圆线/圆圆求交的 $r^2 - d^2$、海伦公式 $s(s-a)(s-b)(s-c)$、$1-\cos^2\theta$ 在相切或共线时常因舍入得 `-1e-17`；必须写 `sqrtl(max(0.0L, x))`，明显小于 `-EPS` 时先判无交。
- **`acos` / `asin` 越界炸 `NaN`**：$\frac{a\cdot b}{|a||b|}$ 或余弦定理 $\frac{d^2+r_1^2-r_2^2}{2dr_1}$ 常算出 `1 + 1e-16` 或 `-1 - 1e-16`；必须写 `acosl(clamp(v, -1.0L, 1.0L))`。求向量夹角优先 `atan2l(cross, dot)`，无越界且小角不丢精度。
- **零向量与退化除零（`0/0 = NaN`、`x/0 = Inf`）**：重合两点（`a == b`）求投影/垂距/单位方向、同心圆求交（`d == 0`）、共线三点求外接圆/平面法向、反演点落于反演中心（`p == o`）、三维旋转零轴、球面三角形顶点重合或对跖（`a × b = 0`），除法前必先判零。
- **两圆相切切点重合**：外切/内切时公切线返回的两切点满足 `pa == pb`，不可直接用 `pb - pa` 作切线方向（应取圆心连线的垂向量 `perp(b.o - a.o)`）。
- **二次求根公式退化**：$Ax^2+Bx+C=0$ 中 $A=0$ 会除零，且 $B^2 \gg 4AC$ 时 $-B \pm \sqrt{\Delta}$ 存在严重有效位抵消；直线与圆求交优先用“垂足 + 弦半长”替代裸求根公式。
- **`NaN` 污染排序与极值**：只要出现一个 `NaN`，`a < b` 恒假，直接破坏 `std::sort` / `std::set` 严格弱序引发越界 RE；`min(ans, NaN)` 也可能吞掉或传染错误。

## 02 · `EPS` 量纲错配与有效位丢失

- **严禁将高次量直接与固定 `EPS`（如 `1e-12`）比较**：
  - 长度/垂距为一次 $O(L)$；叉积/点积/$|v|^2$/$d^2-r^2$ 为**二次** $O(L^2)$；三维混合积为**三次** $O(L^3)$；`incircle` 与二次判别式 $\Delta$ 为**四次** $O(L^4)$。
  - 典型踩坑：`sgn(norm2(v)) == 0` 会把长度 $\le 10^{-6}$ 的线段全当成点；`sgn(d2 - r2)` 在大半径 $r=10^3$ 误差 $10^{-14}$ 时漏切点；`incircle` 在 $R=100$ 共圆点上把 `1e-19` 误差放大 $10^8$ 倍致 Delaunay 崩坏。
  - **对策**：点线距用 `cross / len`，圆相切用线性 `d - r`，平行/夹角用 `|cross| <= EPS * |u| * |v|`；Delaunay 与三维凸包先**平移缩放到 `[-1, 1]`** 再算高次谓词。
- **大数吃小数（灾难性抵消）**：`double` 仅 15～17 位、`long double`（x86-64 80-bit）约 19 位有效数字。坐标在 $10^9$ 时直接算 `cross(p[i], p[i+1])` 单项达 $10^{18}$，面积/重心/三维体积的低位会被吃光；先整体减去 `p[0]` 再累加。
- **能用整数绝不碰浮点**：整点凸包、线段判交、Pick 定理、动态凸包优先用 `ll` + `i128`（**先升 `i128` 再相减**防 `LLONG_MAX` 溢出）；精确交点可用 `Rat`。
- **常量与函数后缀**：`long double` 常量务必加 `L`（`0.1L`、`1e-12L`），函数统一用 `fabsl / sqrtl / acosl / atan2l`，切忌误写 `abs`（整除截断）或 `fabs`（降回 `double`）。

## 03 · 谓词一致性、排序、扰动与输出雷区

- **排序比较器禁用 `EPS` 判等**：`a - b < -EPS` 违背传递性，在 `introsort` 中可触发越界崩溃；排序一律用精确比较，相邻去重/合并再另用 `EPS`。
- **同一拓扑判定内不可混用精确与 `EPS`**：点在多边形内若纵坐标用精确 `a.y <= q.y < b.y` 而左右用 `sgn(cross)`，近水平边会被吞掉导致外点误判为内点；旋转卡壳推进指针若用 `sgn(cross) > 0`，短边或 $n=10^5$ 凸包会提前卡死。
- **叉积判共线须结合 `dot` 符号**：`cross ≈ 0` 同时对应 $0^\circ$ 同向与 $180^\circ$ 反向；凸包弹共线点与 Minkowski 和合并平行边时必须加 `dot > 0`，防止误删 $180^\circ$ 尖点或把反向边相加抵消。
- **随机扰动与 `EPS` 不可叠加**：三维凸包对归一化点集加相对扰动后，应直接用无 `EPS` 的 `vol6 > 0`；若再套固定绝对 `EPS`，共面扰动会被吞成 0 造成可见区破洞。
- **扫描线近竖直与极角断点**：扫描线 `eval_y` 须与事件精确 `x` 序一致（仅 `a.x == b.x` 特判竖直）；`atan2l(±0.0L, -1.0L)` 会拆成 $+\pi$ 与 $-\pi$，半平面交与圆并须做首尾拼接。
- **负零输出与边界误差**：打印答案前写 `if (fabsl(ans) < 1e-11L) ans = 0;` 防输出 `-0.000000`；多测连续调用前确认是否改动了全局 `EPS`。

# 计算几何 · 线段、直线与多边形

## 相交、投影与距离

[C++ 源码](../templates/06-geometry/segment.cpp)

- `line_intersection` 的参数是“点+方向”。平行与重合都返回空，需要时另判 cross(b-a,v)=0。
- 线段距离相交为 0，否则取四个端点到另一线段的最小距离。射线投影要求参数$t\geq 0$。

## 多边形面积、重心、点包含

- 有向双倍面积 $A_2=\sum_i\operatorname{cross}(p_i,p_{i+1})$，面积为 $\frac{|A_2|}{2}$，周长为 $\sum_i|p_{i+1}-p_i|$。
- 非零面积简单多边形的重心 $C=\frac{\sum_i(p_i+p_{i+1})\operatorname{cross}(p_i,p_{i+1})}{3A_2}$。
- 点包含先判边界，再按射线奇偶或回转数判内部。上、下端点采用半开高度区间，避免顶点算两次。

[C++ 源码](../templates/06-geometry/polygon.cpp)

- 凸多边形可用固定顶点扇形二分，将单点判定降为$\mathcal{O}(\log  n)$，须先处理扇形两边界和退化凸包。

# 计算几何 · 距离与 Pick 定理

## 距离变换

- 欧氏距离 $L_2(P,Q)=\sqrt{\sum_i(p_i-q_i)^2}$。比较远近优先比较平方，避免不必要的开方。
- 曼哈顿 $L_1(P,Q)=\sum_i|p_i-q_i|$，切比雪夫 $L_\infty=\max_i|p_i-q_i|$。一般 Minkowski $L_p(P,Q)=\left(\sum_i|p_i-q_i|^p\right)^{1/p}$，$p\geq 1$。
- 二维令 u=x+y、v=x-y，有$L_{1}(P,Q)=\max (|\Delta u|,|\Delta v|)$。$L_\infty(P,Q)=\frac{|\Delta u|+|\Delta v|}{2}$。
- 逆变换 $x=\frac{u+v}{2}$、$y=\frac{u-v}{2}$，整数格点要求 u、v 同奇偶。数点时不能忽略此限制。
- 二维曼哈顿最远点对距离为 max(max(x+y)-min(x+y),max(x-y)-min(x-y))。
- d 维$L_{1}$最远距离为 $\max_{s\in\{-1,1\}^{d}}\left(\max_x\sum_i s_ix_i-\min_x\sum_i s_ix_i\right)$，可固定一个符号减半枚举。

## Pick 定理与边界格点

- 顶点均为整数的简单无洞多边形，面积 $S=I+\frac{B}{2}-1$。I 为严格内部格点数，B 为边界格点数。
- 边从$(x_{1},y_{1})$到$(x_{2},y_{2})$，两端均计时有$\gcd (|\Delta x|,|\Delta y|)+1$个格点。多边形环边求和时每条只计一个端点，$B=\sum_{\mathrm{edges}}\gcd(|\Delta x|,|\Delta y|)$。
- 用有向双倍面积$A_{2}$，$I=\frac{|A_2|-B+2}{2}$。整数算到底，不需要浮点面积。
- 有 h 个洞，推广为 $S=I+\frac{B}{2}-1+h$，$I=\frac{2S-B+2-2h}{2}$。B 要计所有边界环。

[C++ 源码](../templates/06-geometry/pick.cpp)

- 仅用于非退化、简单、无洞格点多边形。自交多边形的代数面积不能直接代入 Pick。
- 坐标差若可能达到 `LLONG_MIN`，llabs 不可表示，先用 i128 算差并取绝对值，再用 std::__gcd。
- 坐标很大时，双倍面积累加也可能超过 i128，按 n 与坐标界估算。

# 计算几何 · 二维凸包与 Minkowski 和

- **适用问题**：点集最小周长/面积包围盒、凸包直径与宽度前置、凸包上二分/切线查询、两凸包 Minkowski 和。
- **复杂度**：Andrew 单调链 $\mathcal{O}(n \log n)$，空间 $\mathcal{O}(n)$，$n \le 2\cdot 10^5$ 稳过。
- **用法**：乱序点集调 `convex_hull(pts)`；题目已按顺/逆时针给出的非严格凸包，常规规模直接过 `convex_hull(pts)` 最省心，卡 $\mathcal{O}(n)$ 时调 `clean_convex(pts)`。

## Andrew 单调链（只留极点，逆时针）

[C++ 源码](../templates/06-geometry/convex-hull.cpp)

- 时间$\mathcal{O}(n \log  n)$。全共线返回两端点；重复单点返回一个点；空输入返回空。
- 要保留边上的共线点，将$\leq 0$改成 <0，同时单独处理全共线，避免上下链重复输出。
- Graham 先选最低点再极角排序后栈扫描，同样$\mathcal{O}(n \log  n)$，共线排序和尾段顺序更易出错。
- 凸多边形周长含退化线段时常为 2·线段长，题目也可能要求线段长，须按定义处理。

## Minkowski 和

- A+B={a+b}，凸集的和仍凸。两凸多边形均逆时针，边向量按极角归并，可$\mathcal{O}(n+m)$构造和的边界。
- 先去连续共线冗余点，将各自最低 y、再最低 x 的顶点旋转到首位。初始点为两个首点之和。
- 比较下一条边方向，较小者推进；同向则两条边相加并同时推进。走完所有边后删除重复尾点。
- 反射 -B 后的 A+(-B) 可把两凸多边形相交化为“原点在差集内”。
- 凸多边形间最短距离也等于原点到 A+(-B) 的距离，若原点在差集内则为 0。
- 用边归并时必须有完整极角序（半平面加叉积），单独看叉积不能全局比较相反方向。

# 计算几何 · 凸多边形 $O(\log n)$ 查询与切线

- **适用问题**：大量询问判点是否在凸包内、沿给定方向求凸包极值点、从凸包外一点求两条切线。
- **复杂度**：单次查询 $\mathcal{O}(\log n)$，空间 $\mathcal{O}(1)$，$n, q \le 2\cdot 10^5$ 稳过。
- **用法**：先由 `convex_hull` 得到逆时针严格凸包 `p`；`point_in_convex(q, p)` 返回 `1/0/-1`（内/边/外），`convex_extreme(p, dir)` 返回最大点积下标，`convex_tangents(p, q)` 返回 `{右切点, 左切点}`（非严格外部返回 `{-1, -1}`）。

[C++ 源码](../templates/06-geometry/convex-query.cpp)

# 计算几何 · 动态凸包（在线整数插点）

- **适用问题**：在线逐个加点，同时实时查询某点是否在当前凸包内或查询当前凸包面积。
- **复杂度**：单次插点均摊 $\mathcal{O}(\log n)$，单次查询 $\mathcal{O}(\log n)$，查两倍面积 $\mathcal{O}(1)$；支持 $n \le 2\cdot 10^5$。
- **用法**：多测先调 `DynHull::init()`，插点 `DynHull::add(x, y)`，判包含 `DynHull::inside(x, y)`（含边界），读两倍面积 `DynHull::area2()`（`i128` 精确值）。

[C++ 源码](../templates/06-geometry/dynamic-hull.cpp)

# 计算几何 · Minkowski 和与多边形三角剖分

## 01 · Minkowski 和（$\mathcal{O}(n + m)$）

[C++ 源码](../templates/06-geometry/minkowski.cpp)

## 02 · 简单多边形耳切法三角剖分（$\mathcal{O}(n^2)$）

[C++ 源码](../templates/06-geometry/triangulation.cpp)

# 计算几何 · 三角剖分与 Voronoi

## 简单多边形与点集剖分

- 无洞简单 n 边形可分成 n-2 个三角形，用 n-3 条互不相交的内部对角线。带 h 个洞时需区分桥接顶点的重复计数。
- 耳切法删除一个凸耳，三角形内部不得含其他顶点。初始化全部耳后，每次仅更新两个相邻顶点，可$\mathcal{O}(n^{2})$；每轮重判全部顶点可退化为$\mathcal{O}(n^{3})$。
- 对凹多边形必须先判断对角线位于内部，退化共线点与边界点要统一处理。

## Delaunay 三角剖分

- 三角形的外接圆内部不含其他输入点，称满足空圆条件。无四点共圆时三角剖分唯一；共圆时可有多解。
- DT 最大化最小角，且最小生成树边与欧氏最近点对边包含在其中（适当处理退化）。
- 局部四边形凸时，可翻转对角线恢复空圆条件。非凸四边形不能直接翻边。

[C++ 源码](../templates/06-geometry/incircle.cpp)

- 当 ABC 逆时针，incircle>0 表示 D 在外接圆内。ABC 顺时针时符号反转，三点共线时无唯一外接圆。

## 两条构造路线

```text
Bowyer-Watson:
    start with a super-triangle that strictly contains all points
    insert a point and locate triangles whose circumcircles contain it
    remove those triangles; extract the cavity boundary
    connect the boundary to the new point
    finally remove every triangle incident to a super-triangle vertex
Divide and conquer:
    split by x, triangulate both halves
    locate the lower common tangent
    merge upward while deleting edges that violate the empty-circle test
```

- 随机增量配合点定位、冲突维护可达到期望$\mathcal{O}(n \log  n)$。每次暴力遍历全部三角形找洞会退化到$\mathcal{O}(n^{2})$。
- 重复点先去重，全共线单独输出线结构。共圆用一致的符号扰动或编号规则破平局，防止反复翻边。

## Voronoi 图

- 每个点的区域是离它不比其他站点更远的位置，边在两站点的垂直平分线上。普通欧氏点 Voronoi 单元为凸集。
- 与 DT 对偶：Delaunay 三角形外心是 Voronoi 顶点，相邻三角形外心相连得 Voronoi 边，凸包外侧对应无界射线。
- 有界窗口内可按各对站点的“更近一侧”半平面裁剪。全部单元共$\mathcal{O}(n^{2})$个约束，逐次裁剪的总时间还取决于中间顶点数。

# 计算几何 · Delaunay 三角剖分（Bowyer-Watson）

- **适用问题**：满足空圆性质的平面点集三角剖分，可用于求欧氏 MST 候选边、对偶 Voronoi 图或最大空圆。
- **复杂度**：朴素 Bowyer-Watson 最坏 $\mathcal{O}(n^2)$，空间 $\mathcal{O}(n)$，适合 $n \le 2000$。
- **用法**：输入已去重点集 `pts`（$n \ge 3$），调用 `delaunay(pts)` 返回逆时针三角形顶点下标 `{a, b, c}`；内置坐标归一化与符号无穷远超三角形，不吞扁平凸包边。

[C++ 源码](../templates/06-geometry/delaunay.cpp)

# 计算几何 · 旋转卡壳

- **适用问题**：点集最远点对（凸包直径）、最小面积/周长外接矩形、两凸包最小/最大距离。
- **复杂度**：求凸包 $\mathcal{O}(n \log n)$，卡壳本身 $\mathcal{O}(h)$（$h$ 为凸包点数）。
- **用法**：先求凸包 `h = convex_hull(pts)`，再调 `convex_diameter2(h)` 返回最远点对距离的**平方**。

## 凸包直径（平方距离）

输入为逆时针凸包且仅保留极点，重复首点不放在末尾。空或单点返回 0，两点直接计算。

[C++ 源码](../templates/06-geometry/rotating-calipers.cpp)

- 凸包生成$\mathcal{O}(n \log  n)$，卡壳本身$\mathcal{O}(h)$。相等的最远支撑点可能有两个，因此检查 j 与 j+1。
- 若原数据是整数，面积比较与距离平方可用 i128，得到精确最远点对。

## 最小面积外接矩形

- 最优矩形至少有一条边与凸包某条边平行。枚举边方向$u=\mathrm{unit}(p_{i+1}-p_i)$，v=perp(u)。
- 令 L=min dot(p,u)、R=max dot(p,u)、B=min dot(p,v)、T=max dot(p,v)，矩形面积 (R-L)(T-B)。
- 四角分别为 uL+vB、uR+vB、uR+vT、uL+vT。此处点已按同一全局坐标投影。
- 对逆时针凸包，方向旋转时四个极值点单调前进，可用四指针把每次$\mathcal{O}(h)$扫描降到总$\mathcal{O}(h)$。
- 指针推进按下一点的投影严格改善，等号时统一选择规则并限制每轮最多 h 次，避免共线导致死循环。
- 点的最小面积为 0，线段的宽为 0，外接矩形退化。周长最小矩形可用同类支撑，但比较目标改为 2(宽+高)。

## 平行支撑与凸集距离

- 一条边及其最远对点构成平行支撑，得到该方向的宽。最小宽度枚举凸包边即可。
- 两凸多边形最远/最近距离均满足反平行支撑，卡壳实现见下一页；最近距离也可转成 Minkowski 差后求原点到边界的最短距离。
- 卡壳依赖凸性与有序边界。先对任意点集求凸包，再应用上述单调性。

# 计算几何 · 最小面积与周长外接矩形

- **适用问题**：求包含平面点集的最小面积或最小周长任意朝向外接矩形。
- **复杂度**：求凸包 $\mathcal{O}(n \log n)$，四指针旋转卡壳 $\mathcal{O}(h)$，$n \le 2\cdot 10^5$ 稳过。
- **用法**：先由 `convex_hull(pts)` 得逆时针严格凸包 `h`，调用 `auto [area, perim] = min_bounding_box(h);`；点集退化为点或线段时面积返回 `0`。

[C++ 源码](../templates/06-geometry/min-bounding-box.cpp)

# 计算几何 · 旋转卡壳（两凸包最远/最近距离）

- **适用问题**：给定两凸包（或两点集先求凸包），求两凸包间最远点对距离与最近距离（支持相交、相切、包含及点/线段退化）。
- **复杂度**：求凸包 $\mathcal{O}(n \log n + m \log m)$，卡壳本身 $\mathcal{O}(n + m)$，$n, m \le 2\cdot 10^5$ 稳过。
- **用法**：输入逆时针严格凸包 `a, b`（若题目直接给非严格凸包，先过 `convex_hull` 或 $\mathcal{O}(n)$ 的 `clean_convex`）；`convex_max_dist2(a, b)` 返回最远距离**平方**，`convex_min_dist(a, b)` 返回最近距离（相交/包含返回 `0`，任一为空均返回 `-1`）。

[C++ 源码](../templates/06-geometry/convex-distance.cpp)

- 无论最远距离还是不相交时的最近距离，最优对均落在反平行支撑线上；对称扫描 `(a, b)` 与 `(b, a)` 可覆盖全部点-点、点-边与平行边对踵关系。
- 最近距离结合分离轴定理（SAT）：存在某条边使另一凸包全部点位于其严格外侧（最大叉积 $< 0$）当且仅当两凸包严格不相交；否则必然相交或包含，直接返回 `0`。

# 计算几何 · 半平面交

## 有向线左侧约定与有界裁剪

保留$\mathrm{cross}(B-A,P-A)\geq 0$的一侧。下面对已有凸多边形逐条裁剪，适合约束数中等或已知初始边界的题。

[C++ 源码](../templates/06-geometry/half-plane-clip.cpp)

- 此模板先将方向向量单位化，再用 `sgn` 判边界并对退化线段去重，确保交点参数在 [0,1]。浮点噪声较大时，按题意将边界统一平移一个容差后再裁剪。
- 从题目给定的固定顶点数外框开始，每条半平面裁剪一次，最坏$\mathcal{O}(k^{2})$。初始有 h 个顶点时为$\mathcal{O}(k(h+k))$，结果可能为空、点或线段。
- 用人工大矩形框住无界解，会改变问题。只有已知所有合法答案都在框内，才可把框当作真正约束。

## 排序加双端队列，$\mathcal{O}(k \log  k)$

```text
sort directed lines by direction angle
merge same-direction parallel lines, retaining the stricter left half-plane
for each line L:
    while intersection(last two lines) is outside L: pop back
    while intersection(first two lines) is outside L: pop front
    push L
finish by pruning both ends against the opposite end line
intersect each pair of adjacent deque lines, including last with first
```

- 判断同方向先看叉积为 0，再看点积>0。反向平行不属于同一组，可能形成条带，也可能互相矛盾。
- 相同方向时，若 cross(v,b-a)>0，经过 b 的左半平面比经过 a 的更严格。
- 浮点角度可用 atan2 排序，平行处理单独做容差判断。不要把 EPS 相等放进 sort 比较器。
- 队列中相邻平行线不能直接求交。需把空集、无界条带、低维可行集与有面积多边形分开表达。

## 多边形的核

- 简单多边形逆时针时，对每条边取左半平面，相交得到能看到整个多边形的点集。顺时针须先反向。
- 核为空则不是星形多边形；非空核可能退化。多边形自身的包围盒是合法外框，可用于有界裁剪。
- 严格半平面与闭半平面在切边、点接触时答案不同，按题目要求统一不等号。

# 计算几何 · O(n log n) 半平面交

- **适用问题**：多边形核、大量半平面公共可行域、凸多边形交集、线性约束二维可行域。
- **复杂度**：极角排序 + 双端队列 $\mathcal{O}(n \log n)$，空间 $\mathcal{O}(n)$，$n \le 2\cdot 10^5$ 稳过。
- **用法**：每个半平面构造 `HLine(a, b)`（自动单位化方向，保留 `a -> b` 左侧），传入 `half_plane_intersection(lines)` 返回去重后的逆时针凸多边形顶点（空/无界返回空，退化为点或线段返回 1/2 点；无界时可先加超大包围盒）。

[C++ 源码](../templates/06-geometry/half-plane-inter.cpp)

# 计算几何 · 扫描线与矩形面积并

## 离散化 y、维护实际覆盖长度

矩形为整数坐标$(x_{1},y_{1},x_{2},y_{2})$，默认$x_{1}\leq x_{2}$、$y_{1}\leq y_{2}$。退化矩形跳过。线段树叶子代表 [Y[i],Y[i+1])，不是一个坐标点。

[C++ 源码](../templates/06-geometry/rectangle-union.cpp)

- $\mathcal{O}(n \log  n)$时间、$\mathcal{O}(n)$空间。面积贡献先用旧覆盖长度乘横向位移，再处理本 x 的全部事件。
- 周长并还需维护覆盖段数与端点覆盖标记。竖向贡献要处理同 x 的增删重合，不能只用组前后总长度差。
- 二维离线数点按 x 排序，将 y 压缩，用区间计数结构维护。矩形查询拆为四个前缀，边界统一$\leq $或 <。

# 计算几何 · 扫描线判线段集相交

- **适用问题**：判定给定 $n$ 条线段中是否存在任意两条相交（含端点接触与共线重叠），常与二分答案结合。
- **复杂度**：Shamos-Hoey 扫描线 $\mathcal{O}(n \log n)$，空间 $\mathcal{O}(n)$，$n \le 2\cdot 10^5$ 稳过。
- **用法**：传入 `vector<pair<Point, Point>> segs`，调用 `any_segments_intersect(segs)`；无交返回 `{-1, -1}`，否则返回一对相交线段下标 `{i, j}`。

[C++ 源码](../templates/06-geometry/segments-any-intersect.cpp)

# 计算几何 · 平面图转对偶图

- **适用问题**：给定平面嵌入的顶点坐标与互不相交的无向边，提取所有最小闭合面与无界外面，建对偶图（如平面图最小割转最短路、区域面积统计）。
- **复杂度**：极角排序 $\mathcal{O}(m \log m)$，半边追踪 $\mathcal{O}(m)$，$n, m \le 10^5$ 稳过。
- **用法**：1-based 顶点；调 `PlanarDual::init(n)`，填坐标 `p[1..n]`，加无向边 `add_edge(u, v)`，调 `build(n)` 后读 `face[2*i]` 与 `face[2*i+1]` 即原边两侧面号；连通含环图 `area2[f] < 0` 为无界外面（树退化为 `0`，多连通块各自有负面积外环）。

[C++ 源码](../templates/06-geometry/planar-dual.cpp)

# 计算几何 · 平面最近点对

- **适用问题**：给定平面 $n$ 个点，求任意两点间最小欧氏距离。
- **复杂度**：分治 + 按 $y$ 归并 $\mathcal{O}(n \log n)$，空间 $\mathcal{O}(n)$，$n \le 2\cdot 10^5$ 稳过。
- **用法**：直接调 `closest_pair2(pts)` 返回最近点对距离的**平方**（点数 $< 2$ 返回 $+\infty$）。

## 分治与归并，$\mathcal{O}(n \log  n)$

[C++ 源码](../templates/06-geometry/closest-pair.cpp)

- 递归入口按 x 划分，出口将该段排成 y 序。必须先保存 `middle_x`，不能递归后再读被重排的位置。
- 带状区按 y 排序，平面装箱界保证每点只检查常数个有效邻点。重复点的最近距离为 0。
- 返回平方距离，最后输出时再 sqrt。整数输入若要完全精确，可改距离和比较为宽整数。

## 其他路线与推广

- 扫描线按 x 排序，用按 y 的有序集合保留 x 距离小于当前最佳值的点，在 y 的窄区间中查询。
- 随机网格算法随机打乱，以当前距离为网格尺度；最佳距离改变时重建网格，期望线性但对哈希和退化输入更敏感。
- 最小周长三角形也可用分治带状筛选，但阈值与常数邻域需重新证明，不能把点对代码直接换成三重循环。

# 计算几何 · 圆与切线

## 直线与圆、两圆交点

- 直线投影 H=proj(O,AB)，d=|O-H|。d>r 无交，d=r 相切，d<r 时交点为 $H\pm\frac{B-A}{|B-A|}\sqrt{r^2-d^2}$。
- 两圆中心$\mathcal{O}_{1}$、$\mathcal{O}_{2}$，$d=|\mathcal{O}_{2}-\mathcal{O}_{1}|$。同心时先判是否重合；非同心时，$d>r_{1}+r_{2}$外离，$d<|r_{1}-r_{2}|$内含。
- $a=\frac{r_1^2-r_2^2+d^2}{2d}$，$H=O_1+(O_2-O_1)\frac{a}{d}$，$h^{2}=r_{1}^{2}-a^{2}$，交点 $H\pm\operatorname{perp}(O_2-O_1)\frac{\sqrt{h^2}}{d}$。
- 相切只保留一个交点。因舍入得到很小的负$h^{2}$时取$\max (0,h^{2})$，明显负值须判无交。

## 点到圆切线、两圆公切线

- 点 P 在圆外，设 v=P-O、$d^{2}=|v|^{2}$。切点 $O+\frac{r^2}{d^2}v\pm\frac{r\sqrt{d^2-r^2}}{d^2}\operatorname{perp}(v)$。
- 点在圆上只有一个切点，圆内无实切线。P=O 须先排除。
- 两圆切线可枚举第二圆的有向半径$r_{2}$或$-r_{2}$。令$(\Delta r)=r_{1}-r_{2}$、$v=\mathcal{O}_{2}-\mathcal{O}_{1}$，要求$|v|^{2}\geq (\Delta r)^{2}$。
- 法向量 $\boldsymbol{n}=\frac{v\,\Delta r\pm\operatorname{perp}(v)\sqrt{|v|^2-(\Delta r)^2}}{|v|^2}$，切点为$\mathcal{O}_{1}+n r_{1}$与$\mathcal{O}_{2}+n r_{2}$。有向半径取负给内公切线。

## 圆交面积与角度

- 两圆外离面积为 0，内含面积为较小圆面积，同心单独处理。
- 一般情况下 $\alpha=\arccos\frac{d^2+r_1^2-r_2^2}{2dr_1}$，$\beta $同理，面积 $r_1^2\alpha+r_2^2\beta-dr_1\sin\alpha$。
- 弧长$r\theta $，扇形面积 $\frac{r^2\theta}{2}$，$\theta $用弧度。圆弓形有向面积 $\frac{r^2}{2}(\theta-\sin\theta)$。

## 圆与多边形面积交

- 将圆心平移为原点，逐条有向边求“原点-边”三角形与圆的有向交面积再求和。
- 用线段与圆的交点参数把边分段。子段中点在圆内时贡献 cross(A,B)/2；在圆外时贡献 $\frac{r^2}{2}\operatorname{atan2}(\operatorname{cross}(A,B),\operatorname{dot}(A,B))$。
- 线段退化、切点、端点在圆上与跨越负 x 轴时都要保持有向角。最终面积取绝对值。
- 二次方程求交参数只保留 [0,1] 内并去重，将 0、1 加入排序后逐段积分。

## 常见退化检查

- 半径必须非负。r=0 是点，可独立处理。重复点不能直接归一化方向向量。
- 输入含完全重合圆时，交点不是有限集合，输出结构要区分“无交、有限交、重合”。
- 圆切线、圆交等公式在浮点下容易出现 -0，输出可将绝对值小于输出精度的数置 0。

# 计算几何 · 圆的交点与切线

- **适用问题**：直线与圆交点、两圆交点、点到圆切点（解析几何模拟、视线遮挡、最小圆切线等）。
- **复杂度**：单次调用 $\mathcal{O}(1)$，全部已用 `sgn` 处理相切与相离边界。
- **用法**：复用 `Point` 与 `Circle`，直接调用 `circle_line_inter` / `circle_circle_inter` / `point_circle_tangents`，返回 0、1 或 2 个交点/切点。

[C++ 源码](../templates/06-geometry/circle-ops.cpp)

# 计算几何 · 两圆公切线、圆面积交与多边形面积交

- **适用问题**：两圆面积交、两圆全部外/内公切线、圆与任意简单多边形（可凹）的面积交。
- **复杂度**：两圆操作 $\mathcal{O}(1)$，圆与 $n$ 边形面积交 $\mathcal{O}(n)$。
- **用法**：`circle_circle_area(a, b)` 返交面积；`circle_circle_tangents(a, b)` 返切点对 `{pa, pb}`（相切时 `pa == pb`）；`circle_polygon_area(c, poly)` 返非负交面积。

[C++ 源码](../templates/06-geometry/circle-area-tangents.cpp)

# 计算几何 · 多圆面积并（格林公式）

- **适用问题**：求平面上 $n$ 个圆并集的总面积（可含重合、内含与零半径圆）。
- **复杂度**：$\mathcal{O}(n^2 \log n)$，空间 $\mathcal{O}(n)$，$n \le 2000$ 稳过（精度高于自适应辛普森）。
- **用法**：直接调用 `circle_union_area(circles)` 返回并集总面积；若只求曲线/一般图形面积并也可配合数学杂项章的自适应辛普森积分。

[C++ 源码](../templates/06-geometry/circle-union.cpp)

# 计算几何 · 随机增量与最小圆覆盖

- **适用问题**：求覆盖平面给定 $n$ 个点的最小半径圆（圆心与半径）。
- **复杂度**：随机打乱后期望 $\mathcal{O}(n)$，空间 $\mathcal{O}(n)$，$n \le 2\cdot 10^5$ 稳过。
- **用法**：直接调 `Circle c = smallest_circle(pts);`，读 `c.o`（圆心）与 `c.r`（半径）。

## 三点外接圆与三层循环

[C++ 源码](../templates/06-geometry/minimum-enclosing-circle.cpp)

- 空集返回半径 -1 作为无圆标记，单点半径为 0。共线三点用最远两点的直径圆。
- den 接近 0 时外接圆数值敏感，必要时用更高精度或按数据误差做共线分类。不能随意把所有瘦三角形当作共线。
- 随机打乱后期望$\mathcal{O}(n)$，确定输入顺序下三层循环最坏$\mathcal{O}(n^{3})$。固定随机种子便于复现测试。

## 为什么随机增量能加速

- 最优圆由最多 3 个边界点确定，随机前缀中的新点成为边界的概率小，内层重建的高成本被低触发概率摊薄。
- 先判是否违反现有解，违反才固定该点为新的边界约束；两层、三层分别对应固定两个、三个边界点。
- Delaunay、增量凸包也使用随机顺序与冲突结构。每个问题都需单独证明局部更新正确和期望工作量。

# 计算几何 · 反演变换

## 定义与基本公式

反演中心 O、正参数$k=R^{2}$，P≠O 的像 $P'=O+\frac{k(P-O)}{|P-O|^2}$。满足 OP·OP'=k，连续做两次回到原点。

[C++ 源码](../templates/06-geometry/inversion.cpp)

- O 对应无穷远点，图形经过 O 时像可能从圆变成直线。不要将 O 本身送入除法公式。
- 距离满足 $|P'Q'|=\frac{k|PQ|}{|OP||OQ|}$。反演保角的绝对值，但反向，不保持长度、面积或内外关系。

## 圆、直线的像

- 圆心 C、半径 r，令 c=C-O、$\delta =|c|^{2}-r^{2}$。$\delta \ne 0$时像仍为圆，中心 $O+\frac{k c}{\delta}$，半径 $\frac{kr}{|\delta|}$。
- $\delta =0$时圆经过 O，像为直线 c·(X'-O)=k/2。不能继续使用除以$\delta $的圆公式。
- 直线过 O 时像仍在原直线。平移 O 为原点，直线 n·X=d、d≠0 的像为经过 O 的圆。
- 该圆中心 $\frac{k n}{2d}$，半径 $\frac{k|n|}{2|d|}$。圆心位置依 d 的符号变化。
- $\delta <0$表示 O 在原圆内，圆内区域在像中变为圆外；只转换边界不会自动保留可行侧。

## 切线与 Apollonius 型问题

- 圆或线在非 O 处相切，反演后仍相切。选择相交两圆的交点为中心，可将它们化为两条相交直线。
- 求与给定两圆、一直线相切的圆时，可将部分约束化简，枚举内切/外切的有向半径条件，再反演回去核验。
- 与两条相交直线相切的圆心位于两条角平分线上。与平行线相切的圆心在中线，半径为线距的一半。
- 反演后的线可能对应原来经过 O 的圆，也可能得到不符合原题半径、位置条件的候选，必须回到原坐标检查。
- 多次变换时分别保存中心、k、方向与内外关系。候选点接近 O 时误差被放大，需提高精度。

## 几何录入前检查

- 点方向与多边形朝向是否统一，边界是否算入，输出是否允许退化点、线段、零半径圆。
- 排序比较器是否严格，平方根/反三角函数是否做合法域修正，重复点是否引入零分母。
- 整数差、叉积、点积、面积累加是否在所选类型内，long double 是否符合评测精度。

# 计算几何 · 三维基础与三维凸包

## 向量与直线、平面

- 三维 $\operatorname{dot}(a,b)=\sum_i a_ib_i$。$a\times b=(a_yb_z-a_zb_y,\ a_zb_x-a_xb_z,\ a_xb_y-a_yb_x)$。
- 混合积 [a,b,c]=dot(a,cross(b,c))。四面体有向六倍体积为 [B-A,C-A,D-A]，绝对值除以 6。
- 平面写成 n·X=d，n 非零。三点 A,B,C 给 n=(B-A)×(C-A)，d=n·A；共线时不能定义唯一平面。
- 点到平面距离 $\frac{|n\cdot P-d|}{|n|}$，投影 $P-\frac{n\cdot P-d}{|n|^2}n$。
- 直线 P+tV 与平面交参数 $t=\frac{d-n\cdot P}{n\cdot V}$。分母为 0 时需区分平行无交与直线在面内。
- 两平面交线方向 n1×n2。方向为零则平行或重合，否则选一个坐标固定，解另两个坐标的 2×2 方程。

## 夹角、异面线距离

- 两直线的锐夹角 $\cos\theta=\frac{|u\cdot v|}{|u||v|}$。有向向量夹角不取绝对值。
- 线与面夹角 $\sin\theta=\frac{|v\cdot n|}{|v||n|}$，两平面的锐夹角看两法向量。
- 异面直线 P+tu、Q+sv 的距离为 $\frac{|(Q-P)\cdot(u\times v)|}{|u\times v|}$；平行时改用 $\frac{|(Q-P)\times u|}{|u|}$。
- 线段到线段还要约束两个参数在 [0,1]，无约束最近点落在外部时回到边界端点距离问题。
- 三面角的面角 a,b,c 对应对二面角 A,B,C，有 $\frac{\sin a}{\sin A}=\frac{\sin b}{\sin B}=\frac{\sin c}{\sin C}$。另有 $\cos a=\cos b\cos c+\sin b\sin c\cos A$。

## 增量三维凸包

```text
find four non-coplanar points and build an outward-oriented tetrahedron
for each remaining point P:
    mark each face ABC visible if dot(cross(B-A,C-A), P-A) > 0
    delete all visible faces
    find horizon edges shared by one visible and one invisible face
    connect each horizon edge to P, orienting new triangles outward
```

- 初始点先去重，再找不共线的三点、不共面的第四点。仿射维度为 0/1/2 时分别退化成点、线段、平面凸包。
- 维护有向边邻接，删除可见面内部的边，地平线边才能接新面。所有面的方向必须一致。
- 保留初始四面体内部点可检查新面朝向，该点始终在最终凸包内。随机打乱能改善一般增量算法的表现。
- 简单扫描所有面的增量法最坏$\mathcal{O}(n^{2})$，三维凸包面数为$\mathcal{O}(n)$。不应将随机打乱直接当作最坏$\mathcal{O}(n \log  n)$保证。
- 封闭有向三角面凸包的体积为 $\frac{1}{6}\left|\sum\operatorname{dot}(A,\operatorname{cross}(B,C))\right|$，表面积为 $\frac{1}{2}\sum|\operatorname{cross}(B-A,C-A)|$。

# 计算几何 · 三维基础与增量三维凸包源码

- **适用问题**：三维点积/叉积/混合积、点到平面距离、增量三维凸包（$\mathcal{O}(n^2)$）及其表面积与体积计算。

[C++ 源码](../templates/06-geometry/geometry-3d.cpp)

# 计算几何 · 三维进阶操作与球面几何

- **适用问题**：绕任意轴三维旋转、线面交、两平面交线、异面直线/空间线段最短距离、球面经纬度坐标、大圆距离与球面三角形面积。
- **复杂度**：全部单次 $\mathcal{O}(1)$。
- **用法**：复用 `P3` 与 `dot3`/`cross3`/`len3`；线面交、面面交平行或重合时返回 `nullopt`；球面函数默认球心在原点、半径 `r`，经纬度均为弧度。

[C++ 源码](../templates/06-geometry/geometry-3d-ops.cpp)

# 计算几何 · 手写有理数

分数始终约为最简形式，分母为正，零统一为 0/1。分子和分母存 ll，中间运算用 i128，约分用 GNU 的 std::__gcd，传入同类型非负整数（类型别名见数论章）。

[C++ 源码](../templates/06-geometry/rational.cpp)

- 比较用宽整数交叉乘，无需 eps。可用于 sort、set 和 pair 坐标的字典序。
- 直线 $y=x$ 与 $x+2y=1$ 的交点为 x=y=Rat(1,3)。一般直线交点可用克拉默法则，行列式为 0 时先判平行或重合。
- 构造时传 ll 范围内的分子和非零分母，除数须非零。每一步约分后的分子和正分母都须能用 ll 表示。
- 输入十进制坐标时，从字符构造分子和 10 的幂作为分母，避免先转浮点。输出读 p 和 q。

# 计算几何 · 纯整数二维几何

- **适用问题**：坐标为大整数（如 $|x|, |y| \le 10^9$）且需严格零浮点误差的叉积判向、极角排序、线段判交与二维凸包。
- **复杂度**：基础运算 $\mathcal{O}(1)$，凸包 $\mathcal{O}(n \log n)$，全过程使用 `i128` 防止乘积溢出。
- **用法**：复用数论章的 `ll` 与 `i128`；用 `Pt{x, y}` 存整点，`polar_cmp` 做严格弱序极角排序，`seg_inter` 判线段相交，`int_convex_hull` 求逆时针严格凸包。

[C++ 源码](../templates/06-geometry/int-point.cpp)
