#include "../../include/Model/User.h"

#include <cassert>

#include "../../include/Utils/Common.h"
namespace USER {
user::user() {
  BOOKSTORE::char_init(31, UserID);
  BOOKSTORE::char_init(31, Password);
  BOOKSTORE::char_init(31, Username);
  Priviledge = nonentity;
}
user::user(const char id[], const char pwd[], const char name[], status p) : Priviledge(p) {
  BOOKSTORE::char_copy(31, UserID, id);
  BOOKSTORE::char_copy(31, Password, pwd);
  BOOKSTORE::char_copy(31, Username, name);
}
bool user::check_enter(const char s[]) {
  return BOOKSTORE::char_identity_check(Password, s);
}
void user::change_password(const char newpwd[]) {
  BOOKSTORE::char_copy(31, Password, newpwd);
}
status user::priviledgeis() {
  return Priviledge;
}

login::login() {
  BOOKSTORE::char_init(31, UserID);
  BOOKSTORE::char_init(21, ISBN);
  priv = nonentity;
}

LoginStack::LoginStack() {
  login_number = 0;
}
int LoginStack::login_number_is() {
  return login_number;
}

void LoginStack::logout() {
  assert(login_number > 0);
  login_number--;
  stack.pop_back();
}
login& LoginStack::cur() {
  assert(login_number > 0);
  return stack[stack.size() - 1];
}
void LoginStack::push_back(const login& l) {
  assert(l.priv != nonentity);
  stack.push_back(l);
  login_number++;
}
void LoginStack::pop_back() {
  stack.pop_back();
  login_number--;
}
status LoginStack::cur_priviledge() {
  return stack.back().priv;
}
bool LoginStack::is_login(const char uid[]) {
  for (auto x : stack) {
    if (BOOKSTORE::char_identity_check(x.UserID, uid)) {
      return true;
    }
  }
  return false;
}
bool operator>(const user& a, const user& b) {
  std::string sa, sb;
  BOOKSTORE::char_tos(sa, a.UserID);
  BOOKSTORE::char_tos(sb, b.UserID);
  return sa > sb;
}
bool operator==(const user& a, const user& b) {
  std::string sa, sb;
  BOOKSTORE::char_tos(sa, a.UserID);
  BOOKSTORE::char_tos(sb, b.UserID);
  return sa == sb;
}
std::string get_idx(const user& u) {
  return BOOKSTORE::ctos(u.UserID);
}

// when the isbn of the book changes, the login stack should also change.
void LoginStack::update(const char oldisbn[], const char newisbn[]) {
  for (auto& x : stack) {
    if (BOOKSTORE::char_identity_check(x.ISBN, oldisbn)) {
      BOOKSTORE::char_copy(21, x.ISBN, newisbn);
    }
  }
}
}  // namespace USER