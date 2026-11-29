# TODO.md — 当前攻略

## 目标

- 做什么：把 U00 剩下的三处收尾改完（参数归一化、写入前校验、格式化）。
- 怎么算过：改 400×300 满幅不崩；错尺寸返回 1 且不留文件；`clang-format --dry-run` 零输出。

## 步骤

### 1 · `fill_pattern` 改用 `w` / `h`

- 位置：`src/main.cpp:29`（红）、`:32`（蓝）、`:36`（绿）
- 改什么：红 `x/(w-1)`，蓝 `y/(h-1)`，绿 `|x-w/2|/(w/2) × |y-h/2|/(h/2)`；删掉内层 `for(c)+switch`，直接写 `color[i+0/1/2]`。
- 为什么：分母写 `w` 时最后一列只到 0.99875，纯白永远出不来。
- 验证：临时改 `kWidth`/`kHeight` = 2/2，右上像素 R 必须是 255（若读到 186，说明分母还是 `w` 不是 `w-1`）。

### 2 · `write_ppm` 把校验挪到开文件之前

- 位置：`src/main.cpp:47-70`
- 改什么：先查 `w>0 && h>0 && path && *path`、`color.size() == size_t(w)*size_t(h)*kChannels`，不满足返回 `false`。
- 为什么：`ios::trunc` 在 `:70`，参数一错就先清空了上一张好图。
- 验证：临时传 `kWidth-1`，返回 1，且 `out.ppm` 保持原样。

### 3 · 常量化与格式化

- 位置：`src/main.cpp:15/24/50/57/58`（`3`）、`:50`（`15`）
- 改什么：`3` 提成 `constexpr int kChannels = 3;`；`15` 删掉，改用 `header.size()`。
- 为什么：`3` 参与内存布局计算，改一处比搜五处安全。
- 验证：`clang-format -i src/main.cpp` 后 `--dry-run` 零输出，Release 仍 0 warning。

## 坑

- 校验放在 `ofstream` 之后 → 失败也留 0 字节文件，验收不成立。
- 改成 `w-1` 之后 `w==1` 分母为 0，要兜底 `1.0f`（现在的 `fw/2.0f` 不会除零）。
- 尺寸判断用 `!=`，用 `<` 会放过“图被静默截断”。
- 文件是 CRLF、配置要 LF，`clang-format -i` 会整文件换行尾，diff 像重写，正常。

## 完成条件

- [ ] 400×300 出图满幅、不越界、不崩
- [ ] 错尺寸返回 1，不留文件
- [ ] `clang-format --dry-run` 零输出
- [ ] Release / Debug 都 0 warning，出图像素一致

## 下一个

U01：`Vec2/3/4` + `Mat4` + `test_math`，把这两个函数搬进 `include/render/framebuffer.h`。
