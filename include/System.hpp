#pragma once

#include "AccountSystem.hpp"
#include "BookSystem.hpp"
#include "LogSystem.hpp"
#include "Parser.hpp"

#include <string>

class bookstoreSystem {
  private:
    parser parser_;
    accountSystem accounts;
    bookSystem books;
    logSystem logs;

    bool executeAccount(const command &cmd, operationRecord &record);
    bool executeBook(const command &cmd, operationRecord &record);
    bool executeLog(const command &cmd, operationRecord &record);

  public:
    bool execute(const std::string &line);
};