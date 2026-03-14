/*
 * My-Async-Profiler
 * perf_event 引擎 - 严格对标 async-profiler/src/perfEvents.h
 *
 * 设计要点（从原版源码理解）：
 *   Q: 为什么用 perf_event？
 *   A: 内核直接采样，开销最小，精度最高。
 *
 *   Q: perf_event_open 的关键参数？
 *   A:
 *     - type: PERF_TYPE_HARDWARE/SOFTWARE/TRACEPOINT
 *     - config: 具体事件（CPU_CYCLES, INSTRUCTIONS）
 *     - sample_period: 采样周期
 *     - sample_type: 采样数据（IP, CALLCHAIN）
 *
 *   Q: 如何与内核通信？
 *   A: mmap() 环形缓冲区，内核写，用户读。
 *
 *   Q: 如何保证信号安全？
 *   A: 信号处理器只做最少的操作，调用 Profiler::recordSample。
 */

#ifndef _PERFEVENTS_H
#define _PERFEVENTS_H

#include "arch.h"
#include "cpuEngine.h"

#ifdef __linux__

class PerfEvent;
class PerfEventType;
class StackContext;

class PerfEvents : public CpuEngine {
  private:
    static int _max_events;
    static PerfEvent* _events;
    static PerfEventType* _event_type;
    static int _ioc_enable;
    static bool _alluser;
    static bool _kernel_stack;
    static bool _use_perf_mmap;
    static bool _record_cpu;
    static int _target_cpu;

    static u64 readCounter(siginfo_t* siginfo, void* ucontext);
    static void signalHandler(int signo, siginfo_t* siginfo, void* ucontext);
    static void signalHandlerJ9(int signo, siginfo_t* siginfo, void* ucontext);

    int createForThread(int tid);
    void destroyForThread(int tid);

  public:
    Error start(Arguments& args);
    void stop();

    const char* type() {
        return "perf_events";
    }

    const char* title();
    const char* units();

    static int walk(int tid, void* ucontext, const void** callchain, int max_depth, StackContext* java_ctx);
    static void resetBuffer(int tid);

    static bool supported();
    static const char* getEventName(int event_id);
};

#else

class StackContext;

class PerfEvents : public CpuEngine {
  public:
    Error start(Arguments& args) {
        return Error("PerfEvents are not supported on this platform");
    }

    static int walk(int tid, void* ucontext, const void** callchain, int max_depth, StackContext* java_ctx) {
        return 0;
    }

    static void resetBuffer(int tid) {
    }

    static bool supported() {
        return false;
    }

    static const char* getEventName(int event_id) {
        return NULL;
    }
};

#endif // __linux__

#endif // _PERFEVENTS_H
