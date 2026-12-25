#pragma once
#include <algorithm>
#include <cstring>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

const int CAP = 300; // 一块最多存多少个block
const int INTMAX = 2147483647;
struct entry {
    char index[65]; // 索引：ISBN，作者等索引
    int val;
    bool operator<(const entry &t) const {
        int result = std::strcmp(index, t.index);
        if (result != 0)
            return (result < 0);
        else
            return val < t.val;
    }
};

struct block {
    int pre;         // 上一块的偏移，空指针为-1
    int next;        // 下一块的偏移，空指针为-1
    int size;        // 记录数量
    entry data[CAP]; // 块内的有序记录
};

class blockList {
  private:
    std::fstream file;
    std::string fileName;
    block readBlock(int p);              // 读取偏移为p的block
    void writeBlock(int p, block &temp); // 将block写入偏移为p的位置
    int newBlock();                      // 在结尾建立新的block，返回这个block的偏移
    void cut(int p);                     // 块满时执行cut，拆分为两个新块
  public:
    blockList(std::string fileName);
    void insert(std::string, int);
    void del(std::string index, int val);
    ~blockList() {
        file.close();
    };
    std::vector<int> find(std::string index);
    std::vector<int> showAll(); // show指令输出所有图书
};
