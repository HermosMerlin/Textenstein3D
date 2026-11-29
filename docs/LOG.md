# LOG.md — 工作日志

> agent 自动维护，只追加，用户不提醒、不手改。
> 触发：每次会话开始时检查 `git log`；本次会话有代码/验证产出时补一条；纯文档编辑不记。
> 只记事实，不记评价。未初始化 git 时如实写「无法按 commit 记录」，不编时间。

---

## 2026-11-24

- **产出**
  - `assets/`：从 Textenstein 复制 `default_map.txt`、`complex_map.txt`、`wall_brick_16.txt`；`.gitignore`。
  - 初始化 git 仓库并公开推送：`github.com/HermosMerlin/Textenstein3D`（PUBLIC，main 分支）。
  - `CMakeLists.txt`（9 行）；`src/main.cpp`（空文件，未提交）。
- **验证**：`git status` 干净、`main` 跟踪 `origin/main`；远端 8 个文件 + `assets/` + `docs/`。此时**还没有**可编译的源码。
- **未完成 / 卡点**：无。README 按用户要求暂不写。
- **依据**：commit `2f37668`。

### 本日工作量

- 讨论：项目定位、2D 与 3D 渲染差异、CPU 渲染的性能预期、PPM 与 gamma。
- 代码：`CMakeLists.txt` 9 行；`src/main.cpp` 0 行。
- 仓库：1 个 public 仓库，1 次提交。

---

## 2026-11-25

- **产出**
  - `src/main.cpp`（79 行）：拆出 `fill_pattern` / `write_ppm`；`fill_pattern` 改为按坐标生成 RGB 图案（R=x、G=|x-cx|·|y-cy|、B=y，归一化仍写死 800/600/400/300）；`write_ppm` 结尾 `return !out.fail()`，`main` 转成 0/1。
  - `CMakeLists.txt`：C++17、`CMAKE_EXPORT_COMPILE_COMMANDS`、按编译器区分 `/W4 /permissive-` 与 `-Wall -Wextra -Wpedantic`。
  - `CMakePresets.json`：`release` / `debug` 两个 preset（clang 22 + Ninja，产物在 `build/<preset>`）。
  - `docs/evidence/U00-first-ppm.png`、`docs/evidence/U00-verify.txt`；`.clang-format`。
- **验证**
  - `cmake --preset release` / `--preset debug` 均构建成功，0 warning；两种配置运行退出码 0，`out.ppm` = `1440015` 字节，头 15 字节正确。
  - 采样像素：`(400,300) = 186 0 186`、`(200,150) = 136 136 136`，线性 0.5 → 186。
  - 转 PNG 目视：红随 x 增亮、蓝随 y 增亮，无斜纹与通道串位；蓝色在底部，行序正确。
  - 编码循环约 46 ms/帧（≈336 cycles/像素 @3.5 GHz，超过 30 fps 的 243 预算）。
- **未完成 / 卡点**
  - `fill_pattern` 归一化写死 800/600/400/300，未使用传入的 `w`/`h`。
  - `write_ppm` 未校验 `color.size() == w*h*3`。
  - `clang-format --dry-run` 有 70 处不合规。
- **依据**：本次提交（源码、构建文件与 `docs/` 一并提交）。

---

## 2026-11-29

- **产出**
  - `.gitattributes`：`* text=auto eol=lf`，`*.png` / `*.ppm` 标 binary；`CMakeLists.txt`、`CMakePresets.json`、`assets/default_map.txt` 重写为 LF。
  - `src/main.cpp`（113 行）：两个函数移入匿名 namespace 并定义在 `main` 之前；`fill_pattern` 改 `bool`，按 `color.size()` 校验；`write_ppm` 增加 `w/h`、`path`、尺寸三项检查 + `assert`，`expected` 复用给 `reserve`，失败写 `stderr`，写失败用 `std::remove` 清理；`3` 提为 `kChannels`。
  - `.clang-format`：`SortIncludes` 改 true，include 已排序。
  - `docs/TODO.md` 压到 31 行、`AGENTS.md` §10 加 TODO 模板与写作约束。
- **验证**
  - Release / Debug 均 0 warning，`exit=0`，`out.ppm` = `1440015` 字节，头 15 字节正确，两版逐字节一致。
  - 采样 `(799,300)` = `255 0 186`。
  - `clang-format --dry-run src/main.cpp` 零输出；`git ls-files --eol` 无 `w/crlf`。
  - 修掉 `write_ppm` 里重复的 `out.close()`：第二次 close 置 `failbit`，导致每次运行都删掉输出并返回 1。
- **未完成 / 卡点**
  - 归一化分母仍是 `w` / `h`，未改 `w-1`；末列因 gamma 取整仍为 255，2×2 判据未跑。
  - 内层 `for(c)+switch`、魔法数 `2.2f` / `255.0f` / `"out.ppm"`、逐字节 `push_back` 未动。
- **依据**：commit `3128d4d`、`0b2ffe8`。
