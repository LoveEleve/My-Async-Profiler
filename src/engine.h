/*
 * My-Async-Profiler
 * 引擎抽象 - 严格对标 async-profiler/src/engine.h
 *
 * 设计要点（从原版源码理解）：
 *   Q: 为什么 Engine 是基类？
 *   A: CPU/Alloc/Lock 等引擎都继承此类，实现多态。
 *
 *   Q: 为什么 _enabled 是 static volatile？
 *   A: 全局唯一，所有引擎共享；volatile 保证可见性。
 *
 *   Q: 为什么 updateCounter 用 CAS？
 *   A: 原子更新计数器，实现限流。
 */

#ifndef _ENGINE_H
#define _ENGINE_H

#include "arguments.h"


class Engine {
  protected:
    static volatile bool _enabled;

    static bool updateCounter(volatile unsigned long long& counter, unsigned long long value, unsigned long long interval) {
        if (interval <= 1) {
            return true;
        }

        while (true) {
            unsigned long long prev = counter;
            unsigned long long next = prev + value;
            if (next < interval) {
                if (__sync_bool_compare_and_swap(&counter, prev, next)) {
                    return false;
                }
            } else {
                if (__sync_bool_compare_and_swap(&counter, prev, next % interval)) {
                    return true;
                }
            }
        }
    }

  public:
    virtual const char* type() {
        return "noop";
    }

    virtual const char* title() {
        return "Flame Graph";
    }

    virtual const char* units() {
        return "total";
    }

    virtual Error start(Arguments& args);
    virtual void stop();

    void enableEvents(bool enabled) {
        _enabled = enabled;
    }
};

#endif // _ENGINE_H
