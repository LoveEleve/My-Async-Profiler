/*
 * My-Async-Profiler
 * JVM 接口 - 严格对标 async-profiler/src/vmEntry.h
 *
 * 设计要点（从原版源码理解）：
 *   Q: 为什么需要 vmEntry.h？
 *   A: 封装 JVM 接口，提供 AsyncGetCallTrace 等功能。
 *
 *   Q: 什么是 AsyncGetCallTrace (ASGCT)？
 *   A: JVM 内部接口，可在信号处理器中异步获取 Java 调用栈。
 *
 *   Q: 为什么有 ASGCT_Failure？
 *   A: ASGCT 可能失败（GC、Deopt 等），需要处理各种错误。
 *
 *   Q: BCI 是什么？
 *   A: Bytecode Index，字节码偏移量，用于定位代码位置。
 */

#ifndef _VMENTRY_H
#define _VMENTRY_H

#include <jvmti.h>
#include "arch.h"


enum FrameTypeId {
    FRAME_INTERPRETED  = 0,
    FRAME_JIT_COMPILED = 1,
    FRAME_INLINED      = 2,
    FRAME_NATIVE       = 3,
    FRAME_CPP          = 4,
    FRAME_KERNEL       = 5,
    FRAME_C1_COMPILED  = 6,
};

class FrameType {
  public:
    static inline int encode(int type, int bci) {
        return (1 << 24) | (type << 25) | (bci & 0xffffff);
    }

    static inline FrameTypeId decode(int bci) {
        return (bci >> 24) > 0 ? (FrameTypeId)(bci >> 25) : FRAME_JIT_COMPILED;
    }
};


// Denotes ASGCT_CallFrame where method_id has special meaning (not jmethodID)
enum ASGCT_CallFrameType {
    BCI_NATIVE_FRAME        = -10,  // native function name (char*)
    BCI_ALLOC               = -11,  // name of the allocated class
    BCI_ALLOC_OUTSIDE_TLAB  = -12,  // name of the class allocated outside TLAB
    BCI_LIVE_OBJECT         = -13,  // name of the allocated class
    BCI_LOCK                = -14,  // class name of the locked object
    BCI_PARK                = -15,  // class name of the park() blocker
    BCI_THREAD_ID           = -16,  // method_id designates a thread
    BCI_ADDRESS             = -17,  // method_id is a PC address
    BCI_ERROR               = -18,  // method_id is an error string
    BCI_CPU                 = -19,  // method_id is the cpu the sample was taken on
};

// See hotspot/src/share/vm/prims/forte.cpp
enum ASGCT_Failure {
    ticks_no_Java_frame         =  0,
    ticks_no_class_load         = -1,
    ticks_GC_active             = -2,
    ticks_unknown_not_Java      = -3,
    ticks_not_walkable_not_Java = -4,
    ticks_unknown_Java          = -5,
    ticks_not_walkable_Java     = -6,
    ticks_unknown_state         = -7,
    ticks_thread_exit           = -8,
    ticks_deopt                 = -9,
    ticks_safepoint             = -10,
    ticks_skipped               = -11,
    ASGCT_FAILURE_TYPES         = 12
};

typedef struct {
    jint bci;
    LP64_ONLY(jint padding;)
    jmethodID method_id;
} ASGCT_CallFrame;

typedef struct {
    JNIEnv* env;
    jint num_frames;
    ASGCT_CallFrame* frames;
} ASGCT_CallTrace;

typedef void (*AsyncGetCallTrace)(ASGCT_CallTrace*, jint, void*);

typedef jlong (*JVM_MemoryFunc)();

typedef jint (*GetCreatedJavaVMs)(JavaVM**, jsize, jsize*);


class VM {
  private:
    static VM* _instance;

    JavaVM* _jvm;
    jvmtiEnv* _jvmti;
    AsyncGetCallTrace _asyncGetCallTrace;
    JVM_MemoryFunc _totalMemory;
    JVM_MemoryFunc _freeMemory;
    GetCreatedJavaVMs _getCreatedJavaVMs;

    bool _hasJVMTI;
    bool _hasGetStackTrace;

    VM();

  public:
    static VM* instance();

    bool hasJVMTI() { return _hasJVMTI; }
    bool hasGetStackTrace() { return _hasGetStackTrace; }

    AsyncGetCallTrace asyncGetCallTrace() { return _asyncGetCallTrace; }

    jlong totalMemory();
    jlong freeMemory();

    static void init(JavaVM* jvm);
};


#endif // _VMENTRY_H
