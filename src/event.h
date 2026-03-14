/*
 * My-Async-Profiler
 * 事件类型定义 - 对标 async-profiler/src/event.h
 */

#ifndef _EVENT_H
#define _EVENT_H

#include "arch.h"


// 事件类型枚举
// 注意：顺序重要，代码中有事件类型比较
enum EventType {
    PERF_SAMPLE,         // perf_event 采样
    EXECUTION_SAMPLE,    // 执行采样
    WALL_CLOCK_SAMPLE,   // 壁钟采样
    ALLOC_SAMPLE,        // 内存分配采样（简化版不支持）
    LOCK_SAMPLE,         // 锁竞争采样（简化版不支持）
};


// 线程状态
enum ThreadState {
    THREAD_UNKNOWN,
    THREAD_RUNNING,
    THREAD_BLOCKED,
    THREAD_WAITING,
};


// Event 基类
class Event {
};


// 执行事件（CPU 采样）
class ExecutionEvent : public Event {
  public:
    u64 _start_time;
    ThreadState _thread_state;

    ExecutionEvent(u64 start_time) : _start_time(start_time), _thread_state(THREAD_RUNNING) {}
};


#endif // _EVENT_H
