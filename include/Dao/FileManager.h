#pragma once
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

#include "../Model/Book.h"
#include "../Model/User.h"
#include "../Utils/Common.h"

namespace USER {
// search the information of a certain user with uid
user find_user(const char uid[]);
// write the information of a new user
void add_user(const char uid[], const char pwd[], const status& p, const char name[]);
// modify the pwd of a certain user
void modify_user(const char uid[], const char newpwd[]);
// delete the user
void delete_user(const char uid[]);
}  // namespace USER

namespace BOOK {
// search certain book
book find_book(const char isbn[]);
// write the information of a new book
void add_book(const book& new_book);
// modify the information of book
void modify_book(const book& changed_book);
// print all books
void print_all_books();
// delete certain book
// if the book doesn't exist, then do nothing.
void delete_book(const char ISBN[]);
// use other args to find the correspond isbn
// mode=0,1,2;name,author,keyword
std::vector<std::string> get_ISBN(int mode, const char search[]);
// add the relationship between other args and isbn
// use it when add a new book, or modify the information of a book
void add_search(const book&);
// delete the relationship between other args and isbn
// use it when delete a book, or modify the information of a book
void delete_search(const book&);
}  // namespace BOOK

namespace LOG {
// add finance log
// +:income; -:expense
void add_finance_log(long long cost);
// finance_log count
int cnt_finance_log();
// read the last count finiance_log, if count=-1,then read all
void read_finance_log(int count);

// self-define part
// to do
void record_finance(USER::status, const char uid[], std::string);
void record_employee(USER::status, const char uid[], std::string);
void record_log(USER::status, const char uid[], std::string);
void read_finance_diagram();
void read_employee();
void read_log();
}  // namespace LOG