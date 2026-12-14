# 中国奶龙大学0队 · ICPC 赛场模板

> **中国奶龙大学0队（China Mlik Dragon University Team 0）** 的 ICPC 算法竞赛模板库与纸质手册构建仓库。

这里是 **中国奶龙大学0队** 打比赛用的自研板子库！本仓库整理了队伍在 ICPC / CCPC 等算法竞赛中常用的代码模板、赛场速查笔记、本地对拍工具以及自动测试套件，支持一键排版生成可离线打印的 A4 PDF 纸质手册，助你在赛场上少写 Bug、早点 AC~

无论是备战区域赛、日常刷题还是想参考排版工具，都非常欢迎大家自取使用！

## 内容概览与约定

手册当前覆盖 16 个模块，涵盖 PBDS 与 STL、常用基础、字符串、贪心（$k$ 叉霍夫曼树）、数论、计算几何、图论、组合计数、博弈论、高斯消元、FFT、异或线性基、本地对拍、Python 速查、数据结构（ST 表、树状数组等）与数学杂项（拉格朗日插值、矩阵快速幂等）。

代码统一约定如下：

- **语言标准**：C++ 代码按 GNU C++17 整理，Python 代码兼容 Python 3.9+。
- **下标约定**：图的点号与并查集元素默认从 `1` 开始，字符串下标默认从 `0` 开始。
- **手抄短名**：模块内部直接写 `dfn`、`low`、`dfs` 等。单独抄 SCC 时可省去最外层 `namespace SCC { ... }`，直接调用 `init(n)`、`add(u, v)`、`build()`。组合多个模板时保留命名空间，用 `SCC::id[u]` 等区分同名符号。
- **多测状态**：使用全局数组的模板每次只维护一份状态；多组测试数据时按对应章节说明重新初始化，或重新调用构建函数。

### 仓库结构

```text
.
├── chapters/        # 按编号排序的章节说明与公式（NN-*.md）
├── templates/       # 按章节分目录存放的可编译源码（.cpp / .py）
├── tests/           # 模板正确性验证与编译测试脚本（check.py）
├── build.py         # 从 Markdown 与源码生成 A4 PDF 手册的脚本
├── pyproject.toml   # Python 依赖配置（使用 uv 管理）
└── .clang-format    # 统一的 C++ 代码格式化规则
```

## 生成 PDF 手册

在仓库根目录使用 `uv` 运行构建脚本：

```sh
uv run build.py
```

如需按不同比赛自由勾选章节与算法页，可启动内置本地 Web GUI（零额外依赖）：

```sh
uv run gui.py
```

在界面中勾选所需模块后可直接编译 PDF，或保存为 JSON 预设（如 `profiles/cacc.json`），后续用命令行一键生成：

```sh
uv run build.py --config profiles/cacc.json
uv run build.py --list  # 列出所有章节与专题页
```

脚本按文件名顺序读取 `chapters/NN-*.md`，自动展开引用的源码并输出至 `output/pdf/ICPC-Template.pdf`（该输出路径已加入 `.gitignore`）。

- **排版特性**：自动生成带页码跳转的目录页与 PDF 书签，每个一级标题对应一页 A4；数学公式在本地渲染为矢量图形，打印与构建均无需联网。
- **字体要求**：需要系统具备可嵌入的中文 TrueType 字体（Linux 推荐安装文泉驿正黑，如 Debian/Ubuntu 下的 `fonts-wqy-zenhei`；Windows 默认使用微软雅黑）。也可手动指定 TTF/TTC 字体文件：

```sh
uv run build.py --font /path/to/font.ttf
```

## 编辑与维护模板

修改或新增板子时，源码直接放在 `templates/` 对应章节目录下，文字说明与公式写在 `chapters/` 中。

### 在章节中引入源码

在 Markdown 中单独一行写源码链接，生成 PDF 时会自动展开为代码块（在 GitHub 预览中也可直接点击跳转查看源码）：

```markdown
[C++ 源码](../templates/07-graphs/dinic.cpp)
[Python 源码](../templates/13-stress/stress.py)
```

路径相对于当前章节文件。部分模板依赖同章示例或共用类型/函数，请按手册说明搭配使用。

### C++ 源码编写规范

1. **统一头文件**：每个 `.cpp` 前两行统一写 `#include <bits/stdc++.h>` 和 `using namespace std;`，生成 PDF 时会自动省略这两行以节省版面。
2. **用法示例**：可执行的用法示例以 `int main() { // PDF: body` 开头，正文统一缩进 4 个空格，最后一行用 `}` 结束，示例依赖的 `#include` 放在入口之前。生成 PDF 时仅展开 `main` 函数正文并还原缩进。
3. **独立编译与隐藏代码**：所有 `.cpp` 均可单独编译（例如 `g++ -std=gnu++17 templates/07-graphs/two-sat.cpp -o two-sat`）。纯模板的临时依赖与空 `main` 入口放在以下标记之间，单独编译时生效，被其他示例 `#include` 或生成 PDF 时自动忽略：

```cpp
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
// 仅在单独编译时需要的依赖或空 main()
#endif // PDF: endhide
```

## 格式化 C++ 源码

根目录的 `.clang-format` 统一采用 4 空格缩进与 88 列行宽。格式化全部模板：

```sh
find templates -name '*.cpp' -exec clang-format -i {} +
```

仅检查格式是否合规而不修改文件：

```sh
find templates -name '*.cpp' -exec clang-format --dry-run --Werror {} +
```

## 本地对拍

对拍脚本位于 `templates/13-stress/`：

1. 编译待测程序与暴力程序，在 `templates/13-stress/stress.py` 开头修改 `candidate` 和 `brute` 路径。
2. 赛时编辑 `templates/13-stress/gen.py` 中的 `make_case()`（例如改为 `return tree_case()`）；运行 `python3 templates/13-stress/gen.py` 可单独生成一组测试数据。
3. 运行对拍脚本：

```sh
python3 templates/13-stress/stress.py
```

脚本使用 `diff` 逐行比对输出，发现差异时自动将对应输入保存至 `fail.in`。

## 验证模板正确性

在仓库根目录运行测试脚本（需要 Python 3.9+ 和 GNU C++17，可通过环境变量 `CXX` 指定编译器）：

```sh
python3 tests/check.py
```

测试会逐个编译、链接并运行所有 C++ 模板与示例，按专题使用固定种子小数据、暴力枚举与边界用例进行比对，同时校验 Python 示例与对拍脚本；运行结束后自动清理临时文件。

## 欢迎使用与反馈

这份板子仍在随着队伍的训练和比赛持续打磨与补充。非常欢迎大家参考、使用，也欢迎随时提出宝贵意见~

- 发现了代码 Bug、边界坑点、公式笔误或排版问题？欢迎直接提 Issue 告诉我们！
- 有更简洁高效的写法、更好的赛场技巧，或者想补充新板子？欢迎提交 PR 一起交流讨论！

如果这个仓库对你的训练或比赛有帮助，也欢迎点个 Star 支持一下。祝大家场场顺利、发发 AC、气球拿到手软！🎈
