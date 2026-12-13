#include <iostream>
#include <string>
#include <unordered_map>

#include "../include/Dao/FileManager.h"
#include "../include/Service/BookManager.h"
#include "../include/Service/LogManager.h"
#include "../include/Service/UserManager.h"
#include "../include/Utils/Common.h"
#include "../include/Utils/Parser.h"
#include "../include/Utils/Tokens.h"

using namespace BOOKSTORE;
std::unordered_map<int, USER::status> status_is{
    {0, USER::visitor}, {1, USER::customer}, {3, USER::employee}, {7, USER::root}};
int main() {
  if (USER::find_user("root").priviledgeis() == USER::nonentity) {
    USER::add_user("root", "sjtu", USER::root, "root");
  }
  USER::UserManager UM;
  BOOK::BookManager BM(&UM);
  LOG::LogManager LM(&UM);
  std::string line;
  while (std::getline(std::cin, line)) {
    TokenStream TS(line);
    ParsedLine p = Parse(TS);
    if (p.type == EMPTY || p.type == NONE) continue;
    // the error message has been printed in Parser
    else if (p.type == EXIT || p.type == QUIT)
      break;
    bool valid;
    switch (p.type) {
        // User
      case SU: {
        char uid[31];
        s_tochar(31, uid, p.args[0]);
        if (p.args.size() == 1) {
          valid = UM.login_(uid, false);
        }
        else {
          char pwd[31];
          s_tochar(31, pwd, p.args[1]);
          valid = UM.login_(uid, true, pwd);
        }
        break;
      }
      case LOGOUT: {
        valid = UM.logout_();
        break;
      }
      case REGISTER: {
        char args[3][31];
        for (int i = 0; i < 3; i++) {
          s_tochar(31, args[i], p.args[i]);
        }
        valid = UM.register_(args[0], args[1], args[2]);
        break;
      }
      case PASSWD: {
        if (p.args.size() == 2) {
          char args[2][31];
          for (int i = 0; i < 2; i++) {
            s_tochar(31, args[i], p.args[i]);
          }
          valid = UM.changepwd_(args[0], args[1], false);
        }
        else {
          char args[3][31];
          for (int i = 0; i < 3; i++) {
            s_tochar(31, args[i], p.args[i]);
          }
          valid = UM.changepwd_(args[0], args[2], true, args[1]);
        }
        break;
      }
      case USERADD: {
        char uid[31], pwd[31], uname[31];
        s_tochar(31, uid, p.args[0]);
        s_tochar(31, pwd, p.args[1]);
        s_tochar(31, uname, p.args[3]);
        valid = UM.adduser_(uid, pwd, status_is[std::stoi(p.args[2])], uname);
        break;
      }
      case DELETE: {
        char uid[31];
        s_tochar(31, uid, p.args[0]);
        valid = UM.delete_(uid);
        break;
      }
        // Book
      case SHOW: {
        bool no_args = true;
        for (int i = 0; i < 4; i++) {
          std::string ss = p.optional_arg[i];
          if (!ss.empty()) {
            no_args = false;
            if (i == 0) {
              char sc[21];
              s_tochar(21, sc, ss);
              valid = BM.search(i + 1, sc);
            }
            else {
              char sc[61];
              s_tochar(61, sc, ss);
              valid = BM.search(i + 1, sc);
            }
          }
        }
        if (no_args) valid = BM.search(0);
        break;
      }
      case BUY: {
        char isbn[21];
        s_tochar(21, isbn, p.args[0]);
        valid = BM.buy(isbn, std::stoi(p.args[1]));
        break;
      }
      case SELECT: {
        char isbn[21];
        s_tochar(21, isbn, p.args[0]);
        valid = BM.select(isbn);
        break;
      }
      case MODIFY: {
        valid = true;
        char isbn[21];
        if (!p.optional_arg[0].empty()) {
          s_tochar(21, isbn, p.optional_arg[0]);
          if (!BM.modify(0, isbn)) {
            valid = false;
            break;
          }
        }
        char args[61];
        for (int i = 1; i < 5; i++) {
          if (!p.optional_arg[i].empty()) {
            s_tochar(61, args, p.optional_arg[i]);
            if (!BM.modify(i, args)) {
              valid = false;
              break;
            }
          }
        }
        break;
      }
      case IMPORT: {
        long long cost;
        float_to_ll(p.args[1], cost);
        valid = BM.import(std::stoi(p.args[0]), cost);
        break;
      }
      // Log
      case SHOW_FINANCE: {
        if (p.args.empty()) {
          valid = LM.show_finance(-1);
        }
        else {
          valid = LM.show_finance(std::stoi(p.args[0]));
        }
        break;
      }
      case BOOKSTORE::TokenType::LOG: {
        valid = LM.report_log();
        break;
      }
      case REPORT_FINANCE: {
        valid = LM.report_finance();
        break;
      }
      case REPORT_EMPLOYEE: {
        valid = LM.report_employee();
        break;
      }
      default:
        valid = true;
        break;
    }
    if (!valid) {
      ErrorMessage();
    }
  }
}