# Business Process Diagram
<img src="img/process.png" width = 1000 alt = "icon">

# Data Flow Diagram
<img src="img/data flow.png" width = 1000 alt = "icon"> 

# Data Dictionary
## data stream

| Command                  | From | Content | To |
| ------------------------ | ---- | ------- | -- |
| Register in              | visitor's' input | id, username, password | Account information|
| Log in                   | input | id, password | system |
| Log in                   | Account information | id, username, password | system |
| Log in                   | system | state, (welcome message) | terminal |
| Search books             | customer's input | ISBN/bookname/author/keyword | Book information |
| Search books             | Book information | find_or_not, (ISBN,bookname,author,price,inventory) | terminal |
| Buy books                | customer's input | ISBN, quantity | book information; Income |
| Buy books                | book information | state,(cost) | book terminal |
| Income                   | customer's input, state | ISBN, quantity | finance information |
| Create accounts          | employee's input | id, username, password | Account information |
| Modify                   | employee's input | ISBN, change_information(author, price)| book information |
| Register books           | employee's input | ISBN,bookname,author,price | book information |
| Add books                | employee's input | ISBN, quantity | Register books; Expense|
| Expense                  | Add books | ISBN, quantity | finance information |
| Add work logs            | commands of employees | command-content | employee information |
| View income and expenses | manager's input | op(ISBN, date, topK) | finance information |
| View income and expenses | finance information | op(ISBN, date, topK), result | terminal |
| View system logs         | manager's input | type, date | system logs |
| View system logs         | system logs | command-content | terminal |
| View work logs           | manager's input | type, date, employee id | employee information |
| View work logs           | employee information | command-content | terminal |
| Add employees            | manager's input | id, username, password | employee information |
| Add system logs          | **all** commands | command-content | system logs |

## file stream
### Account information

id, username, password, user_type

### Book information

ISBN, bookname, author, price, inventory

### Finance information

ISBN, price, quantity(+: expense; -: income)

### Employee information

id, logs

### System logs

logs(id, command, content, date)

# Functional Description
The system supports data storage and nested login.For each command, the system uses the account that logged in most recently as the current user.

## For visitors

- Register a new account by providing an ID, username, and password.
- Log in to an existing account.

## For customers

- Log in.
- Search for books by entering an ISBN, book name, author, or keyword. The system returns the matching book information, including ISBN, book name, author, price, and inventory.
- Buy books by entering the ISBN and the quantity required.Receive the result of the purchase and the relevant cost information.

## For employees

- Log in.
- Create accounts for customers who register offline.
- Register new books when new books arrive.
- Modify book information, such as the author or price.
- Add books to the inventory.
- Have their operations recorded in the work logs and system logs.

## For managers

- Log in.
- Add employees by creating a new employee account or changing an existing user's account type to an employee account.
- View expenses and incomes and filter the information by book, date, TopK, or other supported conditions.
- View employees' work logs.
- View system logs.

# User Interaction Design

Users interact with the system by entering commands and the required information through the terminal. The system then displays the corresponding results or status messages in the terminal. If the input is invalid, the system displays an error message.

## For Visitors

### Register in

**Input:** id, username, password, and password confirmation.
**Output:** Registration status

### Log in

**Input:** id, password
**Output:** Login status and welcome message(if successful)

## For Customers

### Log in

**Input:** id, password
**Output:** Login status and welcome message(if successful)

### Search books

**Input:** ISBN, book name, author, or keyword
**Output:** Whether a matching book is found. If found, display ISBN, book name, author, price, and inventory.

### Buy books

**Input:** ISBN and quantity
**Output:** Purchase status and cost information

## For Employees

### Log in

**Input:** id, password
**Output:** Login status and welcome message(if successful)

### Create accounts

**Input:** Customer id, username, password
**Output:** Account creation status

### Register books

**Input:** ISBN, book name, author, price
**Output:** Book registration status

### Modify

**Input:** ISBN and the information to be modified, such as author or price
**Output:** Modification status

### Add books

**Input:** ISBN and quantity
**Output:** Inventory update status

## For Managers

### Log in

**Input:** id, password
**Output:** Login status and welcome message(if successful)

### Add employees

**Input:** Employee id, username, password, or an existing user ID whose account type should be changed
**Output:** Employee account status

### View income and expenses

**Input:** Search conditions such as ISBN, date, or TopK
**Output:** Matching income and expense information

### View work logs

**Input:** Employee id, date, or log type
**Output:** Matching employee work logs

### View system logs

**Input:** Date or log type
**Output:** Matching system logs
