#pragma once
#include <iostream>
#include <vector>
namespace BOOKSTORE {
void ErrorMessage();

void char_init(int maxlen, char[]);
void char_copy(int maxlen, char[], const char[]);
bool char_identity_check(const char[], const char[]);
void char_tos(std::string&, const char[]);
void s_tochar(int maxlen, char[], const std::string&);

void float_print(const long long&);

void float_to_ll(const std::string&, long long&);
std::string ll_to_float(const long long&);

template <class T, class G>
int bin_answer(int beg, int end, const T& key, G get) {
  int ans = -1;
  while (beg <= end) {
    int mid = beg + (end - beg) / 2;
    if (get(mid) == key) {
      ans = mid;
      beg = mid + 1;
    }
    else
      end = mid - 1;
  }
  return ans;
}

template <class T, class G>
int bin_search_l(int beg, int end, const T& key, G get) {
  int ans = beg - 1;
  while (beg <= end) {
    int mid = beg + (end - beg) / 2;
    if (key > get(mid)) {
      ans = mid;
      beg = mid + 1;
    }
    else
      end = mid - 1;
  }
  return ans;
}

template <class T, class G>
int bin_search_r(int beg, int end, const T& key, G get) {
  int ans = beg - 1;
  while (beg <= end) {
    int mid = beg + (end - beg) / 2;
    if (!(get(mid) > key)) {
      ans = mid;
      beg = mid + 1;
    }
    else
      end = mid - 1;
  }
  return ans;
}

std::string ctos(const char[]);

std::vector<std::string> keyword_nizer(const std::string& keywords);
};  // namespace BOOKSTORE
