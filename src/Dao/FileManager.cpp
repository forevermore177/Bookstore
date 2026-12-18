#include "../../include/Dao/FileManager.h"

#include <vector>

#include "../../include/Dao/Block.hpp"
#include "../../include/Utils/Common.h"

namespace BOOKSTORE {
class FileManager {
public:
  SuperFile<USER::user, 31> users;
  SuperFile<BOOK::book, 21> books;
  MemoryRiver<long long> finance;
  SuperFile<BOOK::search, 62> searchers;
  MemoryRiver<LOG::log> finance_report;
  MemoryRiver<LOG::log> employee_report;
  MemoryRiver<LOG::log> log_report;
  FileManager()
      : users("idx_user", "data_user"),
        books("idx_book", "data_book"),
        finance("log_finance"),
        searchers("idx_search", "data_search"),
        finance_report("report_finance"),
        employee_report("report_employee"),
        log_report("report_log") {
    if (finance.write_pos() == 0) {
      int zero = 0;
      finance.write_cnt_(zero);
    }
  }
};
FileManager FM;
}  // namespace BOOKSTORE
namespace USER {
// search the information of a certain user with uid
user find_user(const char uid[]) {
  std::vector<user> V = BOOKSTORE::FM.users.find_(user(uid, "", ""));
  if (V.empty()) return user();
  return V[0];
}
// write the information of a new user
void add_user(const char uid[], const char pwd[], const status& p, const char name[]) {
  BOOKSTORE::FM.users.insert_(user(uid, pwd, name, p));
}
// modify the pwd of a certain user
void modify_user(const char uid[], const char newpwd[]) {
  user cur = find_user(uid);
  if (cur.priviledgeis() == nonentity) return;
  cur.change_password(newpwd);
  BOOKSTORE::FM.users.modify_(cur);
}
// delete the user
void delete_user(const char uid[]) {
  BOOKSTORE::FM.users.delete_(user(uid, "", ""));
}
}  // namespace USER

namespace BOOK {
// search certain book
book find_book(const char isbn[]) {
  std::vector<book> V = BOOKSTORE::FM.books.find_(book(isbn, "", "", "", 0, 0));
  if (V.empty()) return book();
  return V[0];
}
// write the information of a new book
void add_book(const book& new_book) {
  BOOKSTORE::FM.books.insert_(new_book);
  add_search(new_book);
}
// modify the information of book
void modify_book(const book& changed_book) {
  book old = find_book(changed_book.isbn());  // 从盘上取旧值
  if (!old.nonentity()) {
    if (strcmp(old.name(), changed_book.name())) {
      delete_search(old);
      add_search(changed_book);
    }
    if (strcmp(old.author(), changed_book.author())) {
      delete_search(old);
      add_search(changed_book);
    }
    if (strcmp(old.keyword(), changed_book.keyword())) {
      delete_search(old);
      add_search(changed_book);
    }
  }
  BOOKSTORE::FM.books.modify_(changed_book);
}
// print all books
void print_all_books() {
  BOOKSTORE::FM.books.print_all();
}
// delete certain book
// if the book doesn't exist, then do nothing.
void delete_book(const char ISBN[]) {
  book old = find_book(ISBN);
  if (old.nonentity()) return;
  delete_search(old);
  BOOKSTORE::FM.books.delete_(old);
}
// use other args to find the correspond isbn
// mode=0,1,2;name,author,keyword
std::vector<std::string> get_ISBN(int mode, const char searc[]) {
  std::vector<search> V = BOOKSTORE::FM.searchers.find_(search(mode + '0', searc, ""));
  if (V.empty()) return {};
  std::vector<std::string> ans;
  for (auto x : V) {
    ans.push_back(x.isbn());
  }
  return ans;
}
// add the relationship between other args and isbn
// use it when add a new book, or modify the information of a book
void add_search(const book& b) {
  BOOKSTORE::FM.searchers.insert_(search('0', b.name(), b.isbn()));
  BOOKSTORE::FM.searchers.insert_(search('1', b.author(), b.isbn()));
  std::vector<std::string> keys = BOOKSTORE::keyword_nizer(BOOKSTORE::ctos(b.keyword()));
  for (auto x : keys) {
    char ch[61];
    BOOKSTORE::s_tochar(61, ch, x);
    BOOKSTORE::FM.searchers.insert_(search('2', ch, b.isbn()));
  }
}
// delete the relationship between other args and isbn
// use it when delete a book, or modify the information of a book
void delete_search(const book& b) {
  BOOKSTORE::FM.searchers.delete_(search('0', b.name(), b.isbn()));
  BOOKSTORE::FM.searchers.delete_(search('1', b.author(), b.isbn()));
  std::vector<std::string> keys = BOOKSTORE::keyword_nizer(BOOKSTORE::ctos(b.keyword()));
  for (auto x : keys) {
    char ch[61];
    BOOKSTORE::s_tochar(61, ch, x);
    BOOKSTORE::FM.searchers.delete_(search('2', ch, b.isbn()));
  }
}

}  // namespace BOOK

