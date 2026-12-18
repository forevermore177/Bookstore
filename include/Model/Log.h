#pragma once
#include <iostream>
#include <string>

#include "User.h"
namespace LOG {
class log {
private:
  USER::status who;
  char UserID[31];
  char what[200];

public:
  log();
  log(USER::status, const char[], const std::string&);
  bool valid();
  void print();
};
}  // namespace LOG
