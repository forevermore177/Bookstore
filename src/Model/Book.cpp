#include "../../include/Model/Book.h"

#include <cassert>
#include <iostream>
#include <string>

#include "../../include/Dao/FileManager.h"
#include "../../include/Utils/Common.h"

namespace BOOK {
book::book() {
  BOOKSTORE::char_init(21, ISBN);
  BOOKSTORE::char_init(61, BookName);
  BOOKSTORE::char_init(61, Author);
  BOOKSTORE::char_init(61, Keyword);
}
book::book(const char isbn[], const char bname[], const char au[], const char kw[], int q,
           long long price)
    : Storage(q), Price(price) {
  BOOKSTORE::char_copy(21, ISBN, isbn);
  BOOKSTORE::char_copy(61, BookName, bname);
  BOOKSTORE::char_copy(61, Author, au);
  BOOKSTORE::char_copy(61, Keyword, kw);
}

void book::print() {
  std::string ans = "";
  BOOKSTORE::char_tos(ans, ISBN);
  ans += '\t';
  BOOKSTORE::char_tos(ans, BookName);
  ans += '\t';
  BOOKSTORE::char_tos(ans, Author);
  ans += '\t';
  BOOKSTORE::char_tos(ans, Keyword);
  ans += '\t';
  BOOKSTORE::float_print(Price);
  ans = "\t" + std::to_string(Storage) + "\n";
  std::cout << ans;
}

long long book::buy(int sum) {
  if (sum <= 0 || sum > Storage) return -1;
  Storage -= sum;
  long long totoalcost = sum * Price;
  // I'm not sure whether '\n' is needed here.
  BOOKSTORE::float_print(totoalcost);
  std::cout << '\n';
  return totoalcost;
}
long long book::import(int sum) {
  if (sum <= 0) return -1;
  Storage += sum;
  return sum * Price;
}
bool book::modify_char(int which, const char to_write[]) {
  // we modify in memory first, and update later
  // to do : update
  switch (which) {
    case 0:
      if (BOOKSTORE::char_identity_check(to_write, ISBN)) return false;
      if (!find_book(to_write).nonentity()) return false;
      delete_book(ISBN);
      BOOKSTORE::char_copy(21, ISBN, to_write);
      return true;
    case 1:
      BOOKSTORE::char_copy(61, BookName, to_write);
      return true;
    case 2:
      BOOKSTORE::char_copy(61, Author, to_write);
      return true;
    case 3:
      BOOKSTORE::char_copy(61, Keyword, to_write);
      return true;
    default:
      return false;
  }
}
bool book::modify_price(const char newprice[]) {
  long long ans = 0;
  int i = 0;
  for (; newprice[i] != '.'; i++) {
    if (newprice[i] == '\0') {
      break;
    }
    else {
      ans = ans * 10 + newprice[i] - '0';
    }
  }
  if (newprice[i] == '\0')
    Price = ans * 100;
  else {
    i++;
    assert(newprice[i] != '\0');  // 99. is not allowed
    ans = ans * 10 + newprice[i] - '0';
    i++;
    if (newprice[i] == '\0') {
      ans *= 10;
    }
    else {
      ans = ans * 10 + newprice[i] - '0';
    }
    Price = ans;
  }
  return true;
}
bool book::nonentity() {
  return ISBN[0] == '\0';
}
}  // namespace BOOK