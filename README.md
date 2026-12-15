# Bank Management Application

A console based C++ application that demonstrates basic account operations and object oriented programming. It supports opening an account, depositing money, withdrawing money, and checking a balance. Account numbers are assigned automatically, and each account has a name and balance.

## Build and run

Use a C++17 compiler. With MinGW on Windows:

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o bank-management.exe
./bank-management.exe
```

With Linux or macOS:

```sh
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o bank-management
./bank-management
```

The application reads and writes `accounts.txt` in its current working directory. Keep the file to retain account records between runs.

## Notes

Balances are stored as integer cents. The program validates menu choices and amounts, prevents negative deposits and overdrafts, and saves changes to a temporary file before updating the records file.

This is an educational simulation. The local records file is plain text and has no authentication or encryption, so it must not be used for real customer or banking data.
