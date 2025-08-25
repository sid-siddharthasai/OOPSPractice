#pragma once
#include<iostream>

class BankAccount {
private:
	std::string accountNumber;
	long long accountBalance;
protected:
	void setAccountBalance(long long newBalance);
public:
	BankAccount(const std::string& accountNumber, long long initialBalance = 0); // Initializes account number and account balance
	virtual ~BankAccount();
	void deposit(long long amount); // deposit amount if positve amount
	virtual void withdraw(long long amount) = 0; // pure virtual function
	long long getAccountBalance() const;
	const std::string& getAccountNumber() const;
	virtual void print(std::ostream& os) const;
	bool operator==(const BankAccount& other) const;
	bool operator!=(const BankAccount& other) const;
	BankAccount& operator=(const BankAccount& other);
	friend std::ostream& operator<<(std::ostream& os, const BankAccount& account) {
		account.print(os);
		return os;
	}
};