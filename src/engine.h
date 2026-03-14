/*
 * My-Async-Profiler
 * 引擎抽象基类 - 对标 async-profiler/src/engine.h
 */

#ifndef _ENGINE_H
#define _ENGINE_H

#include "arguments.h"


// Engine 基类
// 不同的采样引擎（CPU/Alloc/Lock/WallClock）都继承此类
class Engine {
  protected:
    static volatile bool _enabled;  // 全局启用标志

    // 更新计数器（用于限流）
    // 返回 true 表示达到间隔，应该采样
    static bool updateCounter(volatile u64& counter, u64 value, u64 interval) {
        if (interval <= 1) {
            return true;
        }

        while (true) {
            u64 prev = counter;
            u64 next = prev + value;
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
    virtual ~Engine() {}

    // 引擎类型名
    virtual const char* type() {
        return "noop";
    }

    // 显示标题
    virtual const char* title() {
        return "Flame Graph";
    }

    // 单位（samples/total 等）
    virtual const char* units() {
        return "total";
    }

    // 启动引擎
    virtual Error start(Arguments& args) {
        return Error::OK;
    }

    // 停止引擎
    virtual void stop() {
    }

    // 启用/禁用事件
    void enableEvents(bool enabled) {
        _enabled = enabled;
    }
};


#endif // _ENGINE_H
