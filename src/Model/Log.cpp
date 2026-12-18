#include "../../include/Model/Log.h"

#include "../../include/Utils/Common.h"
namespace LOG {
log::log() {
  who = USER::nonentity;
  BOOKSTORE::char_init(31, UserID);
  BOOKSTORE::char_init(200, what);
}
log::log(USER::status p, const char uid[], const std::string& s) : who(p) {
  BOOKSTORE::char_copy(31, UserID, uid);
  BOOKSTORE::s_tochar(200, what, s);
}
bool log::valid() {
  return who != USER::nonentity;
}
void log::print() {
  std::cout << who << '\t' << BOOKSTORE::ctos(UserID) << '\t' << BOOKSTORE::ctos(what) << '\n';
}
}  // namespace LOG