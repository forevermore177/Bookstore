#pragma once
#include "../Model/Book.h"
#include "UserManager.h"
namespace BOOK {
class BookManager {
private:
  USER::UserManager* umptr;

public:
  BookManager();
  BookManager(USER::UserManager* u);
  // mode=0:no args
  bool search(int mode, const char[] = {});
  bool buy(const char[], int);
  bool select(const char[]);
  bool modify(int mode, const char[]);
  bool import(int, long long);
};
}  // namespace BOOK