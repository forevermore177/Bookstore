#pragma once
#include <iostream>
namespace BOOK {
class book {  // 208
private:
  char ISBN[21];
  char BookName[61];
  char Author[61];
  // ensure the format is like XXX|XXXX|XXX|XXX
  char Keyword[61];
  int Storage = 0;
  long long Price = 0;

public:
  book();
  book(const char[], const char[], const char[], const char[], int, long long);
  void print();
  long long buy(int);
  long long import(int);
  bool modify_char(int, const char[]);
  bool modify_price(const char[]);
  bool nonentity();
};
}  // namespace BOOK