/*
 * My-Async-Profiler
 * 参数定义 - 严格对标 async-profiler/src/arguments.h
 *
 * 设计要点（从原版源码理解）：
 *   Q: 为什么用 SHORT_ENUM 宏？
 *   A: 减少枚举占用内存（编译器属性）。
 *
 *   Q: 为什么需要 Error 类？
 *   A: 统一错误处理，支持 NULL 表示成功。
 *
 *   Q: 为什么 Arguments 是结构体而不是类？
 *   A: 主要是数据容器，不需要封装。
 */

#ifndef _ARGUMENTS_H
#define _ARGUMENTS_H

#include <stddef.h>


const long DEFAULT_INTERVAL = 10000000;      // 10 ms
const long DEFAULT_ALLOC_INTERVAL = 524287;  // 512 KiB
const long DEFAULT_LOCK_INTERVAL = 10000;    // 10 us
const long DEFAULT_PROC_INTERVAL = 30;       // 30 seconds
const int DEFAULT_JSTACKDEPTH = 2048;

const char* const EVENT_CPU        = "cpu";
const char* const EVENT_ALLOC      = "alloc";
const char* const EVENT_NATIVEMEM  = "nativemem";
const char* const EVENT_LOCK       = "lock";
const char* const EVENT_NATIVELOCK = "nativelock";
const char* const EVENT_WALL       = "wall";
const char* const EVENT_CTIMER     = "ctimer";
const char* const EVENT_ITIMER     = "itimer";

#define SHORT_ENUM __attribute__((__packed__))

enum SHORT_ENUM Action {
    ACTION_NONE,
    ACTION_START,
    ACTION_RESUME,
    ACTION_STOP,
    ACTION_DUMP,
    ACTION_CHECK,
    ACTION_STATUS,
    ACTION_METRICS,
    ACTION_LIST,
    ACTION_VERSION
};

enum SHORT_ENUM Counter {
    COUNTER_SAMPLES,
    COUNTER_TOTAL
};

enum Style {
    STYLE_SIMPLE       = 0x1,
    STYLE_DOTTED       = 0x2,
    STYLE_NORMALIZE    = 0x4,
    STYLE_SIGNATURES   = 0x8,
    STYLE_ANNOTATE     = 0x10,
    STYLE_LIB_NAMES    = 0x20,
    STYLE_NO_SEMICOLON = 0x40
};

// Whenever enum changes, update SETTING_CSTACK in FlightRecorder
enum SHORT_ENUM CStack {
    CSTACK_DEFAULT,  // use perf_event_open stack if available or Frame Pointer links otherwise
    CSTACK_NO,       // do not collect native frames
    CSTACK_FP,       // walk stack using Frame Pointer links
    CSTACK_DWARF,    // use DWARF unwinding info from .eh_frame section
    CSTACK_LBR,      // Last Branch Record hardware capability
    CSTACK_VM        // unwind using HotSpot VMStructs
};

enum SHORT_ENUM Clock {
    CLK_DEFAULT,
    CLK_TSC,
    CLK_MONOTONIC
};

enum SHORT_ENUM Output {
    OUTPUT_NONE,
    OUTPUT_TEXT,
    OUTPUT_SVG,  // obsolete
    OUTPUT_COLLAPSED,
    OUTPUT_FLAMEGRAPH,
    OUTPUT_TREE,
    OUTPUT_JFR,
    OUTPUT_OTLP
};

class Error {
  private:
    const char* _message;

  public:
    static const Error OK;

    explicit Error(const char* message) : _message(message) {
    }

    Error() : _message(NULL) {
    }

    operator bool() const {
        return _message != NULL;
    }

    const char* message() const {
        return _message;
    }
};


// 简化版 Arguments（原版有很多字段）
struct Arguments {
    Action _action;
    Counter _counter;
    const char* _event;
    int _timeout;
    long _interval;
    int _jstackdepth;
    CStack _cstack;
    Clock _clock;
    Output _output;
    const char* _file;

    Arguments() :
        _action(ACTION_NONE),
        _counter(COUNTER_SAMPLES),
        _event(NULL),
        _timeout(0),
        _interval(0),
        _jstackdepth(DEFAULT_JSTACKDEPTH),
        _cstack(CSTACK_DEFAULT),
        _clock(CLK_DEFAULT),
        _output(OUTPUT_FLAMEGRAPH),
        _file(NULL) {
    }

    Error parse(const char* args);
};


#endif // _ARGUMENTS_H
