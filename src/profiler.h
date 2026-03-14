/*
 * My-Async-Profiler
 * 核心控制器 - 严格对标 async-profiler/src/profiler.h
 *
 * 设计要点（从原版源码理解）：
 *   Q: 为什么 Profiler 是单例？
 *   A: 全局唯一实例，协调所有引擎和存储。
 *
 *   Q: 为什么用状态机？
 *   A: IDLE → RUNNING → STOPPING → IDLE，保证状态一致性。
 *
 *   Q: 为什么用分段锁（16 个 SpinLock）？
 *   A: 减少锁竞争，线程 ID 取模分配锁。
 *
 *   Q: 为什么预分配 CallTraceBuffer？
 *   A: 信号处理器中不能 malloc。
 */

#ifndef _PROFILER_H
#define _PROFILER_H

#include <map>
#include <string>
#include "arch.h"
#include "arguments.h"
#include "callTraceStorage.h"
#include "dictionary.h"
#include "engine.h"
#include "event.h"
#include "mutex.h"
#include "spinLock.h"
#include "vmEntry.h"


const int MAX_NATIVE_FRAMES = 128;
const int RESERVED_FRAMES   = 10;  // for synthetic frames
const int CONCURRENCY_LEVEL = 16;


union CallTraceBuffer {
    ASGCT_CallFrame _asgct_frames[1];
    jvmtiFrameInfo _jvmti_frames[1];
};


enum State {
    NEW,
    IDLE,
    RUNNING,
    TERMINATED
};

class Profiler {
  private:
    Mutex _state_lock;
    State _state;
    Dictionary _class_map;
    CallTraceStorage _call_trace_storage;
    Engine* _engine;
    int _event_mask;

    u64 _start_time;
    u64 _stop_time;

    u64 _total_samples;
    u64 _failures[ASGCT_FAILURE_TYPES];

    SpinLock _locks[CONCURRENCY_LEVEL];
    CallTraceBuffer* _calltrace_buffer[CONCURRENCY_LEVEL];
    int _max_stack_depth;
    CStack _cstack;
    bool _add_event_frame;
    bool _add_thread_frame;
    bool _add_sched_frame;
    bool _add_cpu_frame;

    u32 getLockIndex(int tid);
    int getNativeTrace(void* ucontext, ASGCT_CallFrame* frames, EventType event_type, int tid);
    int getJavaTraceAsync(void* ucontext, ASGCT_CallFrame* frames, int max_depth);
    Engine* selectEngine(const char* event_name);
    Engine* activeEngine();
    Error checkJvmCapabilities();

    void logEmptyOutput(Arguments& args, u64 printed_samples_count);

  public:
    Profiler();
    ~Profiler();

    static Profiler* instance();

    State state() { return _state; }
    Dictionary& classMap() { return _class_map; }
    CallTraceStorage& callTraceStorage() { return _call_trace_storage; }

    Error run(Arguments& args);
    Error stop();
    Error dump(Writer& out);

    void recordSample(void* ucontext, u64 counter, EventType event_type, int tid);

    u32 totalSamples() { return _total_samples; }
    u32 failures(int type) { return _failures[type]; }
};

#endif // _PROFILER_H
