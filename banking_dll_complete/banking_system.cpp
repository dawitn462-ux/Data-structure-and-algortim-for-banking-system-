#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <limits>
#include <utility>

using namespace std;

// ============================================================
// PART A — NODE DEFINITIONS AND DLL FOUNDATION
// Money is stored in cents/minor units, not floating point.
// ============================================================

struct AccountNode {
    int accountNumber;
    string customerName;
    string password; // DEMO ONLY: production systems must hash passwords.
    long long balance;
    bool active;
    AccountNode* prev;
    AccountNode* next;

    AccountNode(int number, const string& name,
                const string& pass, long long openingBalance)
        : accountNumber(number), customerName(name), password(pass),
          balance(openingBalance), active(true), prev(nullptr), next(nullptr) {}
};

struct TransactionNode {
    int transactionID;
    int fromAccount;
    int toAccount;
    string type;
    long long amount;
    string note;
    TransactionNode* prev;
    TransactionNode* next;

    TransactionNode(int id, int from, int to, const string& transactionType,
                    long long value, const string& details)
        : transactionID(id), fromAccount(from), toAccount(to),
          type(transactionType), amount(value), note(details),
          prev(nullptr), next(nullptr) {}
};

string moneyText(long long cents) {
    ostringstream out;
    out << (cents / 100) << "." << setw(2) << setfill('0')
        << (cents % 100);
    return out.str();
}

