# Bank Account Management System - OOP Concepts Demonstration

This C++ project demonstrates core Object-Oriented Programming (OOP) concepts through a banking system implementation. The system models different types of bank accounts with specialized behaviors while maintaining a clean, extensible design.

## Project Structure

```
├── BankAccount.h          # Abstract base class header
├── BankAccount.cpp        # Base class implementation  
├── SavingsAccount.h       # Savings account header
├── SavingsAccount.cpp     # Savings account implementation
├── CheckingAccount.h      # Checking account header
├── CheckingAccount.cpp    # Checking account implementation
└── Main.cpp              # Main program demonstrating concepts
```

## Core OOP Concepts Implemented

### 1. **Encapsulation** 🔒
**Problem Solved**: Protects data integrity and provides controlled access to account information.

**Implementation**:
- **Private Data Members**: `accountNumber` and `accountBalance` are hidden from direct access
- **Protected Interface**: `setAccountBalance()` allows derived classes to modify balance safely
- **Public Interface**: Controlled access through `deposit()`, `withdraw()`, and getter methods
- **Validation**: Input validation in constructors and methods prevents invalid states

```cpp
class BankAccount {
private:
    std::string accountNumber;    // Hidden from external access
    long long accountBalance;     // Protected from direct modification

protected:
    void setAccountBalance(long long newBalance);  // Controlled access for derived classes

public:
    void deposit(long long amount);               // Safe public interface
    long long getAccountBalance() const;          // Read-only access
};
```

**Benefits**: Prevents unauthorized access, maintains data consistency, and provides a stable interface.

### 2. **Abstraction** 🎭
**Problem Solved**: Defines a common interface while hiding implementation complexity from users.

**Implementation**:
- **Pure Virtual Function**: `withdraw()` is declared as `= 0`, making `BankAccount` abstract
- **Interface Definition**: Establishes a contract that all derived classes must follow
- **Implementation Hiding**: Users work with accounts through the base class interface

```cpp
class BankAccount {
public:
    virtual void withdraw(long long amount) = 0;  // Pure virtual - must be implemented
    virtual void print(std::ostream& os) const;   // Virtual - can be overridden
};
```

**Benefits**: Simplifies usage, enforces consistent behavior, and allows working with different account types uniformly.

### 3. **Inheritance** 👨‍👧‍👦
**Problem Solved**: Enables code reuse and establishes "is-a" relationships between account types.

**Implementation**:
- **Base Class**: `BankAccount` provides common functionality (deposit, getters, operators)
- **Derived Classes**: `SavingsAccount` and `CheckingAccount` inherit and specialize behavior
- **Code Reuse**: Common operations like `deposit()` and account number management are inherited
- **Specialization**: Each account type adds unique features (interest rates, transaction fees)

```cpp
class SavingsAccount : public BankAccount {
private:
    double interestRate;        // Specialized data member
public:
    void applyInterest();       // Specialized behavior
    void withdraw(long long amount) override;  // Specialized implementation
};

class CheckingAccount : public BankAccount {
private:
    double transactionFee;      // Different specialization
public:
    void withdraw(long long amount) override;  // Different withdrawal logic
};
```

**Benefits**: Reduces code duplication, establishes clear relationships, and enables polymorphic behavior.

### 4. **Polymorphism** 🔄
**Problem Solved**: Enables treating different objects uniformly while maintaining their specific behaviors.

**Implementation**:
- **Runtime Polymorphism**: Virtual functions enable different behaviors based on actual object type
- **Virtual Dispatch**: Calls to `withdraw()` and `print()` resolve to the correct implementation at runtime
- **Uniform Interface**: Array of `BankAccount*` can hold different account types

```cpp
// In main():
BankAccount* accounts[2];
accounts[0] = &savings;      // Points to SavingsAccount
accounts[1] = &checking;     // Points to CheckingAccount

// Polymorphic behavior - calls appropriate withdraw() method
for (int i = 0; i < 2; i++) {
    accounts[i]->withdraw(100);  // Different behavior for each account type
    std::cout << *accounts[i];   // Different output format for each type
}
```

**Different Withdrawal Behaviors**:
- **SavingsAccount**: Simple balance check and deduction
- **CheckingAccount**: Deducts amount plus transaction fee

**Benefits**: Enables flexible code that works with multiple types, supports extensibility, and maintains type safety.

### 5. **Operator Overloading** ⚡
**Problem Solved**: Provides intuitive syntax for custom operations on user-defined types.

**Implementation**:
- **Equality Operators**: `operator==` and `operator!=` compare accounts by account number
- **Assignment Operator**: `operator=` enables copying account data with self-assignment protection
- **Stream Insertion**: `operator<<` provides formatted output through virtual `print()` method

```cpp
class BankAccount {
public:
    bool operator==(const BankAccount& other) const {
        return accountNumber == other.accountNumber;  // Identity-based equality
    }
    
    BankAccount& operator=(const BankAccount& other) {
        if (this != &other) {                        // Self-assignment protection
            accountNumber = other.accountNumber;
            accountBalance = other.accountBalance;
        }
        return *this;
    }
    
    friend std::ostream& operator<<(std::ostream& os, const BankAccount& account) {
        account.print(os);  // Uses virtual dispatch for polymorphic output
        return os;
    }
};
```

**Benefits**: Natural syntax for operations, consistent behavior with built-in types, and polymorphic output formatting.

## Key Design Decisions

### **Exception Handling** 🚨
- Uses standard exceptions (`std::invalid_argument`, `std::runtime_error`)
- Validates inputs at construction and method calls
- Provides clear error messages for debugging

### **Virtual Destructor** 🗑️
- Ensures proper cleanup when deleting through base class pointers
- Prevents resource leaks in polymorphic scenarios

### **Const Correctness** 📏
- Getter methods are `const` to prevent modification
- Ensures read-only operations don't change object state

## Usage Example

```cpp
try {
    // Create different account types
    SavingsAccount savings("SAV123", 1000, 5.0);
    CheckingAccount checking("CHK456", 2000, 10.0);
    
    // Polymorphic usage
    BankAccount* accounts[] = {&savings, &checking};
    
    for (auto account : accounts) {
        account->deposit(500);           // Common interface
        account->withdraw(100);          // Polymorphic behavior
        std::cout << *account << "\n";   // Polymorphic output
    }
    
    // Operator overloading
    if (savings == checking) {           // Custom equality
        std::cout << "Same account\n";
    }
    
} catch (const std::exception& ex) {
    std::cout << "Error: " << ex.what() << std::endl;
}
```

## Real-World Problems Solved

1. **Maintainability**: Changes to common functionality only need to be made in the base class
2. **Extensibility**: New account types can be added without modifying existing code
3. **Type Safety**: Compile-time checking prevents many common errors
4. **Code Reuse**: Common operations are implemented once and inherited
5. **Flexibility**: Polymorphism allows treating different account types uniformly
6. **Data Integrity**: Encapsulation prevents invalid state modifications

The program demonstrates all OOP concepts through console output showing account operations, polymorphic behavior, and operator overloading in action.