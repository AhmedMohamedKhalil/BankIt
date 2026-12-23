/*
this file made by:

Adham Fares           | 78250040
Hussain Ibrahim       | 78250081
Ahmed Mohamed Khalil  | 78250006
Sherif Magdy          | 78250123
Hamza Moataz EL-Sebaay| 66628415
*/

#include "Account.h"
#include "../Customer/Customer.h"
#include "../AccountPlan/AccountPlan.h"
#include "../Transaction/Transaction.h"
#include <iomanip>

// Default constructor=> empty account with an empty history array (capacity 2)
Account:: Account() 
{    accountId = 0;
    owner = nullptr;
    plan = nullptr;
    balance = 0.0;
    historyCount = 0;
    historyCapacity = 2;
    history = new Transaction*[historyCapacity] ;
    for (int i = 0 ; i < historyCapacity ; i++) 
    {history[i] = nullptr ;}
}

// Parameterized constructor: the opening deposit becomes the first balance.

Account::Account(int id , Customer* owner , AccountPlan* plan , double openingDeposit ) 
{   accountId = id ;
    this->owner = owner ;
    this->plan = plan ;
    if (openingDeposit > 0) 
    {
        balance = openingDeposit;
    } else {
        balance = 0.0;
    }
    historyCount = 0;
    historyCapacity = 2;
    history = new Transaction*[historyCapacity];
    for (int i = 0; i < historyCapacity; i++) 
    {history[i] = nullptr ;}
}

// Copy constructor (deep copy): new array, but the SAME Transaction pointers
Account::Account(const Account& other) 
{
    accountId = other.accountId ;
    owner = other.owner ;
    plan = other.plan ;
    balance = other.balance ;
    historyCount = other.historyCount ;
    historyCapacity = other.historyCapacity ;

    history = new Transaction*[historyCapacity] ;
    for (int i = 0; i < historyCapacity; i++) 
    {
        if (i < historyCount) 
        {
            history[i] = other.history[i] ;   // copy the pointer only
        } 
        else 
        {history[i] = nullptr ;}
    }
}

// Assignment operator (deep copy with self-assignment check)
Account& Account::operator=(const Account& other) 
{
    if (this== &other) return *this ;
    delete[] history ;   // free the old array (not the transactions!)

    accountId= other.accountId ;
    owner= other.owner ;
    plan= other.plan ;
    balance= other.balance ;
    historyCount= other.historyCount ;
    historyCapacity= other.historyCapacity ;

    history= new Transaction*[historyCapacity] ;
    for (int i = 0 ; i < historyCapacity ; i++) 
    {
        if (i < historyCount) {
            history[i] = other.history[i];
        } 
        else 
        {history[i] = nullptr;}
    }
    return *this;
}

// Destructor: only delete[] the array, the transactions belong to BankSystem
Account::~Account() 
{
    delete[] history ;
}

// Adds a transaction pointer to the history.
bool Account::addTransaction(Transaction* transaction) 
{
    if (transaction == nullptr) 
    {return false ;}

    // check if it is already in the history
    for (int i = 0; i < historyCount; i++) 
    {
        if (history[i] == transaction) 
        {return false ;}
    }

    // array is full -> make a new array with double the capacity
    if (historyCount == historyCapacity) 
    {
        int newCapacity = historyCapacity * 2 ;
        Transaction** newHistory = new Transaction*[newCapacity] ;
        for (int i = 0 ; i < newCapacity; i++) 
        {
            if (i < historyCount) 
            {newHistory[i] = history[i];} 
            else 
            {newHistory[i] = nullptr ;}
        }
        delete[] history ;
        history = newHistory ;
        historyCapacity = newCapacity ;
    }

    history[historyCount] = transaction ;
    historyCount++ ;
    return true ;
}

// Available balance = balance + overdraft limit of the owner
double Account::getAvailableBalance() const 
{
    if (owner == nullptr) 
    {
        return balance ;
    }
    return balance + owner->getOverdraftLimit() ;
}

// true if the amount is positive and not more than the available balance
bool Account::canWithdraw(double totalAmount) const 
{
    if (totalAmount <= 0) 
    {return false ;}
    return totalAmount <= getAvailableBalance() ;
}

// adds money to the balance (non-positive amounts are ignored)
Account& Account::operator+=(double amount) 
{
    if (amount > 0) 
    {balance += amount ;}
    return *this;
}

// -= takes money from the balance (non-positive amounts are ignored i make a if check)
Account& Account::operator-=(double amount) 
{
    if (amount > 0) 
    {balance -= amount;}
    return *this;
}

// Yearly interest = balance * rate / 100 (0 if balance <= 0 )
double Account::calculateYearlyInterest() const 
{
    if (balance <= 0 || plan == nullptr) 
    {return 0.0 ;}
    return balance * plan->getInterestRate() / 100.0 ;
}

// Prints the account info and every transaction in its history
void Account::printStatement() const 
{
    cout << fixed << setprecision(2) ;
    cout << "\n===== Account Statement =====" << endl ;
    cout << "Account ID : " << accountId << endl ;
    if (owner != nullptr) 
    {
        cout << "Owner      : " << owner->getName() << endl ;
    }
    if (plan != nullptr) 
    {
        cout << "Plan       : " << plan->getName() << endl ;
    }
    cout << "Balance    : " << balance << " EGP" << endl ;
    cout << "Transactions (" << historyCount << "):" << endl ;

    if (historyCount == 0) 
    {cout << "  No transactions yet." << endl;} 
    else 
    {
        for (int i = 0; i < historyCount; i++) 
        {cout << "  " << (i + 1) << ") " << *history[i] << endl;}
    }

}

// true if this customer is the owner of the account
bool Account::isOwnedBy(const Customer* customer) const 
{
    if (customer == nullptr)
    {return false;}
    return owner == customer;
}
// Getters
int Account::getAccountId() const 
{return accountId ;}

Customer* Account::getOwner() const 
{return owner ;}

AccountPlan* Account::getPlan() const 
{return plan ;}

double Account::getBalance() const 
{return balance ;}

int Account::getHistoryCount() const 
{return historyCount ;}

// Prints: ID, owner name, plan name, balance, yearly interest, number of transactions (avaliable in main)
ostream& operator<<(ostream& out, const Account& account) 
{
    out << fixed << setprecision(2) ;
    out << "Account " << account.accountId ;
    if (account.owner != nullptr) 
    {
        out << " | Owner: " << account.owner->getName() ;
    }
    if (account.plan != nullptr) 
    {
        out << " | Plan: " << account.plan->getName() ;
    }
    out << " | Balance: " << account.balance << " EGP"
        << " | Yearly interest: " << account.calculateYearlyInterest() << " EGP"
        << " | Transactions: " << account.historyCount;
    return out ;
}