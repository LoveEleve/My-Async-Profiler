/*
 * My-Async-Profiler
 * 互斥锁封装 - 对标 async-profiler/src/mutex.h
 */

#ifndef _MUTEX_H
#define _MUTEX_H

#include <pthread.h>
#include "arch.h"


// 普通 Mutex（不能在信号处理器中使用）
class Mutex {
  protected:
    pthread_mutex_t _mutex;

  public:
    Mutex() {
        pthread_mutex_init(&_mutex, NULL);
    }

    ~Mutex() {
        pthread_mutex_destroy(&_mutex);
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


// 带条件变量的 Mutex（用于等待/通知）
class WaitableMutex : public Mutex {
  protected:
    pthread_cond_t _cond;

  public:
    WaitableMutex() : Mutex() {
        pthread_cond_init(&_cond, NULL);
    }

    ~WaitableMutex() {
        pthread_cond_destroy(&_cond);
    }

    // 等待直到指定时间（wall_time 是微秒）
    bool waitUntil(u64 wall_time) {
        struct timespec ts;
        ts.tv_sec = wall_time / 1000000;
        ts.tv_nsec = (wall_time % 1000000) * 1000;
        return pthread_cond_timedwait(&_cond, &_mutex, &ts) == 0;
    }

    void notify() {
        pthread_cond_signal(&_cond);
    }
};


// RAII 自动锁管理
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
