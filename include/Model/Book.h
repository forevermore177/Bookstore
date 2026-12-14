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
  friend bool operator>(const book&, const book&);
  friend bool operator==(const book&, const book&);
  friend std::string get_idx(const book&);
  const char* isbn() const {
    return ISBN;
  }
  const char* name() const {
    return BookName;
  }
  const char* author() const {
    return Author;
  }
  const char* keyword() const {
    return Keyword;
  }
};
bool operator>(const book&, const book&);
bool operator==(const book&, const book&);
std::string get_idx(const book&);

class search {
private:
  char mode;
  char index[61];
  char ISBN[21];

public:
  search();
  search(const char&, const char[], const char[]);
  friend bool operator>(const search&, const search&);
  friend bool operator==(const search&, const search&);
  friend std::string get_idx(const search&);
  const char* isbn() const {
    return ISBN;
  }
};
bool operator>(const search&, const search&);
bool operator==(const search&, const search&);
std::string get_idx(const search&);

}  // namespace BOOK