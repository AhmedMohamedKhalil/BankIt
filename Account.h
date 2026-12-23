/*
this file made by:

Adham Fares           | 78250040
Hussain Ibrahim       | 78250081
Ahmed Mohamed Khalil  | 78250006
Sherif Magdy          | 78250123
Hamza Moataz EL-Sebaay| 66628415
*/

#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <iostream>

using namespace std ;

class Customer ;
class AccountPlan ;
class Transaction ;

class Account {
private:
    int accountId= 0;
    Customer* owner= nullptr;
    AccountPlan* plan= nullptr;
    double balance= 0.0;
    Transaction** history= nullptr;
    int historyCount= 0;
    int historyCapacity= 2;

public:
    Account() ;
    Account(int id , Customer* owner , AccountPlan* plan , double openingDeposit) ;
    Account(const Account& other) ;
    Account& operator=(const Account& other) ;
    ~Account() ;

    bool addTransaction(Transaction* transaction) ;
    double getAvailableBalance() const ;
    bool canWithdraw(double totalAmount) const ;

    Account& operator+= (double amount) ;
    Account& operator-= (double amount) ;

    double calculateYearlyInterest() const ;
    void printStatement() const ;
    bool isOwnedBy(const Customer* customer) const ;

    int getAccountId() const ;
    Customer* getOwner() const ;
    AccountPlan* getPlan() const ;
    double getBalance() const ;
    int getHistoryCount() const ;

    friend ostream& operator<< (ostream& out , const Account& account ) ;
} ;

#endif
