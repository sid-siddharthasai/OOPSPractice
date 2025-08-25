#pragma once
#include "BankAccount.h"

class CheckingAccount : public BankAccount
{
private:
	double transactionFee;
public:
	CheckingAccount(std::string accountNumber, long long accountBalance, double transactionFee);
	void withdraw(long long amount) override;
	void print(std::ostream& os) const override;
};

