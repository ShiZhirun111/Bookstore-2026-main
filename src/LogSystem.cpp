#include "LogSystem.hpp"

financeRecord logSystem::getFinance(int id) {
    financeRecord temp;
    if (id == 0) {
        return temp;
    }
    int offset = 2 * sizeof(int) + (id - 1) * sizeof(financeRecord);
    financeFile.read(temp, offset);
    return temp;
}

operationRecord logSystem::getOperation(int id) {
    return {};
}

void logSystem::printMoney(long long money) {
    long long integer = money / 100;
    long long decimal = money % 100;
    std::cout << integer << '.';
    if (decimal < 10) {
        std::cout << 0 << decimal;
    } else {
        std::cout << decimal;
    }
}

int logSystem::recordFinance(financeRecord record) {
    financeRecord lastRecord = getFinance(financeCnt);
    record.totalIncome = lastRecord.totalIncome;
    record.totalExpense = lastRecord.totalExpense;
    if (record.isIncome) {
        record.totalIncome += record.amount;
    } else {
        record.totalExpense += record.amount;
    }
    financeFile.write(record);
    financeCnt++;
    financeFile.write_info(financeCnt, 1);
    return financeCnt;
}

void logSystem::recordOperation(operationRecord record) {}

void logSystem::showFinance() {
    auto temp = getFinance(financeCnt);
    std::cout << "+ ";
    printMoney(temp.totalIncome);
    std::cout << " - ";
    printMoney(temp.totalExpense);
    std::cout << '\n';
}

bool logSystem::showFinance(int cnt) {
    if (cnt > financeCnt) {
        return false;
    }
    if (cnt == 0) {
        std::cout << '\n';
        return true;
    }
    auto lastRecord = getFinance(financeCnt);
    auto preRecord = getFinance(financeCnt - cnt);

    std::cout << "+ ";
    printMoney(lastRecord.totalIncome - preRecord.totalIncome);
    std::cout << " - ";
    printMoney(lastRecord.totalExpense - preRecord.totalExpense);
    std::cout << '\n';
    return true;
}

void logSystem::reportFinance() {}

void logSystem::reportEmployee() {}

void logSystem::log() {}
