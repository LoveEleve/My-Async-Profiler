/*
 * My-Async-Profiler
 * 自旋锁实现 - 对标 async-profiler/src/spinLock.h
 * 
 * 为什么需要 SpinLock？
 *   - 信号处理器中不能使用普通 Mutex（会阻塞）
 *   - SpinLock 使用 CAS 忙等待，不会阻塞
 *   - GCC atomic builtins 保证内存屏障
 */

#ifndef _SPINLOCK_H
#define _SPINLOCK_H

#include "arch.h"


// 不能在信号处理器中使用普通互斥锁
// 这个锁基于 CAS 忙等待实现
class SpinLock {
  private:
    // 锁状态：
    //   0  - 未锁定
    //   1  - 独占锁
    //  <0  - 共享锁（多个读者）
    volatile int _lock;

  public:
    SpinLock(int initial_state = 0) : _lock(initial_state) {
    }

    void reset() {
        _lock = 0;
    }

    // 尝试获取独占锁（非阻塞）
    bool tryLock() {
        return __sync_bool_compare_and_swap(&_lock, 0, 1);
    }

    // 获取独占锁（阻塞，自旋等待）
    void lock() {
        while (!tryLock()) {
            spinPause();  // 降低 CPU 功耗
        }
    }

    // 释放独占锁
    void unlock() {
        __sync_fetch_and_sub(&_lock, 1);
    }

    // 尝试获取共享锁（非阻塞）
    bool tryLockShared() {
        int value;
        while ((value = _lock) <= 0) {
            if (__sync_bool_compare_and_swap(&_lock, value, value - 1)) {
                return true;
            }
        }
        return false;
    }

    // 获取共享锁（阻塞，自旋等待）
    void lockShared() {
        int value;
        while ((value = _lock) > 0 || !__sync_bool_compare_and_swap(&_lock, value, value - 1)) {
            spinPause();
        }
    }

    // 释放共享锁
    void unlockShared() {
        __sync_fetch_and_add(&_lock, 1);
    }
};


#endif // _SPINLOCK_H
