#pragma once
#include <string>

#include "../Service/UserManager.h"
namespace LOG {
class LogManager {
private:
  USER::UserManager* umptr;

public:
  LogManager();
  LogManager(USER::UserManager* um);
  bool show_finance(int);
  bool report_log();
  bool report_finance();
  bool report_employee();
};

}  // namespace LOG