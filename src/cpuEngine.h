/*
 * My-Async-Profiler
 * CPU 引擎基类 - 严格对标 async-profiler/src/cpuEngine.h
 *
 * 设计要点（从原版源码理解）：
 *   Q: 为什么需要 CpuEngine？
 *   A: CPU 采样有多种实现（perf_event, itimer, ctimer），提取共同逻辑。
 *
 *   Q: 为什么有 pthread_entry hook？
 *   A: 自动为新线程创建采样事件，无需手动注册。
 *
 *   Q: signalHandler 为什么是静态？
 *   A: 信号处理器必须是全局函数或静态方法。
 */

#ifndef _CPUENGINE_H
#define _CPUENGINE_H

#include <signal.h>
#include "engine.h"


// Base class for CPU sampling engines: PerfEvents, CTimer, ITimer
class CpuEngine : public Engine {
  protected:
    static void** _pthread_entry;
    static CpuEngine* _current;

    static long _interval;
    static CStack _cstack;
    static int _signal;
    static bool _count_overrun;

    static void signalHandler(int signo, siginfo_t* siginfo, void* ucontext);

    static bool setupThreadHook();

    void enableThreadHook();
    void disableThreadHook();

    bool isResourceLimit(int err);

    int createForAllThreads();

    virtual int createForThread(int tid) { return -1; }
    virtual void destroyForThread(int tid) {}

  public:
    const char* title() {
        return "CPU profile";
    }

    const char* units() {
        return "ns";
    }

    static void onThreadStart();
    static void onThreadEnd();
};

#endif // _CPUENGINE_H
