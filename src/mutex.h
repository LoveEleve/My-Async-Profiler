/*
 * My-Async-Profiler
 * 互斥锁 - 严格对标 async-profiler/src/mutex.h
 *
 * 设计要点（从原版源码理解）：
 *   Q: 为什么需要 Mutex？
 *   A: SpinLock 适合短临界区，Mutex 适合长临界区。
 *
 *   Q: 为什么用 pthread_mutex_t？
 *   A: Linux 原生支持，高效可靠。
 *
 *   Q: 为什么需要 WaitableMutex？
 *   A: 支持等待/通知模式，用于定时器线程。
 */

#ifndef _MUTEX_H
#define _MUTEX_H

#include <pthread.h>
#include "arch.h"


class Mutex {
  protected:
    pthread_mutex_t _mutex;

  public:
    Mutex() {
        pthread_mutex_init(&_mutex, NULL);
    }

    bool tryLock() {
        return pthread_mutex_trylock(&_mutex) == 0;
    }

    void lock() {
        pthread_mutex_lock(&_mutex);
    }

    void unlock() {
        pthread_mutex_unlock(&_mutex);
    }
};

class WaitableMutex : public Mutex {
  protected:
    pthread_cond_t _cond;

  public:
    WaitableMutex() : Mutex() {
        pthread_cond_init(&_cond, NULL);
    }

    bool waitUntil(u64 wall_time);
    void notify() {
        pthread_cond_signal(&_cond);
    }
};

class MutexLocker {
  private:
    Mutex* _mutex;

  public:
    MutexLocker(Mutex& mutex) : _mutex(&mutex) {
        _mutex->lock();
    }

    ~MutexLocker() {
        _mutex->unlock();
    }
};

#endif // _MUTEX_H
