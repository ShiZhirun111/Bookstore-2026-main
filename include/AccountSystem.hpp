#pragma once
#include "BlockList.hpp"
#include "MemoryRiver.hpp"
#include <cstring>
#include <string>
#include <vector>
struct account {
    char userID[31] = {};
    char password[31] = {};
    char username[31] = {};
    int privilege = 0;
    account() {}
    account(const std::string &userID_, const std::string &password_, const std::string &username_, int privilege_) {
        std::strcpy(userID, userID_.c_str());
        std::strcpy(password, password_.c_str());
        std::strcpy(username, username_.c_str());
        privilege = privilege_;
    }
};

struct loginInfo {         // 登录状态
    std::string userID;    // 当前登录的用户名
    int privilege;         // 当前用户权限
    int selectedBook = -1; // 当前选中的图书在文件中的偏移量
};

class accountSystem {
  private:
    MemoryRiver<account> accountFile;    // 存储完整的账户
    blockList accountIndex;              // 保存UserID对应的文件偏移量
    std::vector<loginInfo> loginStack;   // 登录栈
    int findAccount(std::string userID); // 查询账户文件偏移位置
    bool createAccount(account acc);     // 创建新账户
    bool isLoggedIn(std::string userID); // 判断账户是否在登录栈中
  public:
    accountSystem() : accountFile("accounts.dat"), accountIndex("accountIndex.dat") {
        if (findAccount("root") != -1) {
            return;
        }
        account root = {"root", "sjtu", "root", 7};
        createAccount(root);
    }
    //获取栈顶的用户信息
    int getPrivilege();
    std::string getCurrentUser();
    int getSelectedBook();
    void setSelectedBook(int offset);

    bool su(const std::string &userID);
    bool su(const std::string &userID, const std::string &password);
    bool logout();
    bool registerUser(const std::string &userID, const std::string &password, std::string username);
    bool addUser(const std::string &userID, const std::string &password, int privilege, std::string username);
    bool changePassword(const std::string &userID, const std::string &newPassword);
    bool changePassword(const std::string &userID, const std::string &newPassword, std::string currentPassword);
    bool deleteUser(const std::string &userID);
};
