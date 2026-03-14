# My-Async-Profiler 开发大纲

> 一个完整的规划：做什么、什么时候做、做到什么程度

---

## 一、项目目标

### 1.1 我要做什么？

**手写一个简化版的 async-profiler，能够：**
- 对 Java 应用进行 CPU 采样
- 获取完整的 Java + Native 调用栈
- 生成火焰图（SVG）
- 开销 < 5%，可在线上运行

### 1.2 不做什么？

- ❌ 不实现内存分配采样（AllocTracer）
- ❌ 不实现锁竞争采样（LockTracer）
- ❌ 不支持 macOS / Windows（只支持 Linux x86_64）
- ❌ 不实现 JFR 输出（只输出火焰图）

### 1.3 学到什么？

通过这个项目，深入理解：
- perf_event 采样机制
- 信号处理器的限制和安全编程
- 栈回溯原理（Java + Native）
- 无锁数据结构和并发编程

---

## 二、开发阶段

### 阶段 0：环境准备（1 天）

**目标**：搭建开发环境，跑通原版 async-profiler

**任务**：
1. 编译原版 async-profiler
2. 对一个简单 Java 程序采样
3. 生成火焰图，确认能跑通
4. 创建自己的项目骨架

**产出**：
- 项目目录结构
- Makefile
- 一个简单的测试程序

---

### 阶段 1：最简单的采样器（2 天）

**目标**：能采样，能看到调用栈，就算成功

**任务**：
1. **Day 1：定时中断**
   - 用 `setitimer` 设置定时器（每秒 99 次中断）
   - 注册 `SIGPROF` 信号处理器
   - 在信号处理器中打印当前 PC 地址
   
2. **Day 2：获取调用栈**
   - 用 Frame Pointer 回溯 Native 栈
   - 打印函数地址（暂时不解析符号）

**产出**：
- 一个能运行的采样器
- 输出一堆地址（虽然看不懂）

**验收标准**：
- 运行 10 秒
- 打印出几千个地址
- 确认地址都是代码段内的合法地址

---

### 阶段 2：JVM 集成（3 天）

**目标**：能看到 Java 方法名

**任务**：
1. **Day 3：连接到 JVM**
   - 学习 JVMTI 基础
   - 实现 Agent_OnLoad / Agent_OnAttach
   - 获取 `AsyncGetCallTrace` 函数指针

2. **Day 4：获取 Java 栈**
   - 在信号处理器中调用 `AsyncGetCallTrace`
   - 获取方法 ID 和 BCI
   - 用 JVMTI 解析方法名

3. **Day 5：混合栈回溯**
   - ASGCT 失败时，降级到 Native 栈回溯
   - 处理边界情况（GC、Deopt）

**产出**：
- 能打印 Java 方法名
- 能打印 Native 函数名

**验收标准**：
- 对一个简单 Java 程序采样
- 输出中能看到 `main`、`Thread.run` 等方法名

---

### 阶段 3：存储和去重（2 天）

**目标**：高效存储大量样本

**任务**：
1. **Day 6：实现存储层**
   - 设计数据结构：调用栈如何存储
   - 实现哈希表去重
   - 实现字符串池（方法名去重）

2. **Day 7：并发安全**
   - 实现 SpinLock
   - 用分段锁保护存储
   - 处理信号安全问题（不能 malloc）

**产出**：
- 高效的存储层
- 能处理几万个样本

**验收标准**：
- 采样 60 秒，存储几千个唯一调用栈
- 内存占用 < 100 MB

---

### 阶段 4：火焰图输出（2 天）

**目标**：生成可查看的火焰图

**任务**：
1. **Day 8：构建火焰图树**
   - 从存储层读取数据
   - 构建调用树
   - 计算每个节点的采样数

2. **Day 9：生成 SVG**
   - 学习火焰图 SVG 格式
   - 生成简单的 SVG
   - 添加交互（点击放大）

**产出**：
- SVG 火焰图
- 能在浏览器中打开

**验收标准**：
- 对一个 CPU 密集的 Java 程序采样
- 生成的火焰图能看到热点方法

