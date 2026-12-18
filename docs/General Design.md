# Outline
## Prelude
### Project
- Name: Bookstore
- Contributor: gyc

### Overview
1. **Functions**
This bookstore management system supports multi-level user accounts (visitor, customer, employee, and manager), nested login sessions, and full CRUD operations *(create, read, update, delete)* on book inventory. The system enables book searching, purchasing, modification, and importing with financial tracking. It also provides logging and financial reporting features for the super administrator. 
2. **Main body logic**
The system runs a command loop reading stdin until EOF or `quit`/`exit`. It maintains a *login stack* for nested sessions: `su` pushes a user, `logout` pops. The top user's privilege determines command access ({7}, {3}, {1}, {0}). All data is stored in files – accounts, books, and financial logs. On first run, the root account (`root`/`sjtu`, privilege 7) is initialized. Invalid commands output `Invalid\n`. Specific core commands: `su`, `logout`, `register`, `useradd`, `delete`, `passwd`, `show`, `buy`, `select`, `modify`, `import`, `show finance`, `log`, `report finance`, `report employee`,etc.
# Repository Structure
## Code structure
```txt
/include
├──Utils/
│    ├──Common.h
│    ├──Tokens.h
│    └──Parser.h
├──Model/
│    ├──Log.h
│    ├──User.h
│    └──Book.h
├──Dao/
│    ├──FileManager.h
│    ├──Block.hpp
│    └──Memory.hpp
└──Service/
     ├──UserManager.h
     ├──BookManager.h
     └──LogManager.h

/src
├──main.cpp
├──Utils/
│    ├──Common.cpp
│    ├──Tokens.cpp
│    └──Parser.cpp
├──Model/
│    ├──User.cpp
│    ├──Book.cpp
│    └──Log.cpp
├──Dao/
│    └──FileManager.cpp
└──Service/
     ├──UserManager.cpp
     ├──BookManager.cpp
     └──LogManager.cpp
```

# Functional Structure
The program is layered into **Utils**, **Model**, **Dao** and **Service**, with `main.cpp` as the dispatcher. Data flows downward (`main` → Service → Dao → files) and results flow back up. Each module is described below by its responsibility, its classes / structs, and its external interface.

## Utils layer
### Common (`include/Utils/Common.h`, `src/Utils/Common.cpp`)
- **Responsibility**: dependency-free shared helpers — fixed-size C-string operations, money conversion/printing in cents, keyword splitting, error output, and generic binary search over an index.
- **Classes / structs**: none; all members are free functions or function templates in namespace `BOOKSTORE`.
- **External interface**:
  - `void ErrorMessage();`
  - `void char_init(int, char[]); void char_copy(int, char[], const char[]); bool char_identity_check(const char[], const char[]);`
  - `void char_tos(std::string&, const char[]); void s_tochar(int, char[], const std::string&); std::string ctos(const char[]);`
  - `void float_print(const long long&); void float_to_ll(const std::string&, long long&); std::string ll_to_float(const long long&);` (money is stored as an integer number of cents; `ll_to_float` formats cents back to a string for finance reports)
  - `std::vector<std::string> keyword_nizer(const std::string&);` (splits `a|b|c`)
  - `template<class T, class G> int bin_answer(int, int, const T&, G)`, `bin_search_l`, `bin_search_r` — search an index through a getter callback; `l` returns the last index strictly smaller than the key, `r` the last index not greater than it, both returning `beg - 1` when absent.

### Tokens (`include/Utils/Tokens.h`, `src/Utils/Tokens.cpp`)
- **Responsibility**: split one input line into space-separated tokens, reject tab / carriage return, and classify the first token into a command type.
- **Classes / structs**:
  - `enum TokenType` — all commands plus `NONE` (illegal) and `EMPTY` (blank line).
  - `class TokenStream` — holds `tokens`, a cursor `cur` and `first_token`.
- **External interface**: `TokenStream(const std::string&)`, `size_t sizeis() const`, `std::string peek()`.

### Parser (`include/Utils/Parser.h`, `src/Utils/Parser.cpp`)
- **Responsibility**: grammar and character-set validation only; it does not check business rules. On failure it prints `Invalid` and returns a `ParsedLine` whose `type` is `NONE`, so `main` skips it without printing again.
- **Classes / structs**:
  - `struct ParsedLine` — `type`, `args`, `optional_arg[5]` (ISBN / name / author / keyword / price) and `keywords`.
  - `struct Rules` — `mincnt`, `maxcnt` (`-1` means variadic, used by `modify`) and a list of check functions.
  - a `std::unordered_map<TokenType, Rules>` binding each command to its rule.
