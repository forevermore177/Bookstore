#pragma once
#include <iostream>

#include "../Model/User.h"

namespace USER {
class UserManager {
private:
  LoginStack stack_;

public:
  bool has_jur(const status&);
  bool empty();
  bool login_(const char[], bool, const char[] = {});
  bool logout_();
  bool register_(const char[], const char[], const char[]);
  bool changepwd_(const char[], const char npwd[], bool, const char cpwd[] = {});
  bool adduser_(const char[], const char[], status, const char[]);
  bool delete_(const char[]);
};
}  // namespace USER