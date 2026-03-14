/*
 * My-Async-Profiler
 * 参数定义 - 对标 async-profiler/src/arguments.h
 */

#ifndef _ARGUMENTS_H
#define _ARGUMENTS_H

#include <stddef.h>


// 默认参数
const long DEFAULT_INTERVAL = 10000000;  // 10 ms (CPU 采样间隔)
const int DEFAULT_JSTACKDEPTH = 2048;    // 默认栈深度


// 事件类型名称
const char* const EVENT_CPU = "cpu";
const char* const EVENT_WALL = "wall";
const char* const EVENT_ITIMER = "itimer";


// 动作类型
enum Action {
    ACTION_NONE,
    ACTION_START,
    ACTION_STOP,
    ACTION_DUMP,
    ACTION_STATUS,
    ACTION_VERSION
};


// 计数器类型
enum Counter {
    COUNTER_SAMPLES,  // 采样次数
    COUNTER_TOTAL     // 总时间
};


// 栈回溯方式
enum CStack {
    CSTACK_DEFAULT,  // 默认（使用 perf_event 或 FP）
    CSTACK_NO,       // 不收集 Native 帧
    CSTACK_FP,       // 使用帧指针
    CSTACK_DWARF     // 使用 DWARF 调试信息
};


// 输出格式
enum Output {
    OUTPUT_NONE,
    OUTPUT_TEXT,
    OUTPUT_COLLAPSED,
    OUTPUT_FLAMEGRAPH,
    OUTPUT_JFR
};


// Error 类
class Error {
  private:
    const char* _message;

  public:
    static const Error OK;

    explicit Error(const char* message) : _message(message) {
    }

    explicit Error() : _message(NULL) {
    }

    bool isOK() const {
        return _message == NULL;
    }

    const char* message() const {
        return _message;
    }
};


// 参数结构体
struct Arguments {
    Action _action;
    const char* _event;
    long _interval;
    int _jstackdepth;
    CStack _cstack;
    Output _output;
    const char* _file;
    int _duration;

    Arguments() :
        _action(ACTION_NONE),
        _event(EVENT_CPU),
        _interval(DEFAULT_INTERVAL),
        _jstackdepth(DEFAULT_JSTACKDEPTH),
        _cstack(CSTACK_DEFAULT),
        _output(OUTPUT_FLAMEGRAPH),
        _file(NULL),
        _duration(0) {
    }

    Error parse(const char* args);
};


#endif // _ARGUMENTS_H
