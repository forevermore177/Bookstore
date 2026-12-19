#pragma once
#include <cassert>
#include <iostream>
#include <regex>
#include <type_traits>

class ValidatorError {
public:
  ValidatorError() : message("Invalid\n") {
  }
  void what() const {
    std::cout << message;
  }

private:
  const char* message;
};

template <class T>
class expect {
private:
  const T& value;
  bool ne = false;
  bool invalid = false;
  void check() {
    if (invalid ^ ne) {
      throw ValidatorError();
    }
  }

public:
  expect(const T& v) : value(v) {
  }
  // Or 仅为语法糖，实际就是and的逻辑
  expect& And = *this;
  expect& but = *this;
  expect& Or = *this;
  expect& toBe(const T& y) {
    invalid = (value != y);
    check();
    return *this;
  }
  template <class U>
  expect& toBe() {
    static_assert(std::is_base_of_v<T, U>, "U must be derived from T");
    invalid = (!dynamic_cast<const U*>(&value));
    check();
    return *this;
  }
  template <class... Arg>
  expect& toBeOneOf(Arg&&... args) {
    assert(sizeof...(args) >= 1);
    invalid = (!(... || (value == args)));
    check();
    return *this;
  }
  expect& le(const T& y) {
    invalid = (!(value <= y));
    check();
    return *this;
  }
  expect& ge(const T& y) {
    invalid = (!(value >= y));
    check();
    return *this;
  }
  expect& Not() {
    ne = 1 - ne;
    return *this;
  }
  expect& toBeConsistedOf(const T& str2) {
    bool ok = true;
    for (auto c : value) {
      if (str2.find(c) == T::npos) {
        ok = false;
        break;
      }
    }
    invalid = !ok;
    check();
    return *this;
  }
  expect& toMatch(const T& model) {
    std::basic_regex<typename T::value_type> pattern(model);
    bool isMatch = std::regex_match(value, pattern);
    invalid = (!isMatch);
    check();
    return *this;
  }
};