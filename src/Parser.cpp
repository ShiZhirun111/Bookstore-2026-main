#include "Parser.hpp"
#include <set>
#include <sstream>
std::vector<std::string> parser::tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::istringstream str(line);
    std::string word;
    while (str >> word) {
        tokens.push_back(word);
    }
    return tokens;
}
commandType parser::mathCommand(const std::string &str) {
    static const std::map<std::string, commandType> table = {
        // 基础指令
        {"quit", commandType::quit},
        {"exit", commandType::quit},

        // 账户系统
        {"su", commandType::su},
        {"logout", commandType::logout},
        {"register", commandType::register_},
        {"passwd", commandType::passwd},
        {"useradd", commandType::useradd},
        {"delete", commandType::delete_},

        // 图书系统
        {"show", commandType::show},
        {"buy", commandType::buy},
        {"select", commandType::select},
        {"modify", commandType::modify},
        {"import", commandType::import},

        // 日志系统
        {"log", commandType::log},
        {"show finance", commandType::showFinance},
        {"report finance", commandType::reportFinance},
        {"report employee", commandType::reportEmployee}};
    if (table.count(str)) {
        return table.at(str);
    } else {
        return commandType::invalid;
    }
}
std::pair<optionType, std::string> parser::mathOption(const std::string &str) {
    static const std::map<std::string, optionType> table = {
        {"-ISBN", optionType::ISBN},
        {"-name", optionType::name},
        {"-author", optionType::author},
        {"-keyword", optionType::keyword},
        {"-price", optionType::price}};
    auto pos = str.find('=');
    if (pos == std::string::npos || pos == str.size() - 1) {
        return {optionType::invalid, ""};
    }
    auto it = table.find(str.substr(0, pos));
    if (it == table.end()) {
        return {optionType::invalid, ""};
    }
    const auto type = it->second;
    std::string value = str.substr(pos + 1);
    switch (type) {
    case optionType::ISBN:
        if (!isValidText(value, 20, true)) {
            return {optionType::invalid, ""};
        }
        break;
    case optionType::price:
        if (!isValidMoney(value, true)) {
            return {optionType::invalid, ""};
        }
        break;
    case optionType::name:
    case optionType::author:
    case optionType::keyword:
        if (value.size() <= 2 || value.front() != '"' || value.back() != '"') {
            return {optionType::invalid, ""};
        }
        value = value.substr(1, value.size() - 2);
        if (type == optionType::keyword) {
            if (!isValidKeyword(value)) {
                return {optionType::invalid, ""};
            }
        } else if (!isValidText(value, 60, false)) {
            return {optionType::invalid, ""};
        }
        break;
    default:
        return {optionType::invalid, ""};
    }
    return {type, value};
}
// 整行输入检查
bool parser::isValidLine(const std::string &line) {
    for (std::size_t i = 0; i < line.size(); ++i) {
        // getline may leave a trailing CR on Windows input.
        if (line[i] == '\r' && i + 1 == line.size()) {
            continue;
        }
        if (line[i] < 32 || line[i] > 126) {
            return false;
        }
    }
    return true;
}
//用户ID和密码检查
bool parser::isValidID(const std::string &str) {
    if (str.empty() || str.size() > 30) {
        return false;
    } else {
        for (std::size_t i = 0; i < str.size(); ++i) {
            if (!((str[i] >= 'a' && str[i] <= 'z') || (str[i] >= 'A' && str[i] <= 'Z') || (str[i] >= '0' && str[i] <= '9') || str[i] == '_')) {
                return false;
            }
        }
        return true;
    }
}
// 较为通用的文本检查，包括用户名、ISBN、书名、作者、关键词
bool parser::isValidText(const std::string &str, int maxLength, bool allowQuote) {
    if (str.empty()) {
        return false;
    }
    if (maxLength < 0 || str.size() > static_cast<std::size_t>(maxLength)) {
        return false;
    }
    for (std::size_t i = 0; i < str.size(); ++i) {
        if (str[i] < 33 || str[i] > 126) {
            return false;
        }
        if (!allowQuote && str[i] == '"') {
            return false;
        }
    }
    return true;
}
// ueradd指令中权限检查
bool parser::isValidPrivilege(const std::string &str) {
    if (str == "1" || str == "3") {
        return true;
    } else {
        return false;
    }
}
// 数量的整数检查，包括书本数量、进货数量、交易的笔数
bool parser::isValidInteger(const std::string &str, bool allowZero) {
    long long num = 0;
    if (str.empty() || str.size() > 10) {
        return false;
    }
    for (std::size_t i = 0; i < str.size(); ++i) {
        if (str[i] >= '0' && str[i] <= '9') {
            num = num * 10 + str[i] - '0';
        } else {
            return false;
        }
    }
    if (num > 2147483647) {
        return false;
    }
    if (num == 0 && !allowZero) {
        return false;
    }
    return true;
}
// 金额检查
bool parser::isValidMoney(const std::string &str, bool allowZero) {  // show finance 0 是合法指令，需要allowZero
    enum class state {
        start,
        integer,
        dot,
        decimal1,
        decimal2
    };
    state stat = state::start;
    if (str.empty() || str.size() > 13) {
        return false;
    }
    bool isZero = 1;
    for (std::size_t i = 0; i < str.size(); ++i) {
        char s = str[i];
        if (!((s >= '0' && s <= '9') || s == '.')) {
            return false;
        }
        if (s > '0' && s <= '9') {
            isZero = 0;
            switch (stat) {
            case state::start:
            case state::integer:
                stat = state::integer;
                break;
            case state::dot:
                stat = state::decimal1;
                break;
            case state::decimal1:
                stat = state::decimal2;
                break;
            case state::decimal2:
                return false;
            }
        }
        if (s == '0') {
            switch (stat) {
            case state::start:
            case state::integer:
                stat = state::integer;
                break;
            case state::dot:
                stat = state::decimal1;
                break;
            case state::decimal1:
                stat = state::decimal2;
                break;
            case state::decimal2:
                return false;
            }
        }
        if (s == '.') {
            switch (stat) {
            case state::start:
                return false;
            case state::integer:
                stat = state::dot;
                break;
            case state::dot:
            case state::decimal1:
            case state::decimal2:
                return false;
            }
        }
    }
    const bool complete = stat == state::integer || stat == state::decimal1 || stat == state::decimal2;
    return complete && (allowZero || !isZero);
}
// keyword检查
bool parser::isValidKeyword(const std::string &str) {
    if (!isValidText(str, 60, false)) {
        return false;
    }
    std::stringstream strstream(str);
    if (str.back() == '|') {  // 排查末尾的|
        return false;
    }
    std::string keyword;
    std::set<std::string> allKeyword;
    while (std::getline(strstream, keyword, '|')) {  // getline实现按|切分
        if (keyword.size() == 0) {
            return false;
        }
        if (!allKeyword.insert(keyword).second) {
            return false;
        }
    }
    return true;
}

