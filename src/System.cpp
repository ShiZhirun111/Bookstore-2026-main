#include "System.hpp"

bool bookstoreSystem::executeAccount(const command &cmd, operationRecord &record) {
    // 实现object的记录，只有logout的object来源不同
    if (cmd.type == commandType::logout) {
        std::strcpy(record.object, record.userID);
    } else {
        std::strcpy(record.object, cmd.args[0].c_str());
    }
    switch (cmd.type) {
    case commandType::su:
        if (cmd.args.size() == 1) {
            return accounts.su(cmd.args[0]);
        } else {
            return accounts.su(cmd.args[0], cmd.args[1]);
        }
    case commandType::logout:
        return accounts.logout();
    case commandType::register_:
        return accounts.registerUser(cmd.args[0], cmd.args[1], cmd.args[2]);
    case commandType::passwd:
        if (cmd.args.size() == 2) {
            return accounts.changePassword(cmd.args[0], cmd.args[1]);
        } else {
            return accounts.changePassword(cmd.args[0], cmd.args[1], cmd.args[2]);
        }
    case commandType::useradd:
        return accounts.addUser(cmd.args[0], cmd.args[1], std::stoi(cmd.args[2]), cmd.args[3]);
    case commandType::delete_:
        return accounts.deleteUser(cmd.args[0]);
    default:
        return false;
    }
}

bool bookstoreSystem::executeBook(const command &cmd, operationRecord &record) {
    int privilege = accounts.getPrivilege();
    switch (cmd.type) {
    case commandType::show: {
        if (privilege < 1) {
            return false;
        }
        books.show(cmd.options);
        if (cmd.options.empty()) {
            std::strcpy(record.object, "All books");
        } else {
            std::strcpy(record.object, cmd.options.begin()->second.c_str());
        }
        return true;
    }
    case commandType::select: {
        if (privilege < 3) {
            return false;
        }
        int offset = books.selectBook(cmd.args[0]);
        accounts.setSelectedBook(offset);
        std::strcpy(record.object, cmd.args[0].c_str());
        return true;
    }
    case commandType::modify: {
        if (privilege < 3) {
            return false;
        }
        int offset = accounts.getSelectedBook();
        std::strcpy(record.object, books.getISBN(offset).c_str());
        return books.modify(offset, cmd.options);
    }
    case commandType::import: {
        if (privilege < 3) {
            return false;
        }
        int offset = accounts.getSelectedBook();
        int quantity = std::stoi(cmd.args[0]);
        if (!books.importBooks(offset, quantity)) {
            return false;
        }
        financeRecord temp;
        std::string ISBN = books.getISBN(offset);
        std::strcpy(record.object, ISBN.c_str());
        std::strcpy(temp.ISBN, ISBN.c_str());
        std::string userID = accounts.getCurrentUser();
        std::strcpy(temp.userID, userID.c_str());
        temp.quantity = quantity;
        temp.isIncome = false;
        temp.amount = books.parseMoney(cmd.args[1]);
        record.financeID = logs.recordFinance(temp);
        return true;
    }
    case commandType::buy: {
        if (privilege < 1) {
            return false;
        }
        std::string ISBN = cmd.args[0];
        int quantity = std::stoi(cmd.args[1]);
        long long money = 0;
        if (!books.buy(ISBN, quantity, money)) {
            return false;
        }
        financeRecord temp;
        std::strcpy(record.object, ISBN.c_str());
        std::strcpy(temp.ISBN, ISBN.c_str());
        std::string userID = accounts.getCurrentUser();
        std::strcpy(temp.userID, userID.c_str());
        temp.quantity = quantity;
        temp.isIncome = true;
        temp.amount = money;
        record.financeID = logs.recordFinance(temp);
        logs.printMoney(money);
        std::cout << '\n';
        return true;
    }
    default:
        break;
    }
    return false;
}

bool bookstoreSystem::executeLog(const command &cmd, operationRecord &record) {
    int privilege = accounts.getPrivilege();
    if (privilege != 7) {
        return false;
    }
    switch (cmd.type) {
    case commandType::showFinance: {
        if (cmd.args.empty()) {
            std::strcpy(record.object, "All finance"); // 记录object
            logs.showFinance();
            return true;
        }
        std::strcpy(record.object, cmd.args[0].c_str()); // 记录object
        int cnt = std::stoi(cmd.args[0]);
        return logs.showFinance(cnt);
    }
    case commandType::reportFinance:
        logs.reportFinance();
        return true;
    case commandType::reportEmployee:
        logs.reportEmployee();
        return true;
    case commandType::log:
        logs.log();
        return true;
    default:
        return false;
    }
}

bool bookstoreSystem::execute(const std::string &line) {
    command cmd = parser_.parserLine(line);
    bool success = false;
    // 记录操作日志
    operationRecord record;
    if (accounts.getCurrentUser().empty()) {
        std::strcpy(record.userID, "Guest");
    } else
        std::strcpy(record.userID, accounts.getCurrentUser().c_str());
    record.privilege = accounts.getPrivilege();
    record.operation = cmd.type;
    switch (cmd.type) {
    case commandType::invalid:
        break;
    case commandType::empty:
        return true;
    case commandType::quit:
        return false;

    case commandType::su:
    case commandType::logout:
    case commandType::register_:
    case commandType::passwd:
    case commandType::useradd:
    case commandType::delete_:
        success = executeAccount(cmd, record);
        break;

    case commandType::show:
    case commandType::buy:
    case commandType::select:
    case commandType::modify:
    case commandType::import:
        success = executeBook(cmd, record);
        break;

    case commandType::showFinance:
    case commandType::log:
    case commandType::reportFinance:
    case commandType::reportEmployee:
        success = executeLog(cmd, record);
        break;
    }
    if (!success) {
        std::cout << "Invalid\n";
    } else {
        logs.recordOperation(record);
    }
    return true;
}
