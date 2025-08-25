#include "SavingsAccount.h"
#include "BankAccount.h"
#include <iostream>

SavingsAccount::SavingsAccount(std::string accountNumber, long long accountBalance, double interestRate) 
	: BankAccount(accountNumber, accountBalance), interestRate(interestRate) {
	if (interestRate <= 0)
		throw std::invalid_argument("Interest must be positive");
}

void SavingsAccount::applyInterest() {
	long long interest = static_cast<long long>(getAccountBalance() * interestRate/100);
	setAccountBalance(getAccountBalance() + interest);
}

void SavingsAccount::withdraw(long long amount)
{
	if (amount <= 0)
		throw std::invalid_argument("Withdrawal amount must be positive");

	if (amount > getAccountBalance())
		throw std::runtime_error("Insufficient funds in Savings Account");

	setAccountBalance(getAccountBalance() - amount);
}

void SavingsAccount::print(std::ostream& os) const
{
	os << "Savings Account[Number = " << this->getAccountNumber() << ", Balance = " << this->getAccountBalance() << ", Interest Rate = " << interestRate << "%]";
}
