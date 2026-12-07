# MaraDraw

类亿图(EdrawMax)的多类型图表绘制软件,基于 Qt / C++17。

## 结构

- `MaraDraw/` — 主程序(qmake 工程,入口 `MaraDraw.pro`)
  - `src/ui/` — 主窗口与画布
  - `src/forms/` — .ui 界面文件
- 旧 GridPilot(巡逻小车)阶段的代码与设计文档已归档至仓库外 `Desktop\qt\GridPilot_archive\`,也可从 git 历史找回

## 构建

Qt Creator 打开 `MaraDraw/MaraDraw.pro`,或:

```
qmake MaraDraw.pro && make
```
