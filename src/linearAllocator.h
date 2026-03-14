/*
 * My-Async-Profiler
 * 线性分配器 - 严格对标 async-profiler/src/linearAllocator.h
 *
 * 设计要点（从原版源码理解）：
 *   Q: 为什么需要线性分配器？
 *   A: 信号处理器中不能 malloc，需要预分配内存池。
 *
 *   Q: 为什么用 Chunk 链表？
 *   A: 动态扩展，用完一个 Chunk 再分配下一个。
 *
 *   Q: 为什么不释放单个对象？
 *   A: 只能整体 clear()，简化实现，避免碎片。
 */

#ifndef _LINEARALLOCATOR_H
#define _LINEARALLOCATOR_H

#include <stddef.h>


struct Chunk {
    Chunk* prev;
    volatile size_t offs;
    // To avoid false sharing
    char _padding[56];
};

class LinearAllocator {
  private:
    size_t _chunk_size;
    Chunk* _tail;
    Chunk* _reserve;

    Chunk* allocateChunk(Chunk* current);
    void freeChunk(Chunk* current);
    void reserveChunk(Chunk* current);
    Chunk* getNextChunk(Chunk* current);

  public:
    LinearAllocator(size_t chunk_size);
    ~LinearAllocator();

    void clear();
    size_t usedMemory();

    void* alloc(size_t size);
};

#endif // _LINEARALLOCATOR_H
