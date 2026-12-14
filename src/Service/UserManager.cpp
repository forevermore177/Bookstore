#include "../../include/Service/UserManager.h"

#include <cassert>

#include "../../include/Dao/FileManager.h"
#include "../../include/Utils/Common.h"
namespace USER {
bool UserManager::empty() {
  return stack_.login_number_is() == 0;
}
bool UserManager::has_jur(const status& s) {
  if (empty()) return visitor >= s;
  return stack_.cur_priviledge() >= s;
}
bool UserManager::login_(const char uid[], bool has_pwd, const char pwd[]) {
  user cur = find_user(uid);
  if (cur.priviledgeis() == nonentity) return false;
  if (!has_pwd) {
    if (empty() || cur.priviledgeis() >= stack_.cur_priviledge()) {
      return false;
    }
  }
  else if (!cur.check_enter(pwd)) {
    return false;
  }
  login cur_in;
  BOOKSTORE::char_copy(31, cur_in.UserID, uid);
  cur_in.priv = cur.priviledgeis();
  stack_.push_back(cur_in);
  return true;
}
bool UserManager::logout_() {
  if (empty() || !has_jur(customer)) return false;
  stack_.pop_back();
  return true;
}
bool UserManager::register_(const char uid[], const char pwd[], const char name[]) {
  if (find_user(uid).priviledgeis() != nonentity) {
    return false;
  }
  add_user(uid, pwd, customer, name);
  return true;
}
bool UserManager::changepwd_(const char uid[], const char npwd[], bool has_pwd, const char cpwd[]) {
  if (!has_jur(customer)) return false;
  if (stack_.cur_priviledge() == root) {
    user cur = find_user(uid);
    if (cur.priviledgeis() == nonentity) return false;
    // maybe still need to check the pwd if offered
    if (has_pwd && !cur.check_enter(cpwd)) return false;
    modify_user(uid, npwd);
  }
  else {
    if (!has_pwd) return false;
    user cur = find_user(uid);
    if (cur.priviledgeis() == nonentity) return false;
    if (!cur.check_enter(cpwd)) return false;
    modify_user(uid, npwd);
  }
  return true;
}
bool UserManager::adduser_(const char uid[], const char pwd[], status p, const char uname[]) {
  if (!has_jur(employee)) return false;
  if (p >= stack_.cur_priviledge()) return false;
  // I'm not sure whether "visitor" could be allowed. Here, I assume that "visitor" is Invalid.
  if (p == visitor) return false;
  if (find_user(uid).priviledgeis() != nonentity) return false;
  add_user(uid, pwd, p, uname);
  return true;
}
bool UserManager::delete_(const char uid[]) {
  if (!has_jur(root)) return false;
  if (find_user(uid).priviledgeis() == nonentity) return false;
  if (stack_.is_login(uid)) return false;
  delete_user(uid);
  return true;
}
void UserManager::select_book(const char isbn[]) {
  BOOKSTORE::char_copy(21, stack_.cur().ISBN, isbn);
}
bool UserManager::selected() {
  return stack_.cur().ISBN[0] != '\0';
}
BOOK::book UserManager::select_what() {
  return BOOK::find_book(stack_.cur().ISBN);
}
void UserManager::update(const char oldisbn[], const char newisbn[]) {
  stack_.update(oldisbn, newisbn);
}
}  // namespace USER