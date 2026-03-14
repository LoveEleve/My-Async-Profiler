# 版本管理策略

> 学习项目的版本管理：每个提交记录一个学习问题

---

## 一、为什么需要版本管理？

### 对于学习项目

| 好处 | 说明 |
|------|------|
| **记录学习路径** | 每个提交对应解决一个问题 |
| **实验自由** | 可以创建分支尝试不同实现 |
| **进度可视化** | 通过提交历史看到学习进度 |
| **回溯能力** | 卡住时可以回到上一个工作版本 |

---

## 二、提交规范

### 2.1 提交格式

```
[阶段] Q: 问题 → A: 答案

问题链：
Q1: 问题 1
A1: 答案 1

Q2: 问题 2
A2: 答案 2

设计要点：
- 要点 1
- 要点 2

文件：
- file1.h: 说明
- file2.cpp: 说明
```

### 2.2 提交示例

```
[基础] Q: 如何在信号处理器中安全加锁？ → A: SpinLock

问题链：
Q1: 采样时需要保护共享数据，如何加锁？
A1: 普通 Mutex 可以，但在信号处理器中可能死锁

Q2: 为什么信号处理器不能阻塞？
A2: 线程被中断时可能已持有锁，再次获取会死锁

Q3: 如何实现不阻塞的锁？
A3: SpinLock - CAS 忙等待

设计要点：
- tryLock() 不阻塞，立即返回
- spinPause() 降低 CPU 功耗
- 支持共享锁模式（读写锁）

文件：
- arch.h: 基础类型、原子操作、内存屏障
- spinLock.h: 非阻塞自旋锁
```

---

## 三、分支策略

### 3.1 主分支

```
main          # 稳定的学习进度
├── v1-basic  # 基础框架完成
├── v2-engine # 引擎实现完成
└── v3-output # 输出功能完成
```

### 3.2 特性分支

```
feature/perf_event    # 尝试 perf_event 实现
feature/dwarf         # 尝试 DWARF 回溯
feature/flamegraph    # 尝试火焰图生成
```

---

## 四、标签策略

### 4.1 里程碑标签

| 标签 | 说明 |
|------|------|
| `v0.1-spinlock` | SpinLock 实现 |
| `v0.2-perf` | perf_event 引擎 |
| `v0.3-stack` | 栈回溯 |
| `v0.4-storage` | 存储层 |
| `v0.5-output` | 输出层 |
| `v1.0-complete` | 完整实现 |

---

## 五、学习过程中的典型场景

### 5.1 尝试新方法

```bash
# 创建特性分支
git checkout -b feature/尝试DWARF解析

# 实现、测试...

# 如果失败了
git checkout main
git branch -D feature/尝试DWARF解析

# 如果成功了
git merge feature/尝试DWARF解析
```

### 5.2 回到某个学习阶段

```bash
# 查看历史
git log --oneline

# 回到某个阶段
git checkout v0.3-stack

# 或者重置到某个阶段
git reset --hard v0.3-stack
```

### 5.3 查看学习进度

```bash
# 查看提交历史
git log --oneline --graph

# 查看某个问题的解决过程
git show <commit>
```

---

## 六、最佳实践

### 6.1 提交频率

- 每解决一个问题，立即提交
- 不要积累太多修改

### 6.2 提交粒度

- 一个提交 = 一个问题的完整解决方案
- 不要把多个问题混在一个提交里

### 6.3 提交信息

- 用问题链记录思考过程
- 说明设计要点和权衡

---

## 七、示例：完整的学习路径

```
commit 1: [基础] Q: 如何在信号处理器中安全加锁？ → A: SpinLock
commit 2: [基础] Q: 如何定时中断线程？ → A: perf_event
commit 3: [核心] Q: 如何获取 Java 栈？ → A: ASGCT
commit 4: [核心] Q: 如何回溯 Native 栈？ → A: Frame Pointer
commit 5: [核心] Q: 如何存储样本？ → A: 哈希去重
commit 6: [输出] Q: 如何生成火焰图？ → A: SVG
```