- **External interface**: `ParsedLine Parse(TokenStream&)` and the checks `is_UID_or_PWD`, `is_Uname`, `is_ISBN`, `is_valid_keyword`, `is_book_search`, `is_book_show_arg`, `is_book_modify_arg`, `is_number`, `is_price`, `is_privilege`.

## Model layer
### User (`include/Model/User.h`, `src/Model/User.cpp`)
- **Responsibility**: value types for accounts and for nested-login state.
- **Classes / structs**:
  - `enum status` — `root(7)`, `employee(3)`, `customer(1)`, `visitor(0)`, `nonentity(-1)`.
  - `class user` — `UserID[31]`, `Password[31]`, `Username[31]`, `Priviledge`; `get_idx` returns `UserID`, used as the file key.
  - `class login` — one stack frame: `UserID[31]`, `priv`, `ISBN[21]` (the book selected at that login level).
  - `class LoginStack` — `login_number` plus `std::vector<login> stack`.
- **External interface**: `user` — `check_enter`, `change_password`, `priviledgeis`, `operator>`, `operator==`, `get_idx`; `login` — default constructor; `LoginStack` — `login_number_is`, `cur`, `push_back`, `pop_back`, `cur_priviledge`, `is_login`, `update(oldISBN, newISBN)` (propagates an ISBN change to every selected frame).

### Book (`include/Model/Book.h`, `src/Model/Book.cpp`)
- **Responsibility**: value types for books and for inverted search entries.
- **Classes / structs**:
  - `class book` — `ISBN[21]`, `BookName[61]`, `Author[61]`, `Keyword[61]`, `long long Storage`, `long long Price` (cents); `get_idx` returns ISBN.
  - `class search` — one inverted-index entry `(mode, index, ISBN)`; `mode` is `'0'`/`'1'`/`'2'` for name/author/keyword and `'3'` is the invalid default; `get_idx` returns `mode + index`, while `operator>` breaks ties by ISBN.
- **External interface**: `book` — `print()`, `buy(int) -> long long`, `import(int) -> long long`, `modify_char(int, const char[])`, `modify_price(const char[])`, `nonentity()`, getters `isbn/name/author/keyword`, `operator>`, `operator==`, `get_idx`; `search` — constructor `(char, const char[], const char[])`, `isbn()`, `operator>`, `operator==`, `get_idx`.

### Log (`include/Model/Log.h`, `src/Model/Log.cpp`)
- **Responsibility**: value type for one audit-trail record, stored in all three report files.
- **Classes / structs**:
  - `class log` — `who` (a `USER::status`), `UserID[31]`, `what[200]` (free-text description). The default constructor yields a `nonentity` record whose `valid()` is false; finance records embed a tab inside `what` to separate the operation from the amount.
- **External interface**: `log()`, `log(USER::status, const char[], const std::string&)`, `valid()`, `print()` (prints `who`, `UserID`, `what` separated by tabs).

## Dao layer
### Memory (`include/Dao/Memory.hpp`)
- **Responsibility**: raw binary file I/O. `MemoryRiver<T>` stores a 4-byte count header followed by records of `sizeof(T)`, with random read/write/update and buffered Insert/Delete.
- **Classes / structs**: `template<class T> class MemoryRiver`.
- **External interface**: `read_cnt_`, `write_cnt_`, `read`, `write`, `update`, `Insert`, `Delete`, `write_pos`.

### Block (`include/Dao/Block.hpp`)
- **Responsibility**: a two-level block index built on `MemoryRiver`. A 16 KB `block<T>` holds many records; `SuperFile` keeps one index entry per data block in a separate `MemoryRiver` and resolves a key with `bin_search_l` / `bin_search_r` to cover a whole key range. This is the version currently in use.
- **Classes / structs**:
  - `template<size_t maxlen> class idx_loc` — `{ char idx[maxlen]; long location; }`, an index entry.
  - `template<class T> class block` — `{ int volume; T data[...]; char padding[...]; }`, fixed 16 KB, kept sorted by `operator>`.
  - `template<class T, size_t maxlen> class SuperFile` — owns `idx_file` and `data_file`.
