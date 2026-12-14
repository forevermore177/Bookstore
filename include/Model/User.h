#pragma once
#include <iostream>
#include <vector>
namespace USER {
enum status { root = 7, employee = 3, customer = 1, visitor = 0, nonentity = -1 };
class user {
private:
  char UserID[31];
  char Password[31];
  char Username[31];
  status Priviledge;

public:
  user();
  user(const char[], const char[], const char[], status p = customer);
  // check whether the passwd is right
  bool check_enter(const char[]);
  void change_password(const char[]);
  status priviledgeis();
  friend bool operator>(const user&, const user&);
  friend bool operator==(const user&, const user&);
  friend std::string get_idx(const user&);
};
bool operator>(const user&, const user&);
bool operator==(const user&, const user&);
std::string get_idx(const user&);

class login {
public:
  char UserID[31];
  status priv = nonentity;
  char ISBN[21];
  login();
};

class LoginStack {
private:
  int login_number;
  std::vector<login> stack;

public:
  LoginStack();
  int login_number_is();
  void logout();
  login& cur();
  void push_back(const login&);
  void pop_back();
  status cur_priviledge();
  bool is_login(const char[]);
  // when the isbn of the book changes, the login stack should also change.
  void update(const char[], const char[]);
};
}  // namespace USER