# PBDS 赛场速查 · 有序树与堆

- **适用问题**：动态维护有序集合并支持查排名/第 $k$ 小/按键拆分合并（替代手写平衡树）；配对堆支持 $O(1)$ 降权与合并（替代手写可并堆）。
- **复杂度**：有序树增删查排名/第 $k$ 小均 $\mathcal{O}(\log n)$；配对堆 `push/modify/join` 均摊 $\mathcal{O}(1)$，`pop/erase` 为 $\mathcal{O}(\log n)$。
- **用法**：直接复制 `OrderedSet<T>` / `Heap` 别名；有序树 `find_by_order(k)` 为 0-based，配对堆 `push` 返回句柄供后续 `modify`/`erase`。

## 01 · 有序树（排名、第 k 小、拆分合并、保留重复值）

[C++ 源码](../templates/01-pbds-stl/ordered-tree.cpp)

[C++ 源码](../templates/01-pbds-stl/ordered-tree-example.cpp)

- `order_of_key(x)` 统计严格小于 `x` 的个数；`find_by_order(k)` 为 0-based 第 k 小，越界返回 `end()`。
- 删单个元素传迭代器 `erase(it)`；允许重复值时用 `(val, unique_id)` 作键。
- `a.split(x, b)` 将严格大于 `x` 的键移到 `b`；`a.join(b)` 要求两树值域严格分离。

## 02 · 可修改配对堆（降权、删除、合并、拆分）

[C++ 源码](../templates/01-pbds-stl/mutable-heap.cpp)

[C++ 源码](../templates/01-pbds-stl/mutable-heap-example.cpp)

- `greater<Item>` 是小根堆；`modify(h, v)` 均摊 $\mathcal{O}(1)$，`join` 为 $\mathcal{O}(1)$，`erase(h)` 为 $\mathcal{O}(\log n)$。
- `pop()`、`erase(h)`、`clear()` 会令对应句柄失效；`split`/`erase_if` 会扫描整堆。

# PBDS 与 STL · 防 Hack 哈希与常用容器

## 01 · 防 Hack `gp_hash_table` 与组合键哈希

[C++ 源码](../templates/01-pbds-stl/hash-table.cpp)

[C++ 源码](../templates/01-pbds-stl/pair-tuple-hash.cpp)

- 默认 `std::hash` 对整数是恒等映射，在 2 的幂桶下极易被卡成 $\mathcal{O}(n^2)$，必须配 `SplitMix` 或 `TupleHash`。
- `unordered_map<pair<int, int>, int, TupleHash> mp;` 可直接用 `pair`/`tuple` 作键。

## 02 · 容器易错点与 `bitset`

[C++ 源码](../templates/01-pbds-stl/stl-containers.cpp)

- `set`/`map` 上必须用成员 `lower_bound`，`std::lower_bound` 退化为 $\mathcal{O}(n)$；`multiset.erase(val)` 会删掉所有副本。
- `bitset` 支持 `_Find_first()` / `_Find_next(i)`（GNU 扩展），遍历所有 1 位只需 $\mathcal{O}(N/w + \text{popcount})$。

# STL 赛场速查 · 字符串与正则表达式

- **适用问题**：字符串模拟、进制解析、按空白或分隔符拆字段，以及小规模格式校验/批量抽数字（`<regex>`）。
- **复杂度**：`string` 查找/替换最坏 $\mathcal{O}(nm)$；`string_view::substr` 为 $\mathcal{O}(1)$ 零拷贝；`<regex>` 常数大，仅用于小规模模拟题。
- **用法**：查找前判 `!= string::npos`；正则优先用原始字符串 `R"(...)"` 写模式，`sregex_iterator` 一次遍历提取全部匹配。

## 01 · 字符串查找、编辑、进制解析与分词

[C++ 源码](../templates/01-pbds-stl/stl-strings.cpp)

- `find` / `rfind` / `find_first_of` 失败返回 `string::npos`；`cin >> x` 后接 `getline` 需先丢掉行尾换行。
- `string_view` 为零拷贝视图，原串改动或销毁后立即失效。

## 02 · 正则表达式 `<regex>`（模拟与解析题）

[C++ 源码](../templates/01-pbds-stl/stl-regex.cpp)

- 常用元字符：`\d` 数字、`\w` 字母数字下划线、`\s` 空白、`.` 任意字符、`+` 一次以上、`*` 零次以上、`?` 可选、`(...)` 捕获组。
- C++ `<regex>` 编译与回溯常数较大，只适合数据规模较小的模拟/格式解析题；大数据改手写扫描或 Python `re`。

# STL 赛场速查 · 算法

- **适用问题**：离散化、二分计数、线性第 $k$ 小、全排列枚举、区间旋转/删除、前缀和/差分、有序集合交并差及原生堆。
- **复杂度**：`sort` $\mathcal{O}(n\log n)$、`nth_element` 期望 $\mathcal{O}(n)$、`partial_sort` $\mathcal{O}(n\log k)$、二分 $\mathcal{O}(\log n)$、`next_permutation` 均摊 $\mathcal{O}(1)$。
- **用法**：区间统一半开 `[first, last)`；`unique`/`remove_if` 只移位不缩容，须配合 `v.erase(..., v.end())`；`accumulate` 防溢出初值传 `0LL`。

[C++ 源码](../templates/01-pbds-stl/stl-algorithms.cpp)

- `next_permutation` / `prev_permutation` 自动跳过重复排列，最后一次返回 `false` 并恢复首/尾序。
- `any_of` / `all_of` / `none_of` 对空区间分别返回 `false` / `true` / `true`；`<numeric>` 还提供 `gcd(a, b)` 与 `lcm(a, b)`。
