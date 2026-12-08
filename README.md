# cutplank · 板材排样（矩形切割）搜索

> 用 DFS 回溯在 3000×1500 的板材上尽量多地摆放同一规格的矩形产品，并打印排样方案。

## 简介

这是一个 C++ 单文件程序（`main.cpp`），练习「矩形排样 / 二维装箱」这类问题的暴力搜索写法：

- 把板材看作坐标系里的矩形 `(0,0) - (3000,1500)`
- 从 `(0,0)` 出发，每放下一块产品，就尝试从该矩形的**右上角、左下角、右下角、左上角**继续递归摆放
- 摆放前做两种剪枝：**出界剪枝**（`check_inside`）和**相交剪枝**（`is_intersect`）
- 用 `static int max_cur` 记录历史最优摆放数量，把最优解拷贝到 `possible_solution[]`，最后统一打印

产品规格在 `init()` 里给出（单位与板材一致的毫米量级）：

| 索引 | 长 | 宽 | 计划产量 | 利润 |
| --- | --- | --- | --- | --- |
| product[0] | 3000 | 1500 | - | - |
| product[1] | 373 | 201 | 774 | 19.9 |
| product[2] | 477 | 282 | 2153 | 23.0 |
| product[3] | 406 | 229 | 1623 | 21.0 |
| product[4] | 311 | 225 | 1614 | 16.0 |

> 目前 `dfs()` 里的产品循环是 `for (int i = 1; i <= 1; ++i)`，即只排 `product[1]`；
> 想同时排多种规格，把上界改成 `i < 5` 即可（搜索量会大幅上升）。

## 如何编译运行

```bash
# Linux / macOS / WSL
g++ -std=c++11 -O2 main.cpp -o cutplank
./cutplank
```

```bat
:: Windows (MinGW / MSVC cl)
g++ -std=c++11 -O2 main.cpp -o cutplank.exe
cutplank.exe
```

输出形如（`tot` 为最优解中摆放的矩形数量，上限 61）：

```text
-------------------------
print_vector tot=<最优解矩形数>
Rectangle 1
(0,0)(373,201)
Rectangle 2
...
```

> 搜索规模很大（最多 61 层，每层 8 个方向 × 4 个递归子节点），
> 本机用 `-O2` 编译后实测跑了 3 分钟仍未结束（手动终止），属于「作业级暴力搜索」的正常表现。
> 想观察搜索过程可以改用 `main_fulloutput.cpp.bak`（把调试输出打开的那份）编译运行。

`visit[]` / `possible_solution[]` 的容量是 `MAXX = 70`，所以最多记录 61 块（`if (cur > 61) return;`）。

## 项目结构

```text
cutplank/
├── main.cpp                  # 主程序（排样 + DFS 搜索 + 结果打印）
├── main.cpp.bak              # 早期备份版本（279 行，保留作对照）
└── main_fulloutput.cpp.bak   # 打开全部调试输出的版本，用于观察搜索过程
```

`.bak` 文件是历史快照，不参与编译；如果只想保留可运行代码，可以删掉它们或挪到 `docs/` 目录。

## 已知问题（保留原样，未修改逻辑）

- `is_intersect()` 里 `max(a.getB().getY(), b.getB().getY() < min(...))` 少了一对括号，
  实际比较的是 `b.getB().getY() < min(...)` 的布尔值，**Y 方向的相交判断不正确**，
  正确写法是 `max(a.getB().getY(), b.getB().getY()) < min(a.getB().getY(), b.getB().getY())`
- `dfs()` 里 `static int max_cur` 不会随多次调用重置，`main()` 只调用一次时没有问题
- 纯回溯 + 无记忆化，规模一大就会跑很久，属于教学 / 作业级别的实现
- `possible_solution` 用 `memset` 清零、`memcpy` 整体拷贝，依赖 `Rectangle` 是平凡的 POD 布局

## 相关链接

- GitHub 仓库：<https://github.com/MeltYouDown/cutplank>

## 许可证

本项目使用 [MIT 许可证](./LICENSE)。
