#pragma once

#include "MemoryRiver.hpp"
#include "Parser.hpp"

#include <cstring>
#include <string>

struct financeRecord {
    char ISBN[21] = {};
    char userID[31] = {};
    int quantity = 0;
    bool isIncome = false;
    long long amount = 0;       // 本次交易金额
    long long totalIncome = 0;  // 累计收入
    long long totalExpense = 0; // 累计支出
};
struct operationRecord { // 记录用户的操作
    char userID[31] = {};
    int privilege = 0;
    commandType operation = commandType::invalid;
    char object[65] = {};// 被操作的对象，可以是用户ID，也可以是ISBN，查询条件。
    int financeID = 0; // 交易编号，只有buy和import才有
};

class logSystem {
  private:
    MemoryRiver<financeRecord> financeFile;
    MemoryRiver<operationRecord> operationFile;
    int financeCnt = 0;
    int operationCnt = 0;

    financeRecord getFinance(int id);
    operationRecord getOperation(int id);
    std::string commandToString(commandType type);
    std::string moneyToString(long long money);
    void printOperation(int id, const operationRecord &record);
    void printFinance(int id, const financeRecord &record);

  public:
    logSystem() : financeFile("financeFile.dat"), operationFile("operationFile.dat") {
        financeFile.get_info(financeCnt, 1);
        operationFile.get_info(operationCnt, 1);
    }
    void printMoney(long long money);
    int recordFinance(financeRecord record);      // 添加交易，返回交易编号
    void recordOperation(operationRecord record); // 添加操作日志
    void showFinance();                           // 查询全部交易记录
    bool showFinance(int cnt);                    // 查询最近cnt笔交易记录

    void reportFinance();  // 生成财务报告
    void reportEmployee(); // 生成员工报告
    void log();            // 输出系统日志
};