# ICPC 模板 · 链式前向星与位运算

## 01 · 共用链式前向星

[C++ 源码](../templates/02-common/forward-star.cpp)

- head=0 表示链尾，cnt=0 使第一条弧为 1。遍历用 i=head[u]，下一条取 line[i].next。
- 从空图开始只用 add_undirected 时，两条弧的编号为 2k+1、2k+2，割点与桥模板中的无向边号为 k+1。重建图先 init。
- 按题目调整 GN、GA。点号为 1..n，且 n < GN，单张图最多 GA-1 条弧。大对象放全局或声明为 static。

## 02 · 64 位掩码（GNU C++）

[C++ 源码](../templates/02-common/bit-mask.cpp)

- `popcountll(0)` 返回 0；`ctzll` / `clzll` 参数必须非零（64 位掩码位号为 0..63）。
- 枚举非空子集 `for (s = m; s; s = (s - 1) & m)`，对所有掩码总计 $\mathcal{O}(3^n)$。

- 普通、带权、可撤销和可持久化并查集统一见数据结构章的并查集专题。
- 割点、桥与点双连通分量见图论章节，其中的桥模板支持平行边。

# ICPC 模板 · 浮点精度

## 01 · long double

[C++ 源码](../templates/02-common/long-double.cpp)

- 浮点常量加 `L`，例如 `0.1L`。先按 double 舍入的常量再转成 long double，精度已经丢失。
- C 风格输入用 `scanf("%Lf", &x)`，输出用 `printf("%.18Lf\n", x)`。用 `fixed` 时，`setprecision` 指定小数位数。
- x86-64 Linux 上用默认 GCC 选项，double 和 long double 通常分别有 53 和 64 个二进制有效位。用 `numeric_limits<T>::digits` 确认。

## 02 · __float128（GNU C++ 与 glibc）

[C++ 源码](../templates/02-common/float128.cpp)

- GNU C++ 用 `Q` 后缀写常量。x86-64 Linux 上有 113 个二进制有效位。四则运算和比较可直接写。
- 支持 Float128 的 glibc 可用 `strtof128` 读入、`strfromf128` 输出、`sqrtf128` 开方，无需 `-lquadmath`。`%.36g` 保留最多 36 位有效数字，可用于往返转换。
- `sqrtq`、`strtoflt128`、`quadmath_snprintf` 需要链接 libquadmath。赛前按评测命令试编译。

## 03 · 常用数学函数对照

```text
long double              __float128 (glibc)
sqrtl, fabsl             sqrtf128, fabsf128
sinl, cosl, atan2l       sinf128, cosf128, atan2f128
expl, logl, powl         expf128, logf128, powf128
hypotl, fmal             hypotf128, fmaf128
```

- `std::sqrt(x)`、`std::sin(x)`、`std::log(x)` 接受 long double 参数，也返回 long double。
- GNU C++17/20 下，`std::sqrt`、`std::sin`、`std::log` 等可能没有匹配的 __float128 重载。用 glibc 的 `f128` 函数。
- 对 `__float128 x` 调用 `sqrtl(x)` 会先把参数转成 long double。用 `sqrtf128(x)` 保留精度。

# ICPC 模板 · 快读、三分法、单调栈与单调队列

- **适用问题**：整数快读任选 `FastIO` 或 `FastIn`，勿与 cin/scanf 混用；`ternary_max` 实数三分求单峰极值；`sliding_window_min` 单调队列滑动窗口最值；`largest_histogram` 单调栈直方图最大矩形。

[C++ 源码](../templates/02-common/fast-io-ternary.cpp)

# ICPC 模板 · 二分、双指针与赛前检查

## 边界先写在纸上

- **整数二分**：找第一个满足条件的位置。维护左假右真，答案可能不存在时 n 为虚拟真，禁止对它求值。找最后一个真可改查第一个假再减一。
- **实数二分**：先验证两端方向，再按区间长度和误差选择轮数。长度 W 缩至 eps 至少需要 $\lceil\log_2(W/eps)\rceil$ 轮。接近机器精度时中点可能等于端点，优先固定轮数。

```cpp
// 下标 [0,n)，谓词从 false 变 true。n 为 int 范围内的非负数。
int lo = -1, hi = n;
while (lo + 1 < hi) {
    int mid = lo + ((long long)hi - lo) / 2;
    if (ok(mid)) hi = mid;
    else lo = mid;
}
// hi == n 表示不存在；若求最后一个 false，直接取 lo。
```

## 双指针计数与离散化

- **滑动窗口**：非负数组，统计和不超过 K 的非空子数组。固定右端点，所有合法左端点形成后缀，左界只增不减。含负数时不成立，可改用前缀和与树状数组统计。
- **恰好 K 种**：至多 K 种的区间数减去至多 K-1 种。用频数从 0 到 1 和从 1 到 0 的变化维护种类。负上限答案为 0。

```cpp
long long s = 0, ans = 0;
for (int l = 0, r = 0; r < n; ++r) {
    s += a[r];
    while (l <= r && s > K) s -= a[l++];
    ans += r - l + 1;
}
```

- **离散化**：复制所有可能被修改到的值，排序去重得 v。lower_bound 返回首个不小于 x 的位置，upper_bound 返回首个大于 x 的位置。查闭区间 [a,b] 用这两个边界组成半开区间。树状数组下标加一，还原第 i 个值取 v[i-1]。几何长度用原坐标之差。

## 提交前按症状检查

- **WA**：空集与单点、重复值、等号归属、区间开闭、重边自环、不可达状态、根的父亲。手跑一组大测接一组小测，确认计数器、容器、答案与懒标记已重置。
- **溢出**：乘法、减法前提宽。int 约 $2.1\cdot10^9$，ll 约 $9.2\cdot10^{18}$。无穷大先判可达再相加，取模前检查负数。负数整除向零截断。
- **MLE / RE**：元素数乘 sizeof 再除 $2^{20}$ 得 MiB。核对无向边、残量边、可持久化复制路径的池大小。树状数组更新下标不能是 0。
- **TLE**：检查多测全量清空、隐式拷贝、死循环、哈希退化、重复扩展旧堆项。小数据对拍保留种子，极限数据另测。
- **输出**：核对多组输入、大小写、浮点绝对或相对误差、交互刷新。关闭本地重定向和调试输出。
