#pragma once
#include "BankAccount.h"

class SavingsAccount : public BankAccount
{
private:
	double interestRate;
public:
	SavingsAccount(std::string accountNumber, long long accountBalance, double interestRate);
	void applyInterest();
	void withdraw(long long amount) override;
	void print(std::ostream& os) const override;
};

