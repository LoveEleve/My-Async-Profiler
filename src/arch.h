/*
 * My-Async-Profiler
 * 架构定义 - 严格对标 async-profiler/src/arch.h
 *
 * 设计要点（从原版源码理解）：
 *   Q: 为什么需要这个文件？
 *   A: 提供跨平台的原子操作和内存屏障。
 *
 *   Q: 为什么用 GCC atomic builtins？
 *   A: 保证原子性和内存屏障，不依赖外部库。
 *
 *   Q: 为什么只支持 x86_64？
 *   A: 简化实现，其他平台原理相同。
 */

#ifndef _ARCH_H
#define _ARCH_H


#ifndef likely
#  define likely(x)    (__builtin_expect(!!(x), 1))
#endif

#ifndef unlikely
#  define unlikely(x)  (__builtin_expect(!!(x), 0))
#endif

#ifdef _LP64
#  define LP64_ONLY(code) code
#else // !_LP64
#  define LP64_ONLY(code)
#endif // _LP64


typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

static inline u64 atomicInc(volatile u64& var, u64 increment = 1) {
    return __sync_fetch_and_add(&var, increment);
}

static inline int atomicInc(volatile u32& var, int increment = 1) {
    return __sync_fetch_and_add(&var, increment);
}

static inline int atomicInc(volatile int& var, int increment = 1) {
    return __sync_fetch_and_add(&var, increment);
}

static inline u64 loadAcquire(u64& var) {
    return __atomic_load_n(&var, __ATOMIC_ACQUIRE);
}

static inline void storeRelease(u64& var, u64 value) {
    return __atomic_store_n(&var, value, __ATOMIC_RELEASE);
}


#if defined(__x86_64__) || defined(__i386__)

typedef unsigned char instruction_t;
const instruction_t BREAKPOINT = 0xcc;
const int BREAKPOINT_OFFSET = 0;

const int SYSCALL_SIZE = 2;
const int FRAME_PC_SLOT = 1;
const int PROBE_SP_LIMIT = 4;
const int PLT_HEADER_SIZE = 16;
const int PLT_ENTRY_SIZE = 16;
const int PERF_REG_PC = 8;  // PERF_REG_X86_IP

#define spinPause()       asm volatile("pause")
#define rmb()             asm volatile("lfence" : : : "memory")
#define flushCache(addr)  asm volatile("mfence; clflush (%0); mfence" : : "r" (addr) : "memory")

#define callerPC()        __builtin_return_address(0)
#define callerFP()        __builtin_frame_address(1)
#define callerSP()        ((void**)__builtin_frame_address(0) + 2)

#else

#error "Only x86_64 is supported"

#endif


#endif // _ARCH_H
