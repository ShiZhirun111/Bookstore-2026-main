#include "AccountSystem.hpp"
int accountSystem::findAccount(std::string userID) {
    std::vector<int> v = accountIndex.find(userID);
    if (v.empty()) {
        return -1;
    } else {
        return v[0];
    }
}

bool accountSystem::createAccount(account acc) {
    if (findAccount(acc.userID) != -1) {
        return false;
    }
    accountIndex.insert(acc.userID, accountFile.write(acc));
    return true;
}

bool accountSystem::isLoggedIn(std::string userID) {
    for (int i = 0; i < loginStack.size(); ++i) {
        if (loginStack[i].userID == userID) {
            return true;
        }
    }
    return false;
}

int accountSystem::getPrivilege() {
    if (loginStack.empty()) {
        return 0;
    }
    return loginStack.back().privilege;
}

std::string accountSystem::getCurrentUser() {
    if (loginStack.empty()) {
        return "";
    }
    return loginStack.back().userID;
}

int accountSystem::getSelectedBook() {
    if (loginStack.empty()) {
        return -1;
    }
    return loginStack.back().selectedBook;
}

void accountSystem::setSelectedBook(int offset) {
    if (loginStack.empty()) {
        return;
    }
    loginStack.back().selectedBook = offset;
}

bool accountSystem::su(const std::string &userID) {
    int offset = findAccount(userID);
    if (offset == -1) {
        return false;
    }
    account temp;
    accountFile.read(temp, offset);
    if (getPrivilege() > temp.privilege) {
        loginInfo log;
        log.privilege = temp.privilege;
        log.userID = temp.userID;
        log.selectedBook = -1;
        loginStack.push_back(log);
        return true;
    }
    return false;
}

bool accountSystem::su(const std::string &userID, const std::string &password) {
    int offset = findAccount(userID);
    if (offset == -1) {
        return false;
    }
    account temp;
    accountFile.read(temp, offset);
    if (temp.password == password) {
        loginInfo log;
        log.privilege = temp.privilege;
        log.userID = temp.userID;
        log.selectedBook = -1;
        loginStack.push_back(log);
        return true;
    }
    return false;
}

bool accountSystem::logout() {
    if (loginStack.empty()) {
        return false;
    }
    loginStack.pop_back();
    return true;
}

bool accountSystem::registerUser(const std::string &userID, const std::string &password, std::string username) {
    account temp;
    std::strcpy(temp.password, password.c_str());
    std::strcpy(temp.userID, userID.c_str());
    std::strcpy(temp.username, username.c_str());
    temp.privilege = 1;
    return createAccount(temp);
}

bool accountSystem::addUser(const std::string &userID, const std::string &password, int privilege, std::string username) {
    if (getPrivilege() < 3 || getPrivilege() <= privilege) {
        return false;
    }
    account temp;
    std::strcpy(temp.password, password.c_str());
    std::strcpy(temp.userID, userID.c_str());
    std::strcpy(temp.username, username.c_str());
    temp.privilege = privilege;
    return createAccount(temp);
}

bool accountSystem::changePassword(const std::string &userID, const std::string &newPassword) {
    int offset = findAccount(userID);
    if (offset == -1) {
        return false;
    }
    account temp;
    accountFile.read(temp, offset);
    if (getPrivilege() == 7) {
        std::strcpy(temp.password, newPassword.c_str());
        accountFile.update(temp, offset);
        return true;
    }
    return false;
}

bool accountSystem::changePassword(const std::string &userID, const std::string &newPassword, std::string currentPassword) {
    if (getPrivilege() < 1) {
        return false;
    }
    int offset = findAccount(userID);
    if (offset == -1) {
        return false;
    }
    account temp;
    accountFile.read(temp, offset);
    if (temp.password == currentPassword) {
        std::strcpy(temp.password, newPassword.c_str());
        accountFile.update(temp, offset);
        return true;
    }
    return false;
}

bool accountSystem::deleteUser(const std::string &userID) {
    if (getPrivilege() != 7) {
        return false;
    }
    int offset = findAccount(userID);
    if (offset == -1) {
        return false;
    }
    if (isLoggedIn(userID)) {
        return false;
    }
    accountIndex.del(userID, offset);
    return true;
}
