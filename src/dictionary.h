/*
 * My-Async-Profiler
 * 字典实现 - 对标 async-profiler/src/dictionary.h
 * 
 * 追加式并发哈希表，用于方法名去重
 */

#ifndef _DICTIONARY_H
#define _DICTIONARY_H

#include <map>
#include <stddef.h>


// 哈希表参数
#define ROW_BITS        7
#define ROWS            (1 << ROW_BITS)  // 128 行
#define CELLS           3                // 每行 3 个单元格
#define TABLE_CAPACITY  (ROWS * CELLS)   // 每个表 384 个条目


// 前向声明
struct DictTable;


// 字典行
struct DictRow {
    char* keys[CELLS];      // 3 个 key 指针
    DictTable* next;        // 指向下一级表
};


// 字典表
struct DictTable {
    DictRow rows[ROWS];     // 128 行
    unsigned int base_index;

    // 计算索引
    unsigned int index(int row, int col) {
        return base_index + (col << ROW_BITS) + row;
    }
};


// 字典类：追加式并发哈希表
class Dictionary {
  private:
    DictTable* _table;              // 根表
    volatile unsigned int _base_index;  // 下一个表的 base_index

    // 清理表
    static void clear(DictTable* table);

    // 计算内存使用
    static size_t usedMemory(DictTable* table);

    // 字符串哈希
    static unsigned int hash(const char* key, size_t length);

    // 收集所有字符串
    static void collect(std::map<unsigned int, const char*>& map, DictTable* table);

  public:
    Dictionary();
    ~Dictionary();

    // 清空字典
    void clear();

    // 内存使用量
    size_t usedMemory();

    // 查找或插入字符串，返回索引
    unsigned int lookup(const char* key);
    unsigned int lookup(const char* key, size_t length);

    // 收集所有字符串到 map
    void collect(std::map<unsigned int, const char*>& map);
};


#endif // _DICTIONARY_H
