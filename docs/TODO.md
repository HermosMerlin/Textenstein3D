# TODO.md — 当前攻略

> 只写当前小目标；完成即整份重写。历史在 `LOG.md`。

---

## U00 · 出第一张图（功能达成，剩三件收尾）

**一句话**：项目根目录生成 800×600 的 `out.ppm`，内容正确、编码正确、双配置都能跑。

已复验（2026-11-25，preset `release` / `debug`，clang 22 + Ninja）：

| 检查 | 结果 |
|---|---|
| 编译 | 0 warning（`-Wall -Wextra -Wpedantic` 已写进 `CMakeLists.txt`） |
| 退出码 | 0；失败路径已接上（`write_ppm` 返回 `!out.fail()`，`main` 转成 0/1） |
| 文件大小 | `1440015` ✅ |
| 头 15 字节 | `80 54 10 56 48 48 32 54 48 48 10 50 53 53 10` ✅ |
| 编码 | 线性 0.5 → `186`；`(400,300)` = `186 0 186` ✅ |
| 画面 | 红随 x 变亮、蓝随 y 变亮，无斜纹、无串位；蓝在底部 → 行序正确 ✅ |
| 两种配置 | Release / Debug 都出图，像素一致 ✅ |

证据：`docs/evidence/U00-first-ppm.png`、`docs/evidence/U00-verify.txt`。

**记住这个数**：编码循环约 46 ms/帧（≈336 cycles/像素），已超 30 fps 的 243 预算。U13 加光照前要换查表，现在不动。

---

## 收尾三件（都很短，做完 U00 就结项）

### ☐ 1 · 归一化用参数，不用写死的数

- **现在**：`main.cpp:30/33/36` 里写死 `800.0f`、`600.0f`、`400.0f`、`300.0f`；函数签名有 `w`/`h` 却没用在归一化上。
- **影响**：调用 `fill_pattern(color, 400, 300)` 时颜色只到一半、且 `x > 800` 会越界写回自己的 buffer 之外；改分辨率时图会变形或截断。这是“参数形同虚设”。
- **只改这里**：
  ```cpp
  tmp = float(x) / float(w - 1);                       // 红：x 归一化
  tmp = float(y) / float(h - 1);                       // 蓝：y 归一化
  tmp = std::abs(x - w / 2) / float(w / 2) *           // 绿：到中心的距离
        std::abs(y - h / 2) / float(h / 2);
  ```
- **验证**：把 `kWidth/kHeight` 临时改成 `400/300` 重新构建，图仍应满幅、无截断、无越界；改回来。
- **失败说明**：图只占左上角或右半边发黑 = 还在用写死的常量；崩溃 = 越界写。

### ☐ 2 · `write_ppm` 校验尺寸

- **现在**：`write_ppm` 完全信任 `color` 的大小，`color[i + c]` 可能越界读。
- **只改这里**：`bytes.reserve` 之前加一行
  ```cpp
  if (color.size() != std::size_t(w) * h * 3)
      return false;
  ```
- **验证**：临时把 `main` 里的调用改成 `fill_pattern(color, kWidth - 1, kHeight)`，程序应返回 1 且不留文件；改回。
- **失败说明**：仍返回 0 = 检查没放在最前面。

### ☐ 3 · 格式化与常量

- **现在**：`clang-format --dry-run src/main.cpp` 有 70 处不合规（include 未排序、`)* std::abs` 缺空格、参数缩进）；`3`（通道数）和 `15`（PPM 头长度）还是魔法数。
- **只改这里**：跑 `clang-format -i src/main.cpp`；给两个数起名字，例如 `kChannels = 3`，头长度可以用 `header.size()` 反推，不必单独定义。
- **验证**：`clang-format --dry-run src/main.cpp` 无输出；`cmake --build --preset release` 依旧 0 warning。
- **失败说明**：格式化后编译出错 = `clang-format` 改了跨行的宏或字符串，逐处看 diff 再决定。

---

## 参考卡（卡住时再查）

### 卡 A · PPM 头

`"P6\n800 600\n255\n"` 正好 15 字节；`\n` 是 10，出现 13 就是 `\r`（文本模式写的）。
大小恒等于 `15 + W*H*3`，第一行 = 图像顶部。

### 卡 B · 编码

```cpp
v = std::clamp(v, 0.0f, 1.0f);                      // 夹紧
const float e = std::pow(v, 1.0f / 2.2f);           // gamma
const auto b = static_cast<std::uint8_t>(std::lround(e * 255.0f));
```
夹紧必须在 `pow` 之前（负数开分数次幂是 NaN），`lround` 必须在 `static_cast` 之前（截断丢一档）。
线性 0.5 → **186**；线性 0.25 → **136**。

### 卡 C · 索引

像素 `(x, y)` 的第 `c` 个分量在 `color[(std::size_t(y) * w + x) * 3 + c]`。

---

## 验收（U00）

- [x] 干净重建成功，`-Wall -Wextra -Wpedantic` 零 warning
- [x] 程序返回 0
- [x] `stat -c %s out.ppm` = `1440015`
- [x] `od -An -tu1 -N 15` 与期望一致，无 `13`
- [x] 线性 0.5 输出 186
- [x] 看图无斜纹、无错位；行序正确
- [x] 写失败时退出码非 0
- [x] Release 和 Debug 都能出图
- [x] 证据文件在 `docs/evidence/`，文件名以 `U00` 开头
- [ ] `fill_pattern` 不再依赖写死的分辨率
- [ ] 尺寸不匹配时 `write_ppm` 返回 `false`
- [ ] `clang-format --dry-run` 无输出

---

## 下一个

U01：`Vec2/3/4` + `Mat4`，跑通 `test_math`，并把 U00 的两个函数搬进 `include/render/framebuffer.h`。
