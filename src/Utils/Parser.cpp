#include "../../include/Utils/Parser.h"

#include <cstddef>
#include <string>
#include <unordered_map>
#include <vector>
namespace BOOKSTORE {

bool is_UID_or_PWD(const std::string& s, ParsedLine& p) {
  if (s.empty()) return false;
  if (s.size() > 30) return false;
  for (int i = 0; i < (int)s.size(); i++) {
    if ((s[i] >= '0' && s[i] <= '9') || (s[i] >= 'a' && s[i] <= 'z') ||
        (s[i] >= 'A' && s[i] <= 'Z') || s[i] == '_') {
      continue;
    }
    return false;
  }
  p.args.push_back(s);
  return true;
}
bool is_Uname(const std::string& s, ParsedLine& p) {
  if (s.empty()) return false;
  if (s.size() > 30) return false;
  for (int i = 0; i < (int)s.size(); i++) {
    if (s[i] >= 0x20 && s[i] <= 0x7E) {
      continue;
    }
    return false;
  }
  p.args.push_back(s);
  return true;
}
bool is_ISBN_tmp(const std::string& s) {
  if (s.empty()) return false;
  if (s.size() > 20) return false;
  for (int i = 0; i < (int)s.size(); i++) {
    if (s[i] >= 0x20 && s[i] <= 0x7E) {
      continue;
    }
    return false;
  }
  return true;
}
bool is_ISBN(const std::string& s, ParsedLine& p) {
  if (s.empty()) return false;
  if (!is_ISBN_tmp(s)) return false;
  p.args.push_back(s);
  return true;
}
bool has(const std::vector<std::string>& v, const std::string& s) {
  for (auto x : v) {
    if (x == s) return true;
  }
  return false;
}
bool is_valid_keyword(const std::string& s, bool mode, ParsedLine& p) {
  if (s.empty()) return false;
  if (mode) {
    if (s.size() > 60) return false;
    size_t pos = s.find('|');
    if (pos != std::string::npos) {
      return false;
    }
    for (int i = 0; i < (int)s.size(); i++) {
      // can't be "
      if (s[i] >= 0x20 && s[i] <= 0x7E && s[i] != 0x22) {
        continue;
      }
      return false;
    }
    return true;
  }
  else {
    // repeat
    if (!p.keywords.empty()) return false;
    if (s.size() > 60) return false;
    std::string curs = "";
    // sort by the sequence of input, so can't use set here!
    for (size_t i = 0; i < s.size(); i++) {
      if (s[i] == '|') {
        // empty
        if (curs == "") return false;
        for (int i = 0; i < (int)curs.size(); i++) {
          if (curs[i] >= 0x20 && curs[i] <= 0x7E && curs[i] != 0x22) {
            continue;
          }
          return false;
        }
        // repeat
        if (has(p.keywords, curs)) return false;
        p.keywords.push_back(curs);
        curs = "";
      }
      else {
        curs += s[i];
      }
    }
    // empty
    if (curs == "") return false;
    // repeat
    if (has(p.keywords, curs)) return false;
    p.keywords.push_back(curs);
    return true;
  }
}
bool is_book_search(const std::string& s, ParsedLine& p) {
  if (s.empty()) return false;
  if (s.size() > 60) return false;
  for (int i = 0; i < (int)s.size(); i++) {
    if (s[i] >= 0x20 && s[i] <= 0x7E && s[i] != 0x22) {
      continue;
    }
    return false;
  }
  return true;
}
bool is_book_show_arg(const std::string& s, ParsedLine& p) {
  if (s.empty()) return false;
  if (s[0] != '-') return false;
  size_t st = s.find('=');
  if (st == std::string::npos) return false;
  std::string idx = s.substr(1, st - 1);
  std::string check;
  if (idx == "ISBN") {
    check = s.substr(st + 1);
    if (!is_ISBN_tmp(check)) return false;
    p.optional_arg[0] = check;
    return true;
  }
  else if (idx == "name" || idx == "author") {
    if (s[st + 1] == '\"' && s[s.size() - 1] == '\"') {
      // no right"
      if (s.size() < st + 4) return false;
      check = s.substr(st + 2);
      check.resize(check.size() - 1);
      if (!is_book_search(check, p)) return false;
      if (idx == "name") {
        p.optional_arg[1] = check;
      }
      else {
        p.optional_arg[2] = check;
      }
      return true;
    }
    else {
      return false;
    }
  }
  else if (idx == "keyword") {
    if (s[st + 1] == '\"' && s[s.size() - 1] == '\"') {
      // no right"
      if (s.size() < st + 4) return false;
      check = s.substr(st + 2);
      check.resize(check.size() - 1);
      if (!is_valid_keyword(check, true, p)) return false;
      p.optional_arg[3] = check;
      return true;
    }
    else {
      return false;
    }
  }
  else {
    return false;
  }
}

bool is_number(const std::string& s, ParsedLine& p) {
  if (s.empty()) return false;
  if (s.size() > 10) return false;
  long long v = 0;
  for (char c : s) {
    if (c < '0' || c > '9') return false;
    v = v * 10 + (c - '0');
  }
  if (v > 2147483647LL) return false;
  p.args.push_back(s);
  return true;
}
bool is_price_tmp(const std::string& s, ParsedLine& p) {
  if (s.empty()) return false;
  if (s.size() > 13) return false;
  bool flag = false;
  for (int i = 0; i < (int)s.size(); i++) {
    if (s[i] >= '0' && s[i] <= '9') {
      continue;
    }
    else if (s[i] == '.') {
      // there can't be multi "."
      if (flag) return false;
      // .99 invalid, 99. invalid
      if (i == 0 || i == (int)s.size() - 1) return false;
      // new demand :1.234 is wrong
      if (i + 3 < (int)s.size()) return false;
      flag = true;
    }
    else
      return false;
  }
  return true;
}
bool is_price(const std::string& s, ParsedLine& p) {
  if (s.empty()) return false;
  if (!is_price_tmp(s, p)) return false;
  p.args.push_back(s);
  return true;
}
bool is_book_modify_arg(const std::string& s, ParsedLine& p) {
  if (s.empty()) return false;
  if (s[0] != '-') return false;
  size_t st = s.find('=');
  if (st == std::string::npos) return false;
  std::string idx = s.substr(1, st - 1);
  std::string check;
  if (idx == "ISBN") {
    check = s.substr(st + 1);
    if (!is_ISBN_tmp(check)) return false;
    // repeat
    if (p.optional_arg[0] != "") return false;
    p.optional_arg[0] = check;
    return true;
  }
  else if (idx == "name" || idx == "author") {
    if (s[st + 1] == '\"' && s[s.size() - 1] == '\"') {
      // no right"
      if (s.size() < st + 4) return false;
      check = s.substr(st + 2);
      check.resize(check.size() - 1);
      if (!is_book_search(check, p)) return false;
      if (idx == "name") {
        // repeat
        if (p.optional_arg[1] != "") return false;
        p.optional_arg[1] = check;
      }
      else {
        // repeat
        if (p.optional_arg[2] != "") return false;
        p.optional_arg[2] = check;
      }
      return true;
    }
    else {
      return false;
    }
  }
  else if (idx == "keyword") {
    if (s[st + 1] == '\"' && s[s.size() - 1] == '\"') {
      // no right"
      if (s.size() < st + 4) return false;
      check = s.substr(st + 2);
      check.resize(check.size() - 1);
      if (!is_valid_keyword(check, false, p)) return false;
      p.optional_arg[3] = check;
      return true;
    }
    else {
      return false;
    }
  }
  else if (idx == "price") {
    check = s.substr(st + 1);
    if (!is_price_tmp(check, p)) return false;
    // repeat
    if (p.optional_arg[4] != "") return false;
    p.optional_arg[4] = check;
    return true;
  }
  else {
    return false;
  }
}

bool is_privilege(const std::string& s, ParsedLine& p) {
  if (s.empty()) return false;
  if (s == "0" || s == "1" || s == "3" || s == "7") {
    p.args.push_back(s);
    return true;
  }
  return false;
}
std::unordered_map<TokenType, Rules> rule = {
    {QUIT, {1, 1}},
    {EXIT, {1, 1}},
    {SU, {2, 3, {is_UID_or_PWD, is_UID_or_PWD}}},
    {LOGOUT, {1, 1}},
    {REGISTER, {4, 4, {is_UID_or_PWD, is_UID_or_PWD, is_Uname}}},
    {PASSWD, {3, 4, {is_UID_or_PWD, is_UID_or_PWD, is_UID_or_PWD}}},
    {USERADD, {5, 5, {is_UID_or_PWD, is_UID_or_PWD, is_privilege, is_Uname}}},
    {DELETE, {2, 2, {is_UID_or_PWD}}},
    {SHOW, {1, 2, {is_book_show_arg}}},
    {BUY, {3, 3, {is_ISBN, is_number}}},
    {SELECT, {2, 2, {is_ISBN}}},
    {MODIFY, {2, -1, {is_book_modify_arg}}},
    {IMPORT, {3, 3, {is_number, is_price}}},
    {SHOW_FINANCE, {2, 3, {is_number}}},
    {LOG, {1, 1}},
    {REPORT_FINANCE, {2, 2}},
    {REPORT_EMPLOYEE, {2, 2}}};

ParsedLine Parse(TokenStream& ts) {
  ParsedLine ans;
  ans.optional_arg.resize(5, "");
  if (ts.first_token == EMPTY) {
    ans.type = EMPTY;
    return ans;
  }
  if (ts.first_token == NONE) {
    ans.type = NONE;
    ErrorMessage();
    return ans;
  }
  else {
    Rules r = rule.find(ts.first_token)->second;
    if (r.maxcnt != -1) {
      if ((int)ts.sizeis() < r.mincnt || (int)ts.sizeis() > r.maxcnt) {
        ans.type = NONE;
        ErrorMessage();
        return ans;
      }
      else {
        int st = ts.cur;
        for (size_t pos = st; pos != ts.sizeis(); pos++) {
          if (!(r.funcs[pos - st](ts.peek(), ans))) {
            ans.type = NONE;
            ErrorMessage();
            return ans;
          }
        }
      }
    }
    else {
      if ((int)ts.sizeis() < r.mincnt) {
        ans.type = NONE;
        ErrorMessage();
        return ans;
      }
      else {
        int st = ts.cur;
        for (size_t pos = st; pos != ts.sizeis(); pos++) {
          if (!(r.funcs[0](ts.peek(), ans))) {
            ans.type = NONE;
            ErrorMessage();
            return ans;
          }
        }
      }
    }
  }
  ans.type = ts.first_token;
  return ans;
}

}  // namespace BOOKSTORE