- **External interface**: `SuperFile` — `insert_`, `find_` (returns `std::vector<T>`), `modify_`, `delete_`, `print_all`, and `all()` (returns every record as a `std::vector<T>`). `T` must provide `get_idx(T)`, `operator>`, `operator==`, and `print()` for `print_all`.

### FileManager (`include/Dao/FileManager.h`, `src/Dao/FileManager.cpp`)
- **Responsibility**: the only module that knows file names. It exposes a flat facade so the Service layer never touches `SuperFile` directly. A private `class FileManager` in the `.cpp` owns seven rivers through one global instance `BOOKSTORE::FM`: `idx_user`/`data_user`, `idx_book`/`data_book`, `idx_search`/`data_search`, `log_finance`, plus three `MemoryRiver<LOG::log>` reports (`report_finance`, `report_employee`, `report_log`).
- **Classes / structs**: internal `class FileManager` (not visible in the header).
- **External interface** (free functions grouped by namespace):
  - `USER`: `find_user`, `add_user`, `modify_user`, `delete_user`.
  - `BOOK`: `find_book`, `add_book`, `modify_book`, `delete_book`, `print_all_books`, `get_ISBN(int mode, const char[])`, `add_search`, `delete_search`.
  - `LOG`: `add_finance_log(long long)`, `cnt_finance_log()`, `read_finance_log(int)` (the `show finance` summary); `record_finance`, `record_employee`, `record_log` append a `log` to the corresponding report river; `read_finance_diagram`, `read_employee`, `read_log` print those reports by scanning records up to `write_pos()`.

## Service layer
### UserManager (`include/Service/UserManager.h`, `src/Service/UserManager.cpp`)
- **Responsibility**: account business rules and the login stack; owns a `LoginStack stack_`.
- **External interface**: `has_jur`, `empty`, `login_`, `logout_`, `register_`, `changepwd_`, `adduser_`, `delete_`, the selected-book helpers `select_book`, `selected`, `select_what`, `update`, and `cur_user()` (the top login frame, used for the operator ID in logs). Account operations also emit operation/employee log records on success.

### BookManager (`include/Service/BookManager.h`, `src/Service/BookManager.cpp`)
- **Responsibility**: book business rules; holds `USER::UserManager* umptr` for privilege checks and for the selected book. Successful `search`, `buy`, `modify` and `import` also emit operation / employee logs; `buy` and `import` append a signed amount to the finance log.
- **External interface**: `search(int mode, const char[] = {})` (`mode` 0 = all, 1 = by ISBN, 2/3/4 = by name/author/keyword), `buy`, `select`, `modify(int mode, const char[])` (`mode` 0..4 = ISBN/name/author/keyword/price), `import(int, long long)`.

### LogManager (`include/Service/LogManager.h`, `src/Service/LogManager.cpp`)
- **Responsibility**: finance queries and the three root-only self-defined reports; also holds `umptr` for the privilege check. `show_finance` handles `Count` (0 prints a blank line; an over-large `Count` fails); the report commands delegate to the `read_*` facade functions.
- **External interface**: `show_finance(int)`, `report_log()`, `report_finance()`, `report_employee()`.

## Dispatcher (`src/main.cpp`)
- **Responsibility**: construct the three managers, create `root`/`sjtu` on first run, then loop on `getline`: `TokenStream` → `Parse` → `switch (ParsedLine::type)` → manager call; a `false` result prints `Invalid`. `quit` / `exit` end the loop.

# Data Storage
## Book
### "idx_Book"
- structure
`[cnt]`
`[block]...[block]`
- block
`[ISBN, index in "Book"]`
- remark
ISBN is sorted
### "Book"
- structure
`[block]...[block]`
`[block]`=`[v][book]...[book]`
- remark
exactly the class "book"
### "idx_search"
- structure
`[cnt]`
`[block]...[block]`
- block
`[{0,bookname}|{1,author}|{2,keyword}, index in "search"]`
### "search"
- structure
`[block]...[block]`
- block
`[{0,bookname}|{1,author}|{2,keyword}, index in "Book"]`


## Log
### "log_finance"
- structure
`[deal_count]`
`[log_finance]` * deal_count
### "log_employee"
`[log_employee]`
### "log_"
`[log_]`
## User
### "idx_User"
- structure
`[cnt]`
`[userID, index in "User"]` 
- remark
userID is sorted
### "User"
- structure
`[block]...[block]`
`[block]=[v][user]...[user]`
- remark
exactly the class "user"
