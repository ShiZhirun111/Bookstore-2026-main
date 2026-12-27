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

    bool executeAccount(const command &cmd);
    bool executeBook(const command &cmd);
    bool executeLog(const command &cmd);

  public:
    bool execute(const std::string &line);
};