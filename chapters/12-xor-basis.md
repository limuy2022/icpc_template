# 线性代数 · 异或线性基与第 k 小

将 64 位无符号整数视为 GF(2) 上向量，复用 `u64` / `u128`。`a[b]` 为最高位在 `b` 的主元，`zero` 记录是否存在非空子集异或出 0。

## 插入、查询、合并与第 k 小异或值

[C++ 源码](../templates/12-xor-basis/xor-basis.cpp)

- `insert` 返回是否增加秩；插入 0 或线性相关向量返回 `false` 并置 `zero = true`。
- `contains(0)` 恒为 `true`（允许空集）；`max_xor(x)` / `min_xor(x)` 求 `x` 与任意子集异或的最值。
- 插入 n 个数得秩 r：允许空集有 $2^r$ 个不同值（每个对应 $2^{n-r}$ 个子集）；非空子集有 $2^r$（`zero == true`）或 $2^r - 1$ 个不同值。`r = 64` 时计数用 `u128`，禁止 `1ULL << 64`。
- 查询 `kth` 前先调一次 `build()`（$\mathcal{O}(64^2)$ 消去低位主元），此后每次 `kth` 为 $\mathcal{O}(64)$。
- `kth(k, res, nonempty)` 为 0-based，越界返回 `false`。`nonempty = true` 且 `zero == false` 时自动跳过 0。
