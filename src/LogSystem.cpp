#include "LogSystem.hpp"
#include <iomanip>
#include <map>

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
    operationRecord temp;
    if (id == 0) {
        return temp;
    }
    int offset = 2 * sizeof(int) + (id - 1) * sizeof(operationRecord);
    operationFile.read(temp, offset);
    return temp;
}

std::string logSystem::commandToString(commandType type) {
    static const std::map<commandType, std::string> table = {
        {commandType::invalid, "invalid"},
        {commandType::empty, ""},
        {commandType::quit, "quit"},

        {commandType::su, "su"},
        {commandType::logout, "logout"},
        {commandType::register_, "register"},
        {commandType::passwd, "passwd"},
        {commandType::useradd, "useradd"},
        {commandType::delete_, "delete"},

        {commandType::show, "show"},
        {commandType::buy, "buy"},
        {commandType::select, "select"},
        {commandType::modify, "modify"},
        {commandType::import, "import"},

        {commandType::showFinance, "show finance"},
        {commandType::log, "log"},
        {commandType::reportFinance, "report finance"},
        {commandType::reportEmployee, "report employee"}};
    return table.at(type);
}

void logSystem::printOperation(int id, const operationRecord &record) {
    std::cout << std::left
              << std::setw(12) << id
              << std::setw(32) << record.userID
              << std::setw(12) << record.privilege
              << std::setw(18) << commandToString(record.operation)
              << std::setw(65) << record.object
              << record.financeID << '\n';
}

std::string logSystem::moneyToString(long long money) {
    long long integer = money / 100;
    long long decimal = money % 100;
    std::string result = std::to_string(integer) + ".";
    if (decimal < 10) {
        result += "0";
    }
    return result + std::to_string(decimal);
}

void logSystem::printFinance(int id, const financeRecord &record) {
    std::cout << std::left
              << std::setw(12) << id
              << std::setw(32) << record.userID
              << std::setw(22) << record.ISBN
              << std::setw(12) << record.quantity
              << std::setw(10) << (record.isIncome ? "Income" : "Expense")
              << std::right
              << std::setw(22) << moneyToString(record.amount)
              << std::setw(22) << moneyToString(record.totalIncome)
              << std::setw(22) << moneyToString(record.totalExpense) << '\n';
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

void logSystem::recordOperation(operationRecord record) {
    operationFile.write(record);
    operationCnt++;
    operationFile.write_info(operationCnt, 1);
}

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

void logSystem::reportFinance() {
    std::cout << "Finance Report" << '\n';
    std::cout << std::left
              << std::setw(12) << "ID"
              << std::setw(32) << "UserID"
              << std::setw(22) << "ISBN"
              << std::setw(12) << "Quantity"
              << std::setw(10) << "Type"
              << std::right
              << std::setw(22) << "Amount"
              << std::setw(22) << "TotalIncome"
              << std::setw(22) << "TotalExpense" << '\n';
    for (int i = 1; i <= financeCnt; ++i) { // 交易编号从1开始
        printFinance(i, getFinance(i));
    }
}

void logSystem::reportEmployee() {
    std::cout << "Employee Report" << '\n';
    std::cout << std::left
              << std::setw(12) << "ID"
              << std::setw(32) << "UserID"
              << std::setw(12) << "Privilege"
              << std::setw(18) << "Operation"
              << std::setw(65) << "Object"
              << "FinanceID" << '\n';
    for (int i = 1; i <= operationCnt; ++i) { // 操作编号从1开始
        auto temp = getOperation(i);
        if (temp.privilege == 3) {
            printOperation(i, temp);
        }
    }
}

void logSystem::log() {
    std::cout << "Operation Log" << '\n';
    std::cout << std::left
              << std::setw(12) << "ID"
              << std::setw(32) << "UserID"
              << std::setw(12) << "Privilege"
              << std::setw(18) << "Operation"
              << std::setw(65) << "Object"
              << "FinanceID" << '\n';
    for (int i = 1; i <= operationCnt; ++i) { // 操作编号从1开始
        printOperation(i, getOperation(i));
    }
    std::cout << '\n';
    reportFinance();
}