---

### 阶段 5：优化和完善（2 天）

**目标**：提升性能和可用性

**任务**：
1. **Day 10：性能优化**
   - 用 `perf_event` 替代 `setitimer`
   - 减少信号处理器执行时间
   - 优化内存分配

2. **Day 11：完善功能**
   - 添加命令行参数解析
   - 添加信号处理（Ctrl+C 优雅退出）
   - 添加错误处理

**产出**：
- 完整可用的采样器
- 文档

**验收标准**：
- 能对真实 Java 应用采样
- 开销 < 5%
- 生成的火焰图正确

---

## 三、里程碑

| 里程碑 | 时间 | 目标 | 验收 |
|--------|------|------|------|
| M0 | Day 1 | 环境搭建完成 | 能运行原版 |
| M1 | Day 3 | 最简采样器 | 能打印地址 |
| M2 | Day 6 | JVM 集成 | 能打印方法名 |
| M3 | Day 8 | 存储完成 | 能存储样本 |
| M4 | Day 10 | 火焰图 | 能看火焰图 |
| M5 | Day 12 | 完成 | 可用 |

---

## 四、每个阶段需要研究的问题

### 阶段 0 的问题
- Q: async-profiler 怎么编译？
- Q: 怎么对一个 Java 进程采样？
- Q: 火焰图怎么看？

### 阶段 1 的问题
- Q: `setitimer` 怎么用？
- Q: 信号处理器怎么注册？
- Q: 如何从 `ucontext` 获取寄存器？
- Q: 如何用帧指针回溯栈？

### 阶段 2 的问题
- Q: JVMTI 是什么？怎么用？
- Q: `AsyncGetCallTrace` 怎么调用？
- Q: 如何解析方法 ID 到方法名？
- Q: ASGCT 失败了怎么办？

### 阶段 3 的问题
- Q: 如何高效存储大量调用栈？
- Q: 如何在信号处理器中安全地加锁？
- Q: 如何避免 `malloc`？

### 阶段 4 的问题
- Q: 火焰图的数据结构是什么？
- Q: 如何生成 SVG？
- Q: 如何添加交互？

### 阶段 5 的问题
- Q: `perf_event` 比 `setitimer` 好在哪？
- Q: 如何降低开销？

---

## 五、最终目标

完成后，我有一个：

```
my-async-profiler
├── src/
│   ├── main.cpp           # 入口
│   ├── profiler.cpp       # 核心控制器
│   ├── perfEvents.cpp     # perf_event 引擎
│   ├── stackWalker.cpp    # 栈回溯
│   ├── storage.cpp        # 存储
│   └── flameGraph.cpp     # 火焰图
├── test/
│   └── TestTarget.java    # 测试程序
├── Makefile
└── README.md
```

能做的事：
```bash
# 编译
make

# 运行测试
java TestTarget &

# 采样 30 秒
./my-profiler -d 30 -f flamegraph.svg <pid>

# 查看火焰图
open flamegraph.svg
```

---

## 六、风险和应对

| 风险 | 可能性 | 影响 | 应对 |
|------|--------|------|------|
| ASGCT 不稳定 | 中 | 无法获取 Java 栈 | 降级到 Native 栈 |
| 信号处理器死锁 | 高 | 程序崩溃 | 仔细设计锁，避免 malloc |
| 性能开销大 | 中 | 无法在生产使用 | 优化关键路径 |
| DWARF 复杂 | 高 | 栈回溯失败 | 只支持有帧指针的代码 |

---

## 七、参考资料

### 必读
- [perf_event 文档](https://man7.org/linux/man-pages/man2/perf_event_open.2.html)
- [JVMTI 文档](https://docs.oracle.com/javase/8/docs/platform/jvmti/jvmti.html)
- [AsyncGetCallTrace 源码](https://github.com/openjdk/jdk/blob/master/src/hotspot/share/prims/forte.cpp)

### 可选
- 《深入理解 Linux 内核》
- 《Java 虚拟机规范》
- async-profiler 源码

---

**准备好了吗？从阶段 0 开始！**
