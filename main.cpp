#include <algorithm>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

struct Account {
    int number{};
    std::string holder;
    long long balanceCents{};
};

class Bank {
public:
    explicit Bank(const std::string& fileName) : fileName_(fileName) {
        loadAccounts();
    }

    bool openAccount(const std::string& name, long long openingBalance) {
        Account account{nextNumber_, name, openingBalance};
        accounts_.push_back(account);
        if (!saveAccounts()) {
            accounts_.pop_back();
            return false;
        }
        ++nextNumber_;
        std::cout << "Account created. Account number: " << account.number << '\n';
        return true;
    }

    bool deposit(int number, long long amount) {
        Account* account = find(number);
        if (account == nullptr) return false;
        if (amount <= 0 || account->balanceCents > std::numeric_limits<long long>::max() - amount) {
            std::cout << "That amount cannot be deposited.\n";
            return true;
        }
        account->balanceCents += amount;
        if (!saveAccounts()) {
            account->balanceCents -= amount;
            return true;
        }
        std::cout << "Deposit complete. New balance: ";
        printMoney(account->balanceCents);
        std::cout << '\n';
        return true;
    }

    bool withdraw(int number, long long amount) {
        Account* account = find(number);
        if (account == nullptr) return false;
        if (amount <= 0) {
            std::cout << "Enter an amount greater than zero.\n";
            return true;
        }
        if (amount > account->balanceCents) {
            std::cout << "Withdrawal declined: insufficient funds.\n";
            return true;
        }
        account->balanceCents -= amount;
        if (!saveAccounts()) {
            account->balanceCents += amount;
            return true;
        }
        std::cout << "Withdrawal complete. New balance: ";
        printMoney(account->balanceCents);
        std::cout << '\n';
        return true;
    }

    bool showBalance(int number) const {
        const Account* account = find(number);
        if (account == nullptr) return false;
        std::cout << "Account holder: " << account->holder << "\nBalance: ";
        printMoney(account->balanceCents);
        std::cout << '\n';
        return true;
    }

private:
    std::vector<Account> accounts_;
    std::string fileName_;
    int nextNumber_{1001};

    Account* find(int number) {
        auto it = std::find_if(accounts_.begin(), accounts_.end(), [number](const Account& account) {
            return account.number == number;
        });
        return it == accounts_.end() ? nullptr : &*it;
    }

    const Account* find(int number) const {
        auto it = std::find_if(accounts_.cbegin(), accounts_.cend(), [number](const Account& account) {
            return account.number == number;
        });
        return it == accounts_.cend() ? nullptr : &*it;
    }

    void loadAccounts() {
        std::ifstream file(fileName_);
        if (!file) return; // A missing file means this is the first run.

        Account account;
        while (file >> account.number >> std::quoted(account.holder) >> account.balanceCents) {
            if (account.number > 0 && account.balanceCents >= 0 && find(account.number) == nullptr) {
                accounts_.push_back(account);
                nextNumber_ = std::max(nextNumber_, account.number + 1);
            }
        }
        if (!file.eof()) {
            std::cerr << "Warning: the records file contains invalid data; valid records were loaded.\n";
        }
    }

    bool saveAccounts() const {
        const std::string temporaryFile = fileName_ + ".tmp";
        {
            std::ofstream file(temporaryFile, std::ios::trunc);
            if (!file) {
                std::cerr << "Could not write the temporary records file.\n";
                return false;
            }
            for (const auto& account : accounts_) {
                file << account.number << ' ' << std::quoted(account.holder) << ' '
                     << account.balanceCents << '\n';
            }
            file.flush();
            if (!file) {
                std::cerr << "Could not finish writing account records.\n";
                return false;
            }
        }

        if (std::rename(temporaryFile.c_str(), fileName_.c_str()) != 0) {
            // Windows does not replace an existing destination with rename().
            std::remove(fileName_.c_str());
            if (std::rename(temporaryFile.c_str(), fileName_.c_str()) != 0) {
                std::cerr << "Could not update " << fileName_ << ". Check folder permissions.\n";
                return false;
            }
        }
        return true;
    }

    static void printMoney(long long cents) {
        std::cout << '$' << cents / 100 << '.' << std::setw(2) << std::setfill('0') << cents % 100
                  << std::setfill(' ');
    }
};

int readChoice() {
    while (true) {
        std::cout << "\n=== Bank Management Application ===\n"
                  << "1. Open account\n2. Deposit\n3. Withdraw\n"
                  << "4. Check balance\n0. Exit\nChoose: ";
        std::string line;
        std::getline(std::cin, line);
        std::stringstream input(line);
        int choice;
        char extra;
        if (input >> choice && !(input >> extra) && choice >= 0 && choice <= 4) return choice;
        std::cout << "Choose a menu number from 0 to 4.\n";
    }
}

std::string readName() {
    while (true) {
        std::cout << "Account holder name: ";
        std::string name;
        std::getline(std::cin, name);
        if (name.find_first_not_of(" \t") != std::string::npos) return name;
        std::cout << "Name cannot be blank.\n";
    }
}

int readAccountNumber() {
    while (true) {
        std::cout << "Account number: ";
        std::string line;
        std::getline(std::cin, line);
        std::stringstream input(line);
        int number;
        char extra;
        if (input >> number && !(input >> extra) && number > 0) return number;
        std::cout << "Enter a valid positive account number.\n";
    }
}

long long readMoney(const std::string& prompt, bool allowZero) {
    while (true) {
        std::cout << prompt;
        std::string line;
        std::getline(std::cin, line);
        try {
            std::size_t used = 0;
            double amount = std::stod(line, &used);
            if (used == line.size() && std::isfinite(amount) && amount >= 0 && (allowZero || amount > 0)
                && amount <= static_cast<double>(std::numeric_limits<long long>::max() / 100)) {
                return std::llround(amount * 100);
            }
        } catch (const std::exception&) {
            // Show the same prompt again for empty or non-numeric input.
        }
        std::cout << "Enter a valid " << (allowZero ? "non-negative" : "positive") << " amount.\n";
    }
}

int main() {
    Bank bank("accounts.txt");
    while (true) {
        switch (readChoice()) {
        case 1: {
            std::string name = readName();
            long long openingBalance = readMoney("Opening deposit (0 or more): $", true);
            if (!bank.openAccount(name, openingBalance)) std::cout << "Account could not be saved.\n";
            break;
        }
        case 2: {
            int number = readAccountNumber();
            long long amount = readMoney("Deposit amount: $", false);
            if (!bank.deposit(number, amount)) std::cout << "Account not found.\n";
            break;
        }
        case 3: {
            int number = readAccountNumber();
            long long amount = readMoney("Withdrawal amount: $", false);
            if (!bank.withdraw(number, amount)) std::cout << "Account not found.\n";
            break;
        }
        case 4:
            if (!bank.showBalance(readAccountNumber())) std::cout << "Account not found.\n";
            break;
        case 0:
            std::cout << "Goodbye. Account records are stored in accounts.txt.\n";
            return 0;
        }
    }
}
