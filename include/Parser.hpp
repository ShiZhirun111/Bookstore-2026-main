#pragma once
#include <iostream>
#include <map>
#include <string>
#include <vector>
enum class commandType {
    // error
    invalid,
    empty,
    // 基础指令
    quit,
    // 账户系统
    su,
    logout,
    register_,
    passwd,
    useradd,
    delete_,
    // 图书系统
    show,
    buy,
    select,
    modify,
    import,
    // 日志系统
    showFinance,
    log,
    reportFinance,
    reportEmployee
};

enum class optionType {
    ISBN,
    name,
    author,
    keyword,
    price,
    invalid
};

class command {
  private:
  public:
    commandType type = commandType::invalid;
    std::vector<std::string> args;
    std::map<optionType, std::string> options;
};
class parser {
  private:
  	commandType mathCommand(const std::string &);
    std::pair<optionType, std::string> mathOption(const std::string &);

    //参数检查
    bool isValidLine(const std::string &);
    bool isValidID(const std::string &);
    bool isValidText(const std::string &, int, bool);
    bool isValidPrivilege(const std::string &);
    bool isValidInteger(const std::string &, bool);
    bool isValidMoney(const std::string &, bool);
    bool isValidKeyword(const std::string &);
  public:
    std::vector<std::string> tokenize(const std::string &);
    command parserLine(const std::string &);
};