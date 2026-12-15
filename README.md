# MaraDraw

类亿图(EdrawMax)的多类型图表绘制软件,基于 Qt 6 / C++17(qmake)。

> 📋 开发路线图与任务清单:[docs/PLAN.md](docs/PLAN.md) — 所有开发工作以此为准。

## 架构总览

软件分两个世界,单向对话:

```
┌─ diagram(视图层:眼睛和手)────────────────────┐
│  DiagramView(画布视口)                        │
│  DiagramScene(对账员:数据↔item 的翻译)         │
│  DiagramGroup(组合根:一个图元的全部零件容器)     │
│  DiagramBlock / DiagramPin / DiagramArrow(零件) │
└───────────────┬───────────────────┘
                │ ① 调用:只准调 core 的方法(add/move/remove)
                │ ② 通知:core 发信号,视图追着数据刷新
┌───────────────▼───────────────────┐
│ core(数据层:唯一的真相)             │
│  Document(户口本:QHash<id,Shape*>) │
│  Shape 体系(图元档案,纯数据)        │
│  (规划中)命令撤销 / 序列化 / 注册表   │
└───────────────────────────────────┘
```

**铁律**:数据只有一份(住在 core),界面全是它的镜像;对话只许单行道 — 视图可以调数据,数据永远不认识界面(core/ 下 grep 不到任何 QGraphics/QWidget 头)。

## 核心设计决策

| 决策 | 内容 | 换来什么 |
|---|---|---|
| **QUuid 身份制** | 每个图元构造时经 `QUuid::createUuid()` 发号,一切引用(撤销/连线/序列化)凭 id,不存指针 | 无悬空指针;跨文档、粘贴不撞号;改名不伤筋动骨 |
| **乙模型:Element 单类数据驱动** | 画布元素只有一个 `Element` 类:物种是 `type` 字段("rect"/"diamond"/"edge"…),物种专属数据(路径顶点、锚点表…)存 `extra`;**没有 Shape 抽象基类、没有物种子类、没有工厂 if**(先例:draw.io 的 mxCell)。逃生门:出现"行为本质不同"的物种(如内嵌文字编辑)时,该物种才升级为子类 | 加新图元 = 加数据(一个 type + extra),零代码;序列化天然简单;类型分发只在视图层集中一处 |
| **变更收口** | 数据的一切修改只走 Document 的方法;UI 禁止直改,只能调方法(将来:发命令) | 撤销管线一条;数据永远完整可序列化 |
| **镜像不存档** | 视图 item 只持有 `id + Document*` 两张"查询凭据",所有数据现场向档案借阅;能推导的状态不存储 | 数据单源;显示层可随时砸碎重建 |
| **先记后画** | 画布创建图元 = 先 `createShape` 入册,后 scene 对账造脸;顺序永不颠倒 | 崩溃不丢数据;册子永远是完整真相 |
| **组合根** | `DiagramGroup`(QGraphicsItemGroup)是图元的容器本体:块体/标签/引脚都是它的孩子;Pin 挂 Block、Block 挂 Group | 父动子随、父亡子灭,零同步代码 |
| **命令式撤销(规划)** | QUndoStack + 每种"变更种类"一个小命令(增/删/移/泛化属性);栈与按钮全软件唯一 | 撤销只认数据不认功能;新形状零撤销代码 |
| **主题 token(规划)** | 语义色 token(JSON)→ QSS 模板 → 全局唯一一处 setStyleSheet;自绘件听 themeChanged 重绘 | 界面随便改,换肤一行命令;无散装色值 |

## 目录结构

```
MaraDraw/src/
├── core/                 数据层(纯 Qt Core,无界面头)
│   ├── document.h/cpp        Document:图元登记表 + 唯一写入口
│   └── element.h/cpp         Element:画布元素单类(乙模型:id/type/几何/样式/extra)
├── diagram/              视图层
│   ├── diagramview.*         QGraphicsView:视口(缩放/平移将来加)
│   ├── diagramscene.*        QGraphicsScene:对账员,持有 id→Group 对照表
│   ├── diagramgroup.*        组合根:图元的屏幕容器,持有 id + Document 凭据
│   ├── diagramblock.*        块体画手(QGraphicsPathItem),按 type 照档案重建形状
│   ├── diagrampin.*          引脚(块的孩子,连线阶段实现)
│   └── diagramarrow.*        连线(引用两端块id+引脚号,不存坐标)
├── forms/ui/             .ui(只放静态结构,不放运行时对象)
└── main/                 入口与主窗口(Ribbon 页签 + 文档页签 + 停靠面板)
```

## 关键数据流

**创建**(先记后画):
```
用户拖拽 → scene 翻译 → document.createShape(type, rect)
        → (信号/对账) → scene 造 DiagramGroup+DiagramBlock → 屏幕出现
```

**移动**:拖动中 item 视觉先行,松手才 `moveShape(id, 新位置)` — 静止时数据恒为真相。

**未来连线**:Edge 也是 Shape(同一本册子),只存两端 `(块id, 引脚号)`,端点坐标现场由块的锚点计算 — 删块级联删线(宏打包,一次撤销)。

## 界面结构

```
Ribbon 页签(文件/编辑/插入/视图/帮助)= 功能分类,切换按钮页
文档页签(editorTabs)= 一个 tab 一份 Document(独立文件),QUndoGroup 统一撤销
图元库/属性面板 = MainWindow 级共享 Dock,内容跟随激活文档
```

## 里程碑

- [x] core 数据层(Shape/RectShape/Document 五件套)
- [x] DiagramScene 按 Document 批量建图元(单向对账)
- [x] MainWindow 接线:Document→Scene→View→页签(全链通车)
- [ ] 鼠标拖拽创建:图元库面板拖出/画布拖画生成图元
- [ ] 序列化:.draw 文件(zip 容器 + JSON + version)
- [ ] 主题 M1:ThemeManager + light/dark token
- [ ] 连线与引脚(Edge 引用块id+引脚号,删块级联删线)
- [ ] 撤销 M1(最后做):增/删/移/属性命令 + QUndoStack

## 构建

Qt Creator 打开 `MaraDraw/MaraDraw.pro`(Qt 6,MinGW 或 MSVC),构建运行。

规则备忘:改 .pro 后需手动执行 qmake;遍历 Qt 容器只读时用 `std::as_const` 或 `qDeleteAll`。
