/*
 * My-Async-Profiler
 * 基础架构定义 - 对标 async-profiler/src/arch.h
 * 
 * 只支持 Linux x86_64
 */

#ifndef _ARCH_H
#define _ARCH_H


// 分支预测提示
#ifndef likely
#  define likely(x)    (__builtin_expect(!!(x), 1))
#endif

#ifndef unlikely
#  define unlikely(x)  (__builtin_expect(!!(x), 0))
#endif


// 基础类型定义
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef signed long long s64;


// 原子操作
static inline u64 atomicInc(volatile u64& var, u64 increment = 1) {
    return __sync_fetch_and_add(&var, increment);
}

static inline int atomicInc(volatile u32& var, int increment = 1) {
    return __sync_fetch_and_add(&var, increment);
}

static inline int atomicInc(volatile int& var, int increment = 1) {
    return __sync_fetch_and_add(&var, increment);
}

// 内存屏障
static inline u64 loadAcquire(u64& var) {
    return __atomic_load_n(&var, __ATOMIC_ACQUIRE);
}

static inline void storeRelease(u64& var, u64 value) {
    __atomic_store_n(&var, value, __ATOMIC_RELEASE);
}


// x86_64 架构相关定义
#if defined(__x86_64__)

typedef unsigned char instruction_t;
const instruction_t BREAKPOINT = 0xcc;  // int3 指令
const int BREAKPOINT_OFFSET = 0;

const int SYSCALL_SIZE = 2;
const int FRAME_PC_SLOT = 1;     // 返回地址在 FP+8 的位置
const int PROBE_SP_LIMIT = 4;
const int PLT_HEADER_SIZE = 16;
const int PLT_ENTRY_SIZE = 16;
const int PERF_REG_PC = 8;       // PERF_REG_X86_IP

// CPU 暂停指令（降低功耗）
#define spinPause()       asm volatile("pause")

// 读内存屏障
#define rmb()             asm volatile("lfence" : : : "memory")

// 刷新指令缓存
#define flushCache(addr)  asm volatile("mfence; clflush (%0); mfence" : : "r" (addr) : "memory")

// 获取调用者信息
#define callerPC()        __builtin_return_address(0)
#define callerFP()        __builtin_frame_address(1)
#define callerSP()        ((void**)__builtin_frame_address(0) + 2)

#else

#error "Only x86_64 is supported"

#endif


#endif // _ARCH_H
