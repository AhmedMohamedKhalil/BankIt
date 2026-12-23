/*
this file made by:

Adham Fares           | 78250040
Hussain Ibrahim       | 78250081
Ahmed Mohamed Khalil  | 78250006
Sherif Magdy          | 78250123
Hamza Moataz EL-Sebaay| 66628415
*/

#include "Transaction.h"
#include "../Account/Account.h"
#include "../AccountPlan/AccountPlan.h"

int Transaction::totalTransactions = 0 ;

Transaction::Transaction(): 
transactionId(0) , type(TransactionType::DEPOSIT) , amount(0.0) , account(nullptr) , targetAccount(nullptr) , date() , status(TransactionStatus::COMPLETED) 
{totalTransactions++; }

Transaction::Transaction(int transactionId , TransactionType type , double amount ,
                         Account* account , Account* targetAccount , const Date& date) : 
                         transactionId(transactionId) ,type(type) ,amount(amount),
                         account(account) ,targetAccount(targetAccount) ,date(date) ,status(TransactionStatus::COMPLETED) 
      {totalTransactions++;}
      
// a discarded object (refused duplicate) must not stay counted
Transaction::~Transaction()
{totalTransactions--; }

double Transaction::calculateFee() const 
{
    if (type == TransactionType::DEPOSIT || account == nullptr) 
    {return 0.0; }

    const AccountPlan* plan = account->getPlan();
    if (plan == nullptr) 
    {return 0.0;}

    return plan->getTransactionFee();
}

double Transaction::calculateTotalAmount() const 
{return amount + calculateFee(); }

void Transaction::reverse() 
{status = TransactionStatus::REVERSED; }

bool Transaction::operator==(const Transaction& other) const 
{
    return type == other.type &&
           account == other.account &&
           targetAccount == other.targetAccount &&
           amount == other.amount &&
           date == other.date;
}

bool Transaction::operator>(const Transaction& other) const 
{
    return calculateTotalAmount() > other.calculateTotalAmount();
}

ostream& operator<<(ostream& out, const Transaction& transaction) 
{
    out << "Transaction ID: " << transaction.transactionId
        << " | Type: " << transactionTypeToString(transaction.type)
        << " | Account ID: ";

    if (transaction.account != nullptr) 
    {
        out << transaction.account->getAccountId();
    } 
    else 
    {out << "N/A"; }

    out << " | Target Account ID: ";
    if (transaction.targetAccount != nullptr) 
    {
        out << transaction.targetAccount->getAccountId();
    } 
    else 
    {out << "N/A"; }

    out << " | Amount: " << transaction.amount
        << " | Fee: " << transaction.calculateFee()
        << " | Date: " << transaction.date.toString()
        << " | Status: " << transactionStatusToString(transaction.status);

    return out;
}

int Transaction::getTotalTransactions() 
{return totalTransactions; }

int Transaction::getTransactionId() const 
{return transactionId; }

TransactionType Transaction::getType() const 
{return type; }

double Transaction::getAmount() const 
{return amount; }

Account* Transaction::getAccount() const 
{return account; }

Account* Transaction::getTargetAccount() const 
{return targetAccount; }

Date Transaction::getDate() const 
{return date; }

TransactionStatus Transaction::getStatus() const 
{return status; }