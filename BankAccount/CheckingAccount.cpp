#include "CheckingAccount.h"
#include "BankAccount.h"
#include <iostream>

CheckingAccount::CheckingAccount(std::string accountNumber, long long accountBalance, double transactionFee) : BankAccount(accountNumber, accountBalance) {
	if (transactionFee > 0)
		this->transactionFee = transactionFee;
	else
		throw std::invalid_argument("Transaction fee cannot be negative");
}

void CheckingAccount::withdraw(long long amount)
{
    if (amount <= 0)
        throw std::runtime_error("Withdrawal amount must be positive");

    long long totalDeduction = amount + static_cast<long long>(transactionFee);

    if (getAccountBalance() < totalDeduction)
        throw std::runtime_error("Insufficient funds to cover withdrawal and transaction fee");

    setAccountBalance(getAccountBalance() - totalDeduction);
}

void CheckingAccount::print(std::ostream& os) const
{
    os << "Checking Account[Number = " << this->getAccountNumber() << ", Balance = " << this->getAccountBalance() << ", Transaction Fee = " << transactionFee << "]";
}
