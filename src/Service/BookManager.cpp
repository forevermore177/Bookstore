#include "../../include/Service/BookManager.h"

#include <string>
#include <vector>

#include "../../include/Dao/FileManager.h"
#include "../../include/Model/Log.h"
#include "../../include/Utils/Common.h"
namespace BOOK {
BookManager::BookManager() {
  umptr = nullptr;
}
BookManager::BookManager(USER::UserManager* u) : umptr(u) {
}
bool BookManager::search(int mode, const char ss[]) {
  if (!umptr->has_jur(USER::customer)) return false;
  if (mode == 0) {
    print_all_books();
  }
  else if (mode == 1) {
    book target = find_book(ss);
    if (target.nonentity()) {
      std::cout << '\n';
    }
    else
      target.print();
  }
  else {
    std::vector<std::string> ISBNs = get_ISBN(mode - 2, ss);
    if (ISBNs.empty()) {
      std::cout << '\n';
    }
    else {
      for (auto it = ISBNs.begin(); it != ISBNs.end(); it++) {
        char ch[21];
        BOOKSTORE::s_tochar(21, ch, *it);
        book cur = find_book(ch);
        cur.print();
      }
    }
  }
  USER::status p = umptr->cur_user().priv;
  LOG::record_log(LOG::log(p, umptr->cur_user().UserID, "search a book"));
  if (p == USER::employee) {
    LOG::record_employee(LOG::log(p, umptr->cur_user().UserID, "search a book"));
  }
  return true;
}
bool BookManager::buy(const char isbn[], int q) {
  if (!umptr->has_jur(USER::customer)) return false;
  book target = find_book(isbn);
  if (target.nonentity()) return false;
  long long cost = target.buy(q);
  if (cost == -1) return false;
  modify_book(target);
  LOG::add_finance_log(cost);

  USER::status p = umptr->cur_user().priv;
  LOG::record_log(LOG::log(p, umptr->cur_user().UserID, "buy:" + BOOKSTORE::ctos(isbn)));
  if (p == USER::employee) {
    LOG::record_employee(LOG::log(p, umptr->cur_user().UserID, "buy:" + BOOKSTORE::ctos(isbn)));
  }
  LOG::record_finance(
      LOG::log(p, umptr->cur_user().UserID, "buy book\t+" + BOOKSTORE::ll_to_float(cost)));
  return true;
}
bool BookManager::select(const char isbn[]) {
  if (!umptr->has_jur(USER::employee)) return false;
  book target = find_book(isbn);
  if (target.nonentity()) {
    target.modify_char(0, isbn);
    add_book(target);
    umptr->select_book(isbn);
  }
  else {
    umptr->select_book(isbn);
  }
  return true;
}
bool BookManager::modify(int mode, const char ss[]) {
  if (!umptr->has_jur(USER::employee)) return false;
  if (!umptr->selected()) return false;
  book target = umptr->select_what();
  if (mode == 4) {
    if (!target.modify_price(ss)) return false;
    modify_book(target);
  }
  else {
    char oldisbn[21];
    BOOKSTORE::char_copy(21, oldisbn, target.isbn());
    if (!target.modify_char(mode, ss)) return false;
    if (mode == 0) {  // isbn has been changed!
      umptr->update(oldisbn, ss);
      add_book(target);
    }
    else {
      modify_book(target);
    }
  }

  USER::status p = umptr->cur_user().priv;
  LOG::record_log(LOG::log(p, umptr->cur_user().UserID, "modify a book"));
  if (p == USER::employee) {
    LOG::record_employee(LOG::log(p, umptr->cur_user().UserID, "modify a book"));
  }
  return true;
}
bool BookManager::import(int q, long long cost) {
  if (cost <= 0) return false;
  if (!umptr->has_jur(USER::employee)) return false;
  if (!umptr->selected()) return false;
  book select = umptr->select_what();
  if (select.import(q) == -1) return false;
  modify_book(select);
  LOG::add_finance_log(-cost);

  USER::status p = umptr->cur_user().priv;
  LOG::record_log(
      LOG::log(p, umptr->cur_user().UserID, "import:" + BOOKSTORE::ctos(select.isbn())));
  if (p == USER::employee) {
    LOG::record_employee(
        LOG::log(p, umptr->cur_user().UserID, "import:" + BOOKSTORE::ctos(select.isbn())));
  }
  LOG::record_finance(
      LOG::log(p, umptr->cur_user().UserID, "import book\t-" + BOOKSTORE::ll_to_float(cost)));

  return true;
}
}  // namespace BOOK