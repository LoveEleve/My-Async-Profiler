/*
 * My-Async-Profiler
 * 字典 - 严格对标 async-profiler/src/dictionary.h
 *
 * 设计要点（从原版源码理解）：
 *   Q: 为什么用多级数组而不是链表？
 *   A: 减少指针跟随，提高缓存命中率。
 *
 *   Q: 为什么 ROW_BITS=7, CELLS=3？
 *   A: 每行 128 个槽位，3 列，总容量 384，平衡内存和性能。
 *
 *   Q: 为什么是追加式（append-only）？
 *   A: 并发插入时不需要加锁，只能追加不能删除。
 */

#ifndef _DICTIONARY_H
#define _DICTIONARY_H

#include <map>
#include <stddef.h>


#define ROW_BITS        7
#define ROWS            (1 << ROW_BITS)
#define CELLS           3
#define TABLE_CAPACITY  (ROWS * CELLS)


struct DictTable;

struct DictRow {
    char* keys[CELLS];
    DictTable* next;
};

struct DictTable {
    DictRow rows[ROWS];
    unsigned int base_index;

    unsigned int index(int row, int col) {
        return base_index + (col << ROW_BITS) + row;
    }
};

// Append-only concurrent hash table based on multi-level arrays
class Dictionary {
  private:
    DictTable* _table;
    volatile unsigned int _base_index;

    static void clear(DictTable* table);
    static size_t usedMemory(DictTable* table);

    static unsigned int hash(const char* key, size_t length);

    static void collect(std::map<unsigned int, const char*>& map, DictTable* table);

  public:
    Dictionary();
    ~Dictionary();

    void clear();
    size_t usedMemory();

    unsigned int lookup(const char* key);
    unsigned int lookup(const char* key, size_t length);

    void collect(std::map<unsigned int, const char*>& map);
};

#endif // _DICTIONARY_H
