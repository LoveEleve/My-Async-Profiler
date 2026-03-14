/*
 * My-Async-Profiler
 * 事件定义 - 严格对标 async-profiler/src/event.h
 *
 * 设计要点（从原版源码理解）：
 *   Q: 为什么需要 EventType 枚举？
 *   A: 区分不同类型的采样事件（CPU、内存、锁等）。
 *
 *   Q: 为什么顺序重要？
 *   A: 代码中有事件类型比较，顺序改变会影响逻辑。
 *
 *   Q: 为什么需要 Event 基类？
 *   A: 统一事件接口，方便扩展。
 */

#ifndef _EVENT_H
#define _EVENT_H

#include <stdint.h>
#include "arch.h"


// 线程状态（简化版，原版在 os.h 中）
enum ThreadState {
    THREAD_UNKNOWN,
    THREAD_RUNNING,
    THREAD_BLOCKED,
    THREAD_WAITING,
};


// The order is important: look for event_type comparison
enum EventType {
    PERF_SAMPLE,
    EXECUTION_SAMPLE,
    WALL_CLOCK_SAMPLE,
    NATIVE_LOCK_SAMPLE,
    MALLOC_SAMPLE,
    INSTRUMENTED_METHOD,
    METHOD_TRACE,
    ALLOC_SAMPLE,
    ALLOC_OUTSIDE_TLAB,
    LIVE_OBJECT,
    LOCK_SAMPLE,
    PARK_SAMPLE,
    PROFILING_WINDOW,
    USER_EVENT,
};

class Event {
};

class EventWithClassId : public Event {
  public:
    u32 _class_id;
};

class ExecutionEvent : public Event {
  public:
    u64 _start_time;
    ThreadState _thread_state;

    ExecutionEvent(u64 start_time) : _start_time(start_time), _thread_state(THREAD_UNKNOWN) {}
};

class MethodTraceEvent : public Event {
  public:
    u64 _start_time;
    u64 _duration;

    MethodTraceEvent(u64 start_time, u64 duration) : _start_time(start_time), _duration(duration) {}
};

class WallClockEvent : public Event {
  public:
    u64 _start_time;
    u64 _time_span;
    ThreadState _thread_state;
    u32 _samples;
};

class AllocEvent : public EventWithClassId {
  public:
    u64 _start_time;
    u64 _total_size;
    u64 _instance_size;
};

class LockEvent : public EventWithClassId {
  public:
    u64 _start_time;
    u64 _end_time;
    uintptr_t _address;
    long long _timeout;
};

#endif // _EVENT_H
