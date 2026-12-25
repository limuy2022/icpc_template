# 线性代数 · 异或线性基与第 k 小

将 64 位无符号整数视为 GF(2) 上向量，复用 `u64` / `u128`。`a[b]` 为最高位在 `b` 的主元，`zero` 记录是否存在非空子集异或出 0。

## 插入、查询、合并与第 k 小异或值

[C++ 源码](../templates/12-xor-basis/xor-basis.cpp)

- `insert` 返回是否增加秩；插入 0 或线性相关向量返回 `false` 并置 `zero = true`。
- `contains(0)` 恒为 `true`（允许空集）；`max_xor(x)` / `min_xor(x)` 求 `x` 与任意子集异或的最值。
- 插入 n 个数得秩 r：允许空集有 $2^r$ 个不同值（每个对应 $2^{n-r}$ 个子集）；非空子集有 $2^r$（`zero == true`）或 $2^r - 1$ 个不同值。`r = 64` 时计数用 `u128`，禁止 `1ULL << 64`。
- 查询 `kth` 前先调一次 `build()`（$\mathcal{O}(64^2)$ 消去低位主元），此后每次 `kth` 为 $\mathcal{O}(64)$。
- `kth(k, res, nonempty)` 为 0-based 去重第 $k$ 小，越界返回 `false`；`nonempty = true` 且 `zero == false` 时自动跳过 0。
- `kth_max_all(n, k, res, nonempty)` 为原 $n$ 个元素所有子集（含重复）的 0-based 第 $k$ 大（同样需先调 `build()`）；已处理 $n \ge 128$ 的移位越界。若需含重复第 $k$ 小，先判越界（防 $k$ 加 1 回绕）再调 `kth(n - cnt >= 128 ? 0 : (k + nonempty) >> (n - cnt), res)`。

# 线性代数 · 前缀线性基与求交

## 前缀 / 带删除时间 / 最大权线性基

- **适用问题**：静态区间 `[l, r]` 异或查询、已知删除时间的离线删点、在线最大权独立集（拟阵贪心）。
- **复杂度**：单次插入与查询均为 $\mathcal{O}(64)$，静态区间预处理 $\mathcal{O}(64 n)$，适合 $n, q \le 5\cdot 10^5$。
- **用法**：区间查询预处理 `pre[i] = pre[i - 1]; pre[i].insert(v[i], i)`，查 `[l, r]` 调 `pre[r].max_xor(l)` / `contains(l, x)` / `rank(l)`；离线删点传删除时刻 `del_t`（不删传极大值，`sum` 为 `i128` 不溢出），时刻 `t` 查 `lim = t + 1`；在线最大权仅插入 `w > 0` 并读 `sum`。

[C++ 源码](../templates/12-xor-basis/prefix-xor-basis.cpp)

## 线性基求交

- **适用问题**：求两个线性空间 $\text{span}(A) \cap \text{span}(B)$ 的一组基（如两段区间或两条路径的公共异或空间）。
- **复杂度**：单次求交 $\mathcal{O}(64^2)$，返回 `XorBasis`（仅含线性无关基向量，`zero` 为 `false`）。
- **用法**：直接调用 `intersect(A, B)`，结果可直接用于 `max_xor`、`contains`、`build` + `kth`。

[C++ 源码](../templates/12-xor-basis/xor-basis-intersect.cpp)

# 线性代数 · 方案还原与大位宽线性基

## 带方案还原的线性基

- **适用问题**：判断 `x` 能否由给定向量异或表示，并构造具体选中的原始下标集合。
- **复杂度**：插入与还原均为 $\mathcal{O}(64)$，至多记录 64 个入基向量，不限原向量总数。
- **用法**：依次 `insert(x, idx)`；查 `recon(x, out)` 得所选 `idx`（`x = 0` 为空集；求非空零子集可在 `insert(x, idx)` 返回 `false` 时调 `recon(x, out)` 再加入 `idx`）。

[C++ 源码](../templates/12-xor-basis/xor-basis-recon.cpp)

## 大位宽 bitset 线性基

- **适用问题**：位宽超过 64（如 $B \le 2000$ 的 01 串异或、图论大环空间基）的插入、判定与最大/最小异或。
- **复杂度**：单次操作 $\mathcal{O}(B^2 / w)$（$w = 64$），按题修改顶部 `BIT_B`，多测复用调用 `clear()`。
- **用法**：构造 `BitBasis`（大位宽建议放全局/静态区），调 `insert(x)`、`contains(x)`、`max_xor(x)`、`min_xor(x)`。

[C++ 源码](../templates/12-xor-basis/bitset-xor-basis.cpp)
