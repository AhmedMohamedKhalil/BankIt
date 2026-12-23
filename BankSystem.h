/*
this file made by:

Adham Fares           | 78250040
Hussain Ibrahim       | 78250081
Ahmed Mohamed Khalil  | 78250006
Sherif Magdy          | 78250123
Hamza Moataz EL-Sebaay| 66628415
*/

#ifndef BANKSYSTEM_H
#define BANKSYSTEM_H

#include <iostream>

using namespace std ;

class Customer ;
class AccountPlan ;
class Account ; 
class Transaction ;

class BankSystem 
{
private:
    Customer** customers= nullptr ;
    AccountPlan** plans= nullptr ;
    Account** accounts= nullptr ;
    Transaction** transactions= nullptr ;

    int customerCount= 0 ;
    int planCount= 0 ;
    int accountCount= 0 ;
    int transactionCount= 0 ;

    int nextCustomerId= 1 ;
    int nextPlanId= 1 ;
    int nextAccountId= 1 ;
    int nextTransactionId= 1 ;

    Customer* findCustomer(int id) ;
    Account* findAccount(int id) ;
    AccountPlan* findPlan(int id) ;
    Transaction* findTransaction(int id) ;

    bool isDuplicateTransfer(const Transaction& transaction ) const ;
    void rewardOwner(const Account* account ) ;

public:
    BankSystem() ;
    ~BankSystem() ;

    void registerCustomer() ;
    void openAccount() ;
    void depositMoney() ;
    void withdrawMoney() ;
    void transferMoney() ;
    void reverseTransfer() ;
    void viewPlans() ;
    void viewAllAccounts() ;
    void viewStatement() ;
    void displayAllCustomers() const ;
} ;

#endif
