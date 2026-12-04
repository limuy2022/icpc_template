# 随机数与防 Hack 种子

- **适用问题**：防 Hack 哈希种子、随机打乱（`shuffle`）、随机化算法（Treap / 最小圆覆盖 / 模拟退火 / Pollard Rho）与本地对拍。
- **复杂度**：`mt19937` / `xorshift64` / `splitmix64` 单次生成均为 $\mathcal{O}(1)$（纳秒级）；`shuffle` 为 $\mathcal{O}(n)$。
- **用法**：全库默认用 `mt19937 rng(random_device{}())` 一次性播种；若遇到极严沙箱或旧 MinGW，改用 `time_seed()`（`chrono::steady_clock`）。

[C++ 源码](../templates/18-random/random-utils.cpp)

## 赛场避坑要点

- **绝不在循环内反复调用 `random_device`**：`random_device` 可能触发硬件指令或系统调用，只用来给 `mt19937` / 哈希表播种一次即可。
- **调试与对拍用固定种子**：本地排查 bug 或写 `tests/` 对拍时，把 `random_device{}()` 临时换成固定整数（如 `114514`），保证每次运行结果可复现。
- **不要用 C 的 `rand()` 与 `random_shuffle`**：Windows 下 `RAND_MAX` 只有 `32767` 且 `rand() % n` 分布不均；`random_shuffle` 在 C++17 中已移除，统一用 `shuffle(v.begin(), v.end(), rng32)`。
- **混合强种子技巧**：对极高安全需求可写 `splitmix64(random_device{}() ^ time_seed())`。
