/*
this file made by:

Adham Fares           | 78250040
Hussain Ibrahim       | 78250081
Ahmed Mohamed Khalil  | 78250006
Sherif Magdy          | 78250123
Hamza Moataz EL-Sebaay| 66628415
*/

#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <iostream>
#include "../Enums.h"
#include "../Date/Date.h"

using namespace std;

class Account ;

class Transaction {
private:
    int transactionId = 0 ;
    TransactionType type;
    double amount = 0.0 ;
    Account* account = nullptr;
    Account* targetAccount = nullptr ;
    Date date;
    TransactionStatus status;
    static int totalTransactions ;

public:
    Transaction();
    Transaction(int transactionId , TransactionType type , double amount ,
                Account* account , Account* targetAccount , const Date& date );
        ~Transaction();
        
    double calculateFee() const;
    double calculateTotalAmount() const;
    void reverse();

    bool operator==(const Transaction& other) const;
    bool operator>(const Transaction& other) const ;
    friend ostream& operator<<(ostream& out, const Transaction& transaction);

    static int getTotalTransactions() ;
    int getTransactionId() const;
    TransactionType getType() const ;
    double getAmount() const;
    Account* getAccount() const ;
    Account* getTargetAccount() const ;
    Date getDate() const;
    TransactionStatus getStatus() const ;
};

#endif
