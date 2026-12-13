#pragma once
#include <iostream>
namespace BOOKSTORE {
void ErrorMessage();

void char_init(int maxlen, char[]);
void char_copy(int maxlen, char[], const char[]);
bool char_identity_check(const char[], const char[]);
void char_tos(std::string&, const char[]);
void s_tochar(int maxlen, char[], const std::string&);

void float_print(const long long&);

void float_to_ll(const std::string&, long long&);
};  // namespace BOOKSTORE
