#include "../../include/Utils/Common.h"

#include <string>
namespace BOOKSTORE {
void ErrorMessage() {
  std::cout << "Invalid\n";
}

void char_init(int maxlen, char a[]) {
  for (int i = 0; i < maxlen; i++) {
    a[i] = '\0';
  }
}
void char_copy(int maxlen, char pre[], const char cur[]) {
  int i = 0;
  for (; cur[i] != '\0'; i++) {
    pre[i] = cur[i];
  }
  for (; i < maxlen; i++) {
    pre[i] = '\0';
  }
}

bool char_identity_check(const char a[], const char b[]) {
  int i = 0;
  for (; b[i] != '\0'; i++) {
    if (a[i] != b[i]) return false;
  }
  return a[i] == '\0';
}
void char_tos(std::string& s, const char ch[]) {
  int i = 0;
  for (; ch[i] != '\0'; i++) {
    s += ch[i];
  }
}

void s_tochar(int maxlen, char ch[], const std::string& s) {
  int i = 0;
  for (; i < (int)s.size(); i++) {
    ch[i] = s[i];
  }
  for (; i < maxlen; i++) {
    ch[i] = '\0';
  }
}

void float_print(const long long& p) {
  std::cout << p / 100 << ".";
  if (p % 100 == 0) {
    std::cout << "00";
  }
  else if (p % 100 / 10 == 0) {
    std::cout << "0" << p % 100;
  }
  else {
    std::cout << p % 100;
  }
}

void float_to_ll(const std::string& s, long long& num) {
  num = 0;
  int i = 0;
  for (; i != (int)s.size(); i++) {
    if (s[i] == '.') break;
    num = num * 10LL + s[i] - '0';
  }
  i++;
  for (int j = 0; j < 2; j++, i++) {
    if (i >= (int)s.size()) {
      num *= 10;
    }
    else {
      num = num * 10LL + s[i] - '0';
    }
  }
}
std::string ctos(const char ch[]) {
  std::string ans;
  char_tos(ans, ch);
  return ans;
}

std::string ll_to_float(const long long& p) {
  std::string price = "";
  price += std::to_string(p / 100) + ".";
  if (p % 100 == 0) {
    price += "00";
  }
  else if (p % 100 / 10 == 0) {
    price += "0" + std::to_string(p % 100);
  }
  else {
    price += std::to_string(p % 100);
  }
  return price;
}

std::vector<std::string> keyword_nizer(const std::string& keywords) {
  std::vector<std::string> keys;
  std::string tmp;
  for (char c : keywords) {
    if (c == '|') {
      keys.push_back(tmp);
      tmp = "";
    }
    else {
      tmp += c;
    }
  }
  if (!tmp.empty()) keys.push_back(tmp);
  return keys;
}
}  // namespace BOOKSTORE
