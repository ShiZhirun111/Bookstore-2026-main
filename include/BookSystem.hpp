#pragma once
#include "AccountSystem.hpp"
#include "BlockList.hpp"
#include "MemoryRiver.hpp"
#include "Parser.hpp"
#include <cstring>
#include <map>
#include <string>
#include <vector>

struct book {
    char ISBN[21] = "";
    char name[61] = "";
    char author[61] = "";
    char keyword[61] = "";
    long long price = 0; // 单位：分
    long long stock = 0; // 库存，单位本
};

class bookSystem {
  private:
    MemoryRiver<book> bookFile;
    blockList ISBNIndex;
    blockList nameIndex;
    blockList authorIndex;
    blockList keywordIndex;
    // 私有辅助函数
    int findBook(const std::string &ISBN);
    std::vector<std::string> splitKeywords(const std::string &keywords); // 切分图书关键词
    void printBook(book b);

  public:
    bookSystem() : bookFile("bookFile.dat"), ISBNIndex("ISBNIndex.dat"), nameIndex("nameIndex.dat"), authorIndex("authorIndex.dat"), keywordIndex("keywordIndex.dat") {}
    long long parseMoney(std::string money); // 将保存金额的字符串转为以分为单位的金额
    std::string getISBN(int offset);
    int selectBook(const std::string &ISBN);
    bool modify(int offset, const std::map<optionType, std::string> &options);
    void show(const std::map<optionType, std::string> &options);
    bool buy(std::string ISBN, int quantity, long long &money);  // money使用引用传参，返回本次购买的消耗金额给system
    bool importBooks(int offset, int quantity);
};