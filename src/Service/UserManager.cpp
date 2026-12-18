#include "../../include/Service/UserManager.h"

#include <cassert>

#include "../../include/Dao/FileManager.h"
#include "../../include/Model/Log.h"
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

  LOG::record_log(LOG::log(cur.priviledgeis(), uid, "Login"));
  if (stack_.cur_priviledge() == employee) {
    LOG::record_employee(LOG::log(employee, stack_.cur().UserID, "Login"));
  }
  return true;
}
bool UserManager::logout_() {
  if (empty() || !has_jur(customer)) return false;

  LOG::record_log(LOG::log(stack_.cur_priviledge(), stack_.cur().UserID, "Logout"));
  if (stack_.cur_priviledge() == employee) {
    LOG::record_employee(LOG::log(employee, stack_.cur().UserID, "Logout"));
  }
  stack_.pop_back();
  return true;
}
bool UserManager::register_(const char uid[], const char pwd[], const char name[]) {
  if (find_user(uid).priviledgeis() != nonentity) {
    return false;
  }
  add_user(uid, pwd, customer, name);

  LOG::record_log(LOG::log(customer, uid, "registered"));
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

    LOG::record_log(LOG::log(cur.priviledgeis(), uid, "change the password"));
  }
  else {
    if (!has_pwd) return false;
    user cur = find_user(uid);
    if (cur.priviledgeis() == nonentity) return false;
    if (!cur.check_enter(cpwd)) return false;
    modify_user(uid, npwd);

    LOG::record_log(LOG::log(cur.priviledgeis(), uid, "change the password"));
    if (stack_.cur_priviledge() == employee) {
      LOG::record_employee(LOG::log(employee, stack_.cur().UserID,
                                    "change the password of " + BOOKSTORE::ctos(uid)));
    }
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

  LOG::record_log(LOG::log(p, uid, "is added"));
  if (stack_.cur_priviledge() == employee) {
    LOG::record_employee(
        LOG::log(employee, stack_.cur().UserID, "add a user: " + BOOKSTORE::ctos(uid)));
  }
  return true;
}
bool UserManager::delete_(const char uid[]) {
  if (!has_jur(root)) return false;
  status p = find_user(uid).priviledgeis();
  if (p == nonentity) return false;
  if (stack_.is_login(uid)) return false;
  delete_user(uid);

  LOG::record_log(LOG::log(p, uid, "is deleted"));
  return true;
}
void UserManager::select_book(const char isbn[]) {
  BOOKSTORE::char_copy(21, stack_.cur().ISBN, isbn);

  LOG::record_log(LOG::log(stack_.cur_priviledge(), stack_.cur().UserID,
                           "select the book:" + BOOKSTORE::ctos(isbn)));
  if (stack_.cur_priviledge() == employee) {
    LOG::record_employee(
        LOG::log(employee, stack_.cur().UserID, "select the book:" + BOOKSTORE::ctos(isbn)));
  }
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
login UserManager::cur_user() {
  return stack_.cur();
}
}  // namespace USER