command parser::parserLine(const std::string &line) {
    command result;
    if (!isValidLine(line)) {
        return result;
    }
    auto tokens = tokenize(line);
    if (tokens.empty()) {
        result.type = commandType::empty;
        return result;
    }
    const auto &first = tokens[0];
    if (first == "show") {
        if (tokens.size() == 1) {
            result.type = commandType::show;
            return result;
        } else if (tokens.size() == 2) {
            if (tokens[1] == "finance") {
                result.type = commandType::showFinance;
                return result;
            } else {
                auto temp = mathOption(tokens[1]);
                if (temp.first == optionType::invalid || temp.first == optionType::price) {
                    return result;
                } else {
                    std::string str = temp.second;
                    auto pos = str.find('|');
                    if (pos != std::string::npos && temp.first == optionType::keyword) {
                        return result;
                    }
                    result.options.insert(temp);
                    result.type = commandType::show;
                    return result;
                }
            }
        } else if (tokens.size() == 3) {
            if (tokens[1] == "finance" && isValidInteger(tokens[2], true)) {
                result.args.push_back(tokens[2]);
                result.type = commandType::showFinance;
            }
            return result;
        } else {
            return result;
        }
    } else if (first == "report") {
        if (tokens.size() != 2)
            return result;
        else {
            std::string str = tokens[0] + ' ' + tokens[1];
            result.type = mathCommand(str);
            return result;
        }
    }
    commandType type = mathCommand(first);
    const auto argCount = tokens.size() - 1;
    switch (type) {
    case commandType::invalid:
        return result;
    case commandType::modify:
        if (tokens.size() == 1) {
            return result;
        }
        for (std::size_t i = 1; i < tokens.size(); ++i) {
            auto temp = mathOption(tokens[i]);
            if (temp.first == optionType::invalid || !result.options.insert(temp).second) {
                return {};
            }
        }
        result.type = type;
        return result;
    case commandType::quit:
    case commandType::logout:
    case commandType::log:
        if (argCount != 0) {
            return result;
        }
        break;
    case commandType::delete_:
        if (argCount != 1 || !isValidID(tokens[1])) {
            return result;
        }
        break;
    case commandType::select:
        if (argCount != 1 || !isValidText(tokens[1], 20, true)) {
            return result;
        }
        break;
    case commandType::buy:
        if (argCount != 2 || !isValidText(tokens[1], 20, true) ||
            !isValidInteger(tokens[2], false)) {
            return result;
        }
        break;
    case commandType::import:
        if (argCount != 2 || !isValidInteger(tokens[1], false) ||
            !isValidMoney(tokens[2], false)) {
            return result;
        }
        break;
    case commandType::register_:
        if (argCount != 3 || !isValidID(tokens[1]) || !isValidID(tokens[2]) ||
            !isValidText(tokens[3], 30, true)) {
            return result;
        }
        break;
    case commandType::useradd:
        if (argCount != 4 || !isValidID(tokens[1]) || !isValidID(tokens[2]) ||
            !isValidPrivilege(tokens[3]) || !isValidText(tokens[4], 30, true)) {
            return result;
        }
        break;
    case commandType::su:
    case commandType::passwd:
        if (type == commandType::su && argCount != 1 && argCount != 2) {
            return result;
        }
        if (type == commandType::passwd && argCount != 2 && argCount != 3) {
            return result;
        }
        for (std::size_t i = 1; i < tokens.size(); ++i) {
            if (!isValidID(tokens[i])) {
                return result;
            }
        }
        break;
    default:
        return result;
    }
    result.type = type;
    result.args.assign(tokens.begin() + 1, tokens.end());
    return result;
}
