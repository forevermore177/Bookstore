#include "../../include/Service/LogManager.h"

#include "../../include/Dao/FileManager.h"
namespace LOG {
LogManager::LogManager() {
  umptr = nullptr;
}
LogManager::LogManager(USER::UserManager* um) : umptr(um) {
}
bool LogManager::show_finance(int cnt) {
  if (!umptr->has_jur(USER::root)) return false;
  if (cnt == 0) {
    std::cout << '\n';
  }
  else {
    if (cnt > cnt_finance_log()) return false;
    read_finance_log(cnt);
  }
  return true;
}
bool LogManager::report_log() {
  if (!umptr->has_jur(USER::root)) return false;
  read_log();
  return true;
}
bool LogManager::report_employee() {
  if (!umptr->has_jur(USER::root)) return false;
  read_employee();
  return true;
}
bool LogManager::report_finance() {
  if (!umptr->has_jur(USER::root)) return false;
  read_finance_diagram();
  return true;
}
}  // namespace LOG