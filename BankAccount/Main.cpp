// Inheritance.cpp : This file contains the 'main' function. Program execution begins and ends there.

#include <iostream>
#include "SavingsAccount.h"
#include "CheckingAccount.h"
#include "BankAccount.h"

int main()
{
    try {
        SavingsAccount savings("SAV123", 1000, 5.0);       // accountNumber, balance, interestRate (Encapsulation)
        CheckingAccount checking("CHK456", 2000, 10.0);    // accountNumber, balance, fee (Encapsulation)
        // BankAccount account("AC123, 5000"); 
        // This will not work as BankAccount is an abstract class (Abstraction)

        BankAccount* accounts[2];
        accounts[0] = &savings;
        accounts[1] = &checking;

        // Demonstrating runtime polymorphism
        for (int i = 0; i < 2; i++) {
            std::cout << "Account Number: " << accounts[i]->getAccountNumber()
                << " | Balance: " << accounts[i]->getAccountBalance() << "\n";

            accounts[i]->withdraw(100);   // Calls SavingsAccount::withdraw or CheckingAccount::withdraw
            std::cout << "After withdrawing 100, Balance: "
                << accounts[i]->getAccountBalance() << std::endl;

            std::cout << *accounts[i] << "\n\n"; // << is overloaded to print account info
        }

        // Demonstrating operator overloading
        SavingsAccount sa1("SA123", 1000, 0.05);
        SavingsAccount sa2("SA123", 2000, 0.05);
        SavingsAccount sa3("SA124", 3000, 0.05);
        CheckingAccount ca("CA999", 1500, 20);
        BankAccount& ba = sa1;

        if (sa1 == sa2) // == is overloaded to check if account number of both accounts are same
            std::cout << "Same account numbers: " << sa1.getAccountNumber() << " & " << sa2.getAccountNumber() << std::endl;

        if (sa2 != sa3) // != is overloaded to check if account number of both accounts are not same
            std::cout << "Different account numbers: " << sa2.getAccountNumber() << " & " << sa3.getAccountNumber() << std::endl;

        sa2 = sa3; // = is overloaded to copy account number and balance from sa3 to sa2

        if(sa2 == sa3)
            std::cout << "Same account numbers: " << sa2.getAccountNumber() << " & " << sa3.getAccountNumber() << std::endl;

        // As SavingsAccount and Checking Account are derived classes of BankAccount hence, they are access getAccountNumber function (Inheritance)
        
        std::cout << "\n";
        std::cout << sa1 << "\n";
        std::cout << ca << "\n";
        std::cout << ba;
    }
    catch (const std::exception& ex) {
        std::cout << "Exception caught: " << ex.what() << std::endl;
    }

    return 0;
}