bool readPositiveInt(const string& prompt, int& value) {
    cout << prompt;
    if (!(cin >> value)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid number.\n";
        return false;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return true;
}

bool readMoney(const string& prompt, long long& cents) {
    cout << prompt << " (example 125.50): ";
    string input;
    getline(cin, input);
    if (input.empty() || input[0] == '-') return false;

    size_t dot = input.find('.');
    string whole = (dot == string::npos) ? input : input.substr(0, dot);
    string fraction = (dot == string::npos) ? "" : input.substr(dot + 1);

    if (whole.empty()) whole = "0";
    if (fraction.size() > 2) return false;
    if (fraction.empty()) fraction = "00";
    if (fraction.size() == 1) fraction += "0";

    for (char c : whole) if (c < '0' || c > '9') return false;
    for (char c : fraction) if (c < '0' || c > '9') return false;

    try {
        long long units = stoll(whole);
        long long minor = stoll(fraction);
        if (units > (numeric_limits<long long>::max() - minor) / 100)
            return false;
        cents = units * 100 + minor;
        return true;
    } catch (...) {
        return false;
    }
}

class AccountDLL {
private:
    AccountNode* head;
    AccountNode* tail;

    // Part E: merge two account chains by ascending balance.
    AccountNode* mergeByBalance(AccountNode* left, AccountNode* right) {
        if (!left) {
            if (right) right->prev = nullptr;
            return right;
        }
        if (!right) {
            left->prev = nullptr;
            return left;
        }

        AccountNode* result = nullptr;

        if (left->balance <= right->balance) {
            result = left;
            result->next = mergeByBalance(left->next, right);
        } else {
            result = right;
            result->next = mergeByBalance(left, right->next);
        }

        result->prev = nullptr;
        if (result->next) result->next->prev = result;
        return result;
    }

    AccountNode* mergeSortByBalance(AccountNode* first) {
        if (!first || !first->next) {
            if (first) first->prev = nullptr;
            return first;
        }

        AccountNode* slow = first;
        AccountNode* fast = first->next;

        while (fast && fast->next) {
            slow = slow->next;
            fast = fast->next->next;
        }

        AccountNode* right = slow->next;
        slow->next = nullptr;
        if (right) right->prev = nullptr;

        AccountNode* leftSorted = mergeSortByBalance(first);
        AccountNode* rightSorted = mergeSortByBalance(right);

        return mergeByBalance(leftSorted, rightSorted);
    }

    void refreshTail() {
        tail = head;
        if (!tail) return;
        while (tail->next) tail = tail->next;
    }

public:
    AccountDLL() : head(nullptr), tail(nullptr) {}

    ~AccountDLL() { clear(); }

    AccountNode* getHead() const { return head; }
    AccountNode* getTail() const { return tail; }

    bool isEmpty() const { return head == nullptr; }

    // PART B — INSERTION

    void insertBeginning(AccountNode* node) {
        if (!node) return;
        node->prev = nullptr;
        node->next = head;

        if (head) head->prev = node;
        else tail = node;

        head = node;
    }

    void insertEnd(AccountNode* node) {
        if (!node) return;
        node->next = nullptr;
        node->prev = tail;

        if (tail) tail->next = node;
        else head = node;

        tail = node;
    }

    bool insertAfter(AccountNode* target, AccountNode* node) {
        if (!target || !node) return false;

        node->prev = target;
        node->next = target->next;

        if (target->next) target->next->prev = node;
        else tail = node;

        target->next = node;
        return true;
    }

    bool insertBefore(AccountNode* target, AccountNode* node) {
        if (!target || !node) return false;

        node->next = target;
        node->prev = target->prev;

        if (target->prev) target->prev->next = node;
        else head = node;

        target->prev = node;
        return true;
    }

    bool insertAtPosition(int position, AccountNode* node) {
        if (!node || position < 1) return false;
        if (position == 1) {
            insertBeginning(node);
            return true;
        }

        AccountNode* current = head;
        int index = 1;

        while (current && index < position) {
            current = current->next;
            ++index;
        }

        if (!current) {
            if (index == position) {
                insertEnd(node);
                return true;
            }
            return false;
        }

        return insertBefore(current, node);
    }

    // PART C — SEARCH, TRAVERSAL, UPDATE, COUNT

    AccountNode* search(int number) const {
        AccountNode* current = head;
        while (current) {
            if (current->accountNumber == number) return current;
            current = current->next;
        }
        return nullptr;
    }

    void displayForward(bool activeOnly = false) const {
        AccountNode* current = head;
        if (!current) {
            cout << "No accounts found.\n";
            return;
        }

        while (current) {
            if (!activeOnly || current->active) {
                cout << "Account: " << current->accountNumber
                     << " | Name: " << current->customerName
                     << " | Balance: " << moneyText(current->balance)
                     << " | Status: " << (current->active ? "Active" : "Closed")
                     << '\n';
            }
            current = current->next;
        }
    }

    void displayBackward() const {
        AccountNode* current = tail;
        if (!current) {
            cout << "No accounts found.\n";
            return;
        }

        while (current) {
            cout << "Account: " << current->accountNumber
                 << " | Name: " << current->customerName
                 << " | Balance: " << moneyText(current->balance)
                 << " | Status: " << (current->active ? "Active" : "Closed")
                 << '\n';
            current = current->prev;
        }
    }

    bool updateName(int number, const string& newName) {
        AccountNode* account = search(number);
        if (!account || newName.empty()) return false;
        account->customerName = newName;
        return true;
    }

    int countAll() const {
        int count = 0;
        AccountNode* current = head;
        while (current) {
            ++count;
            current = current->next;
        }
        return count;
    }

    int countActive() const {
        int count = 0;
        AccountNode* current = head;
        while (current) {
            if (current->active) ++count;
            current = current->next;
        }
        return count;
    }

    long long totalActiveBalance() const {
        long long total = 0;
        AccountNode* current = head;
        while (current) {
            if (current->active) total += current->balance;
            current = current->next;
        }
        return total;
    }

    // PART D — DELETION

    bool deleteKnownNode(AccountNode* node) {
        if (!node) return false;

        if (node->prev) node->prev->next = node->next;
        else head = node->next;

        if (node->next) node->next->prev = node->prev;
        else tail = node->prev;

        delete node;
        return true;
    }

    bool deleteByNumber(int number) {
        return deleteKnownNode(search(number));
    }

    // PART E — MERGE SORT AND REVERSE

    void sortByBalanceAscending() {
        head = mergeSortByBalance(head);
        refreshTail();
    }

    void reverse() {
        AccountNode* current = head;
        while (current) {
            AccountNode* oldPrev = current->prev;
            current->prev = current->next;
            current->next = oldPrev;
            current = current->prev;
        }
        swap(head, tail);
    }

    // PART G — FILE PERSISTENCE

    bool saveToFile(const string& filename) const {
        ofstream file(filename);
        if (!file) return false;

        AccountNode* current = head;
        while (current) {
            // Quoted strings allow spaces in customer names/passwords.
            file << current->accountNumber << ' '
                 << quoted(current->customerName) << ' '
                 << quoted(current->password) << ' '
                 << current->balance << ' '
                 << current->active << '\n';
            current = current->next;
        }
        return file.good();
    }

    bool loadFromFile(const string& filename) {
        ifstream file(filename);
        if (!file) return false;

        clear();

        int number;
        string name, pass;
        long long balance;
        bool active;

        while (file >> number >> quoted(name) >> quoted(pass)
                    >> balance >> active) {
            if (number <= 0 || balance < 0 || search(number)) continue;

            AccountNode* node = new AccountNode(number, name, pass, balance);
            node->active = active;
            insertEnd(node);
        }
        return true;
    }

    void clear() {
        AccountNode* current = head;
        while (current) {
            AccountNode* nextNode = current->next;
            delete current;
            current = nextNode;
        }
        head = nullptr;
        tail = nullptr;
    }
};

class TransactionDLL {
private:
    TransactionNode* head;
    TransactionNode* tail;

    TransactionNode* mergeByAmount(TransactionNode* left,
                                   TransactionNode* right) {
        if (!left) {
            if (right) right->prev = nullptr;
            return right;
        }
        if (!right) {
            left->prev = nullptr;
            return left;
        }

        TransactionNode* result = nullptr;
        if (left->amount <= right->amount) {
            result = left;
            result->next = mergeByAmount(left->next, right);
        } else {
            result = right;
            result->next = mergeByAmount(left, right->next);
        }

        result->prev = nullptr;
        if (result->next) result->next->prev = result;
        return result;
    }

    TransactionNode* mergeSort(TransactionNode* first) {
        if (!first || !first->next) {
            if (first) first->prev = nullptr;
            return first;
        }

        TransactionNode* slow = first;
        TransactionNode* fast = first->next;

        while (fast && fast->next) {
            slow = slow->next;
            fast = fast->next->next;
        }

        TransactionNode* right = slow->next;
        slow->next = nullptr;
        if (right) right->prev = nullptr;

        return mergeByAmount(mergeSort(first), mergeSort(right));
    }

    void refreshTail() {
        tail = head;
        if (!tail) return;
        while (tail->next) tail = tail->next;
    }

public:
    TransactionDLL() : head(nullptr), tail(nullptr) {}
    ~TransactionDLL() { clear(); }

    void add(int id, int from, int to, const string& type,
             long long amount, const string& note) {
        TransactionNode* node =
            new TransactionNode(id, from, to, type, amount, note);

        node->prev = tail;
        if (tail) tail->next = node;
        else head = node;
        tail = node;
    }

    TransactionNode* search(int id) const {
        TransactionNode* current = head;
        while (current) {
            if (current->transactionID == id) return current;
            current = current->next;
        }
        return nullptr;
    }

    void displayForAccount(int accountNumber) const {
        bool found = false;
        TransactionNode* current = head;

        while (current) {
            if (current->fromAccount == accountNumber ||
                current->toAccount == accountNumber) {
                cout << "Transaction ID: " << current->transactionID
                     << " | Type: " << current->type
                     << " | From: " << current->fromAccount
                     << " | To: " << current->toAccount
                     << " | Amount: " << moneyText(current->amount)
                     << " | Note: " << current->note << '\n';
                found = true;
            }
            current = current->next;
        }

        if (!found) cout << "No transactions found for this account.\n";
    }

    void displayAll() const {
        TransactionNode* current = head;
        if (!current) {
            cout << "No transactions recorded.\n";
            return;
        }
        while (current) {
            cout << "ID: " << current->transactionID
                 << " | " << current->type
                 << " | From: " << current->fromAccount
                 << " | To: " << current->toAccount
                 << " | Amount: " << moneyText(current->amount)
                 << " | " << current->note << '\n';
            current = current->next;
        }
    }

    void sortByAmount() {
        head = mergeSort(head);
        refreshTail();
    }

    bool saveToFile(const string& filename) const {
        ofstream file(filename);
        if (!file) return false;

        TransactionNode* current = head;
        while (current) {
            file << current->transactionID << ' '
                 << current->fromAccount << ' '
                 << current->toAccount << ' '
                 << quoted(current->type) << ' '
                 << current->amount << ' '
                 << quoted(current->note) << '\n';
            current = current->next;
        }
        return file.good();
    }

    bool loadFromFile(const string& filename) {
        ifstream file(filename);
        if (!file) return false;

        clear();

        int id, from, to;
        string type, note;
        long long amount;

        while (file >> id >> from >> to >> quoted(type)
                    >> amount >> quoted(note)) {
            if (id > 0 && amount >= 0 && !search(id))
                add(id, from, to, type, amount, note);
        }
        return true;
    }

    void clear() {
        TransactionNode* current = head;
        while (current) {
            TransactionNode* nextNode = current->next;
            delete current;
            current = nextNode;
        }
        head = nullptr;
        tail = nullptr;
    }
};

// ============================================================
// PART F + G — BANKING APPLICATION AND VALIDATION
// ============================================================

class Bank {
private:
    AccountDLL accounts;
    TransactionDLL transactions;
    int nextTransactionID;

    void record(int from, int to, const string& type,
                long long amount, const string& note) {
        transactions.add(nextTransactionID++, from, to, type, amount, note);
    }

public:
    Bank() : nextTransactionID(1) {}

    bool registerCustomer(int number, const string& name,
                          const string& password, long long openingBalance) {
        if (number <= 0 || name.empty() || password.empty() ||
            openingBalance < 0 || accounts.search(number)) {
            cout << "Registration rejected: invalid or duplicate details.\n";
            return false;
        }

        accounts.insertEnd(new AccountNode(number, name, password, openingBalance));
        if (openingBalance > 0)
            record(number, number, "OPENING_DEPOSIT", openingBalance,
                   "Opening balance");
        cout << "Customer registered successfully.\n";
        return true;
    }

    AccountNode* login(int number, const string& password) {
        AccountNode* account = accounts.search(number);
        if (!account || !account->active || account->password != password) {
            cout << "Login failed.\n";
            return nullptr;
        }
        cout << "Login successful. Welcome, " << account->customerName << ".\n";
        return account;
    }

    bool deposit(int number, long long amount) {
        AccountNode* account = accounts.search(number);
        if (!account || !account->active || amount <= 0 ||
            account->balance > numeric_limits<long long>::max() - amount) {
            cout << "Deposit rejected.\n";
            return false;
        }

        account->balance += amount;
        record(number, number, "DEPOSIT", amount, "Cash deposit");
        cout << "Deposit successful. New balance: "
             << moneyText(account->balance) << '\n';
        return true;
    }

    bool withdraw(int number, long long amount) {
        AccountNode* account = accounts.search(number);
        if (!account || !account->active || amount <= 0 ||
            account->balance < amount) {
            cout << "Withdrawal rejected: check account and available balance.\n";
            return false;
        }

        account->balance -= amount;
        record(number, number, "WITHDRAWAL", amount, "Cash withdrawal");
        cout << "Withdrawal successful. New balance: "
             << moneyText(account->balance) << '\n';
        return true;
    }

    bool transfer(int from, int to, long long amount) {
        AccountNode* sender = accounts.search(from);
        AccountNode* receiver = accounts.search(to);

        // Complete all validations before changing either balance.
        if (!sender || !receiver || !sender->active || !receiver->active ||
            sender == receiver || amount <= 0 || sender->balance < amount ||
            receiver->balance > numeric_limits<long long>::max() - amount) {
            cout << "Transfer rejected: check accounts, amount, and balance.\n";
            return false;
        }

        // In-memory demonstration: after validation, update both sides.
        // A real bank must perform this inside one database transaction.
        sender->balance -= amount;
        receiver->balance += amount;
        record(from, to, "TRANSFER", amount, "Account-to-account transfer");

        cout << "Transfer successful.\n";
        return true;
    }

    void showBalance(int number) {
        AccountNode* account = accounts.search(number);
        if (!account) {
            cout << "Account not found.\n";
            return;
        }
        cout << "Account: " << number
             << " | Balance: " << moneyText(account->balance)
             << " | Status: " << (account->active ? "Active" : "Closed") << '\n';
    }

    void updateCustomerName(int number, const string& name) {
        if (accounts.updateName(number, name))
            cout << "Customer name updated.\n";
        else
            cout << "Update failed.\n";
    }

    void closeAccount(int number) {
        AccountNode* account = accounts.search(number);
        if (!account) {
            cout << "Account not found.\n";
            return;
        }
        if (!account->active) {
            cout << "Account is already closed.\n";
            return;
        }
        if (account->balance != 0) {
            cout << "Account must have zero balance before closure.\n";
            return;
        }

        account->active = false;
        record(number, number, "ACCOUNT_CLOSED", 0, "Account deactivated");
        cout << "Account deactivated. Historical record retained.\n";
    }

    void accountHistory(int number) {
        if (!accounts.search(number)) {
            cout << "Account not found.\n";
            return;
        }
        transactions.displayForAccount(number);
    }

    void findTransaction(int id) {
        TransactionNode* transaction = transactions.search(id);
        if (!transaction) {
            cout << "Transaction not found.\n";
            return;
        }

        cout << "ID: " << transaction->transactionID
             << " | Type: " << transaction->type
             << " | From: " << transaction->fromAccount
             << " | To: " << transaction->toAccount
             << " | Amount: " << moneyText(transaction->amount)
             << " | Note: " << transaction->note << '\n';
    }

    void statistics() {
        cout << "All account records: " << accounts.countAll() << '\n';
        cout << "Active accounts: " << accounts.countActive() << '\n';
        cout << "Total active balances: "
             << moneyText(accounts.totalActiveBalance()) << '\n';
    }

    void displayAccounts() { accounts.displayForward(); }
    void displayAccountsBackward() { accounts.displayBackward(); }
    void displayActiveAccounts() { accounts.displayForward(true); }
    void displayTransactions() { transactions.displayAll(); }

    void rankByBalance() {
        accounts.sortByBalanceAscending();
        cout << "Accounts sorted by balance (lowest to highest).\n";
        accounts.displayForward();
    }

    void reverseAccountOrder() {
        accounts.reverse();
        cout << "Account list reversed.\n";
    }

    void sortTransactionsByAmount() {
        transactions.sortByAmount();
        cout << "Transactions sorted by amount (lowest to highest).\n";
    }

    void deleteAccountForPractice(int number) {
        AccountNode* account = accounts.search(number);
        if (!account) {
            cout << "Account not found.\n";
            return;
        }
        if (account->active || account->balance != 0) {
            cout << "For safety, only an inactive zero-balance account can be physically deleted in this demo.\n";
            return;
        }
        if (accounts.deleteByNumber(number))
            cout << "Account node deleted. Do not use physical deletion for real financial records.\n";
    }

    void save() {
        bool a = accounts.saveToFile("accounts.txt");
        bool t = transactions.saveToFile("transactions.txt");
        if (a && t) cout << "Data saved to accounts.txt and transactions.txt.\n";
        else cout << "Could not save one or more files.\n";
    }

    void load() {
        bool a = accounts.loadFromFile("accounts.txt");
        bool t = transactions.loadFromFile("transactions.txt");
        if (a && t) {
            int maxID = 0;
            // Find the largest ID by checking sequential IDs from 1 until absent
            // is not sufficient for gaps, so scan the transaction DLL via IDs
            // is handled by the nextTransactionID adjustment below using file scan.
            ifstream file("transactions.txt");
            int id, from, to;
            string type, note;
            long long amount;
            while (file >> id >> from >> to >> quoted(type) >> amount >> quoted(note))
                if (id > maxID) maxID = id;
            nextTransactionID = maxID + 1;
            cout << "Data loaded.\n";
        } else {
            cout << "Could not load one or more files (files may not exist yet).\n";
        }
    }
};

void showMenu() {
    cout << "\n========== DLL BANKING SYSTEM ==========\n"
         << "1. Register customer\n"
         << "2. Login\n"
         << "3. Deposit\n"
         << "4. Withdraw\n"
         << "5. Transfer\n"
         << "6. Show account balance\n"
         << "7. Search/display account\n"
         << "8. Display accounts forward\n"
         << "9. Display accounts backward\n"
         << "10. Update customer name\n"
         << "11. Close/deactivate account\n"
         << "12. Display account transaction history\n"
         << "13. Search transaction by ID\n"
         << "14. Display all transactions\n"
         << "15. Sort accounts by balance (Merge Sort)\n"
         << "16. Reverse account DLL\n"
         << "17. Sort transactions by amount (Merge Sort)\n"
         << "18. Customer statistics\n"
         << "19. Save records\n"
         << "20. Load records\n"
         << "21. Physical delete (practice only)\n"
         << "0. Exit\n"
         << "Choose: ";
}

int main() {
    Bank bank;
    int choice;

    do {
        showMenu();

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Enter a valid menu number.\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        int number, secondNumber, id;
        long long amount;
        string name, password;

        switch (choice) {
        case 1:
            if (!readPositiveInt("Account number: ", number)) break;
            cout << "Customer name: ";
            getline(cin, name);
            cout << "Demo password: ";
            getline(cin, password);
            if (!readMoney("Opening balance", amount)) {
                cout << "Invalid money amount.\n";
                break;
            }
            bank.registerCustomer(number, name, password, amount);
            break;

        case 2:
            if (!readPositiveInt("Account number: ", number)) break;
            cout << "Password: ";
            getline(cin, password);
            bank.login(number, password);
            break;

        case 3:
            if (!readPositiveInt("Account number: ", number)) break;
            if (!readMoney("Deposit amount", amount)) {
                cout << "Invalid money amount.\n";
                break;
            }
            bank.deposit(number, amount);
            break;

        case 4:
            if (!readPositiveInt("Account number: ", number)) break;
            if (!readMoney("Withdrawal amount", amount)) {
                cout << "Invalid money amount.\n";
                break;
            }
            bank.withdraw(number, amount);
            break;

        case 5:
            if (!readPositiveInt("Sender account: ", number)) break;
            if (!readPositiveInt("Receiver account: ", secondNumber)) break;
            if (!readMoney("Transfer amount", amount)) {
                cout << "Invalid money amount.\n";
                break;
            }
            bank.transfer(number, secondNumber, amount);
            break;

        case 6:
            if (readPositiveInt("Account number: ", number))
                bank.showBalance(number);
            break;

        case 7:
            if (readPositiveInt("Account number: ", number))
                bank.showBalance(number);
            break;

        case 8: bank.displayAccounts(); break;
        case 9: bank.displayAccountsBackward(); break;

        case 10:
            if (!readPositiveInt("Account number: ", number)) break;
            cout << "New customer name: ";
            getline(cin, name);
            bank.updateCustomerName(number, name);
            break;

        case 11:
            if (readPositiveInt("Account number: ", number))
                bank.closeAccount(number);
            break;

        case 12:
            if (readPositiveInt("Account number: ", number))
                bank.accountHistory(number);
            break;

        case 13:
            if (readPositiveInt("Transaction ID: ", id))
                bank.findTransaction(id);
            break;

        case 14: bank.displayTransactions(); break;
        case 15: bank.rankByBalance(); break;
        case 16: bank.reverseAccountOrder(); break;
        case 17: bank.sortTransactionsByAmount(); break;
        case 18: bank.statistics(); break;
        case 19: bank.save(); break;
        case 20: bank.load(); break;

        case 21:
            if (readPositiveInt("Inactive account number: ", number))
                bank.deleteAccountForPractice(number);
            break;

        case 0:
            bank.save();
            cout << "Banking system closed.\n";
            break;

        default:
            cout << "Invalid menu choice.\n";
        }

    } while (choice != 0);

    return 0;
}
