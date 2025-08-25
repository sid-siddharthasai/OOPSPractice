#include<iostream>
#include "BankAccount.h"

BankAccount::BankAccount(const std::string& accountNumber, long long initialBalance)
	: accountNumber(accountNumber), accountBalance(initialBalance) { // Initializes account number and account balance
	if (initialBalance < 0)
		throw std::invalid_argument("Negative initial balance not allowed");
}

BankAccount::~BankAccount() = default;

void BankAccount::deposit(long long amount) { // Adds amount to the acountBalance
	if (amount > 0)
		accountBalance += amount;
	else
		throw std::invalid_argument("Deposit Rejected: Negative amount is not allowed");
}

//void BankAccount::withdraw(long long amount) { // Commented the code as withdraw is now a pure virtual funtion which makes BankAccount abstract class
//	if (amount < 0)
//		throw std::invalid_argument("Withdrawal Rejected: Negative amount is not allowed");
//	else if (accountBalance < amount)
//		throw std::runtime_error("Insufficient funds");
//	else
//		accountBalance -= amount;
//}

long long BankAccount::getAccountBalance() const {
	return accountBalance;
}

const std::string& BankAccount::getAccountNumber() const {
	return accountNumber;
}

void BankAccount::print(std::ostream& os) const
{
	os << "Account[Number = " << accountNumber << ", Balance = " << accountBalance << "]";
}

void BankAccount::setAccountBalance(long long newBalance) {
	if (newBalance >= 0)
		accountBalance = newBalance;
	else
		throw std::runtime_error("Balance cannot be negative");
}

bool BankAccount::operator==(const BankAccount& other) const {
	return accountNumber == other.accountNumber;
}

bool BankAccount::operator!=(const BankAccount& other) const {
	return accountNumber != other.accountNumber;
}

BankAccount& BankAccount::operator=(const BankAccount& other){
	if (this != &other) {
		accountNumber = other.accountNumber;
		accountBalance = other.accountBalance;
	}

	return *this;
}