namespace LOG {
// add finance log
// +:income; -:expense
void add_finance_log(long long cost) {
  int cnt = 0;
  BOOKSTORE::FM.finance.read_cnt_(cnt);
  BOOKSTORE::FM.finance.write(cost);
  BOOKSTORE::FM.finance.write_cnt_(++cnt);
}
// finance_log count
int cnt_finance_log() {
  int ans;
  BOOKSTORE::FM.finance.read_cnt_(ans);
  return ans;
}
// read the last count finiance_log, if count=-1,then read all
void read_finance_log(int count) {
  int total = 0;
  BOOKSTORE::FM.finance.read_cnt_(total);
  int readnum = count;
  if (count == -1) {
    readnum = total;
  }
  long long expense = 0;
  long long income = 0;
  for (long long pos = total - readnum; pos < total; pos++) {
    long long money;
    BOOKSTORE::FM.finance.read(money, sizeof(int) + pos * sizeof(long long));
    if (money >= 0) {
      income += money;
    }
    else {
      expense += -money;
    }
  }
  std::cout << "+ ";
  BOOKSTORE::float_print(income);
  std::cout << " - ";
  BOOKSTORE::float_print(expense);
  std::cout << '\n';
}

// self-define part
void record_finance(const log& l) {
  BOOKSTORE::FM.finance_report.write(l);
}
void record_employee(const log& l) {
  BOOKSTORE::FM.employee_report.write(l);
}
void record_log(const log& l) {
  BOOKSTORE::FM.log_report.write(l);
}

void read_finance_diagram() {
  std::cout << "============Finance Report============\n";
  std::cout << "Priv\tUserID\tOperation\tFinance\n";
  log cur;
  long total = BOOKSTORE::FM.finance_report.write_pos();
  for (long pos = 0; pos + (long)sizeof(log) <= total; pos += (long)sizeof(log)) {
    BOOKSTORE::FM.finance_report.read(cur, pos);
    cur.print();
  }
}
void read_employee() {
  std::cout << "============Employee Report============\n";
  std::cout << "Priv\tUserID\tOperation\n";
  log cur;
  long total = BOOKSTORE::FM.employee_report.write_pos();
  for (long pos = 0; pos + (long)sizeof(log) <= total; pos += (long)sizeof(log)) {
    BOOKSTORE::FM.employee_report.read(cur, pos);
    cur.print();
  }
}
void read_log() {
  std::cout << "============Log Report============\n";
  std::cout << "Priv\tUserID\tOperation\n";
  log cur;
  long total = BOOKSTORE::FM.log_report.write_pos();
  for (long pos = 0; pos + (long)sizeof(log) <= total; pos += (long)sizeof(log)) {
    BOOKSTORE::FM.log_report.read(cur, pos);
    cur.print();
  }
}
}  // namespace LOG