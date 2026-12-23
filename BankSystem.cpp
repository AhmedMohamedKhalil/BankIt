/*
this file made by:

Adham Fares           | 78250040
Hussain Ibrahim       | 78250081
Ahmed Mohamed khalil  | 78250006
Sherif Magdy          | 78250123
Hamza Moataz EL-Sebaay| 66628415
*/

#include "BankSystem.h"
#include "../Enums.h"
#include "../Person/Person.h"
#include "../Customer/Customer.h"
#include "../PremiumCustomer/PremiumCustomer.h"
#include "../AccountPlan/AccountPlan.h"
#include "../Account/Account.h"
#include "../Transaction/Transaction.h"
#include "../Date/Date.h"
#include <iostream>
#include <string>
#include <iomanip>

// Capacities of the fixed arrays
const int MAX_CUSTOMERS= 100 ;
const int MAX_PLANS= 50 ;
const int MAX_ACCOUNTS= 100 ;
const int MAX_TRANSACTIONS= 300 ;


// Reads a whole number
static bool readInt(const string& message , int& value) 
{
    cout<< message ;
    if (!(cin >> value)) 
    {
        cin.clear() ;
        cin.ignore(10000, '\n') ;
        cout<< "Error: please enter a whole number." << endl ;
        return false ;
    }
    cin.ignore(10000, '\n') ;   // remove the rest of the line
    return true ;
}

// Reads a number with decimals
static bool readDouble(const string& message , double& value ) 
{
    cout<< message ;
    if (!(cin >> value)) 
    {
        cin.clear() ;
        cin.ignore(10000 , '\n') ;
        cout<< "Error: please enter a number." << endl ;
        return false ;
    }
    cin.ignore(10000 , '\n') ;
    return true ;
}

// Reads a text that may contain spaces (must not be empty)
static bool readText(const string& message , string& text ) 
{
    cout<< message ;
    getline(cin, text) ;
    if (text.empty()) 
    {
        cout<< "Error: this field cannot be empty." << endl ;
        return false ;
    }
    return true ;
}

// Reads day, month and year and checks them with Date::isValid() (rule R8)
static bool readDate(Date& date) 
{
    int day , month , year ;
    cout << "Enter the date:" << endl ;
    if (!readInt("  Day: ", day)) return false ;
    if (!readInt("  Month: ", month)) return false ;
    if (!readInt("  Year: ", year)) return false ;

    Date temp(day , month , year) ;
    if (!temp.isValid()) 
    {
        cout<< "Error: invalid date (day 1-31, month 1-12, year 2020-2035)." << endl ;
        return false;
    }
    date= temp ;
    return true ;
}

// Shows the occupation menu and converts the number to the enum
static bool readOccupation(Occupation& occupation) 
{
    cout<< "Occupation:" << endl ;
    cout<< "  1. Student" << endl ;
    cout<< "  2. Employee" << endl ;
    cout<< "  3. Self employed" << endl ;
    cout<< "  4. Retired" << endl ;

    int choice ;
    if (!readInt("Choose (1-4): ", choice)) return false ;

    switch (choice)
    {
        case 1: occupation= Occupation:: STUDENT ; break ;
        case 2: occupation= Occupation:: EMPLOYEE ; break ;
        case 3: occupation= Occupation:: SELF_EMPLOYED ; break ;
        case 4: occupation= Occupation:: RETIRED ; break ;
        default :
            cout<< "Error: occupation must be from 1 to 4." << endl ;
            return false ;
    }
    return true ;
}

// Takes a const Person* and calls displayInfo() (polymorphism)
static void showPerson(const Person* person) 
{person->displayInfo() ;}

// Fee of the plan of an account (0 if something is missing)
static double getPlanFee(const Account* account) 
{
    if (account == nullptr || account->getPlan() == nullptr) 
    {return 0.0;}
    return account->getPlan()->getTransactionFee() ;
}


// Constructor and destructor


// Creates the arrays (all pointers start as nullptr) and the sample plans
BankSystem:: BankSystem() 
{
    customers= new Customer*[MAX_CUSTOMERS] ;
    plans= new AccountPlan*[MAX_PLANS] ;
    accounts= new Account*[MAX_ACCOUNTS] ;
    transactions= new Transaction*[MAX_TRANSACTIONS] ;

    for (int i= 0 ; i< MAX_CUSTOMERS ; i++) customers[i]= nullptr ;
    for (int i= 0 ; i< MAX_PLANS ; i++) plans[i]= nullptr ;
    for (int i= 0 ; i< MAX_ACCOUNTS ; i++) accounts[i]= nullptr ;
    for (int i= 0 ; i< MAX_TRANSACTIONS ; i++) transactions[i]= nullptr ;

    customerCount= 0;
    planCount= 0;
    accountCount= 0;
    transactionCount= 0;

    nextCustomerId= 1;
    nextPlanId= 1;
    nextAccountId= 1;
    nextTransactionId= 1;

    // Sample plans (plan 1 must be a STUDENT plan)
    // AccountPlan(id, name, type, yearly interest %, fee, minimum opening deposit)
    plans[planCount++] = new AccountPlan(nextPlanId++ , "Student Starter" , AccountType:: STUDENT , 2.00, 1.00, 100.00) ;
    plans[planCount++] = new AccountPlan(nextPlanId++ , "Gold Savings" , AccountType:: SAVINGS , 4.50, 5.00, 5000.00) ;
    plans[planCount++] = new AccountPlan(nextPlanId++ , "Basic Current" , AccountType:: CURRENT , 0.50, 2.00, 500.00) ;
    plans[planCount++] = new AccountPlan(nextPlanId++ , "Silver Savings" , AccountType:: SAVINGS , 3.00, 3.00, 1000.00) ;
    plans[planCount++] = new AccountPlan(nextPlanId++ , "Business Current" , AccountType:: CURRENT , 1.00, 4.00, 2000.00) ;
}

// Deletes every object once, then the arrays
BankSystem::~BankSystem() {
    for (int i = 0; i < transactionCount; i++) 
    {delete transactions[i];}
    for (int i = 0; i < accountCount; i++) 
    {delete accounts[i];}
    for (int i = 0; i < planCount; i++) 
    {delete plans[i];}
    for (int i = 0; i < customerCount; i++) 
    { delete customers[i] ;}   //  (virtual destructor) and prem. also

    delete[] transactions ;
    delete[] accounts ;
    delete[] plans ;
    delete[] customers ;
}

// Finder functions
Customer* BankSystem:: findCustomer(int id) 
{
    for (int i = 0 ; i < customerCount ; i++) 
    {
        if (customers[i]->getPersonId() == id) 
        {return customers[i] ;}
    }
    return nullptr ;
}

Account* BankSystem::findAccount(int id) 
{
    for (int i = 0 ; i < accountCount ; i++) 
    {
        if (accounts[i]->getAccountId() == id) 
        {return accounts[i] ;}
    }
    return nullptr ;
}

AccountPlan* BankSystem:: findPlan(int id) 
{
    for (int i = 0; i < planCount; i++) 
    {
        if (plans[i]->getPlanId() == id) 
        {return plans[i] ;}
    }
    return nullptr ;
}

Transaction* BankSystem::findTransaction(int id) 
{
    for (int i = 0 ; i < transactionCount ; i++) 
    {
        if (transactions[i]->getTransactionId() == id) 
        {
            return transactions[i] ;
        }
    }
    return nullptr ;
}


// Helpers


// Rule R9: true if an equal (==) COMPLETED transfer already exists.
// A reversed transfer does not count.
bool BankSystem:: isDuplicateTransfer(const Transaction& transaction) const 
{
    if (transaction.getType() != TransactionType:: TRANSFER) 
    {
        return false ;
    }
    for (int i = 0; i < transactionCount; i++)  
    {
        if (transactions[i]->getType() == TransactionType:: TRANSFER &&
            transactions[i]->getStatus() == TransactionStatus:: COMPLETED &&
            *transactions[i] == transaction) 
            {
            return true ;
        }
    }
    return false ;
}

// Gives the owner of the account one reward point.
// (only Premium customers really get it, Customer:: addRewardPoint() does nothing)
void BankSystem:: rewardOwner(const Account* account) 
{
    if (account == nullptr) return ;
    Customer* owner = account->getOwner() ;
    if (owner != nullptr) 
    {
        owner->addRewardPoint() ;
    }
}


// Menu actions


// Menu 1: Register Customer
void BankSystem:: registerCustomer() 
{
    cout<< "\n--- Register Customer ---" << endl ;

    // C3: system full
    if (customerCount >= MAX_CUSTOMERS) {
        cout<< "Error: the system is full, no more customers can be registered." << endl ;
        return ;
    }

    string name , city ;
    Occupation occupation ;
    int type ;

    if (!readText("Name: ", name)) return ;
    if (!readText("City: ", city)) return ;
    if (!readOccupation(occupation)) return ;

    cout<< "Customer type:" << endl ;
    cout<< "  1. Standard" << endl ;
    cout<< "  2. Premium" << endl ;
    if (!readInt("Choose (1-2): ", type)) return ;

    if (type != 1 && type != 2) 
    {
        cout << "Error: customer type must be 1 or 2." << endl ;
        return ;
    }

    // all inputs are valid -> now create the object
    Customer* customer = nullptr ;
    if (type == 1) 
    {
        customer = new Customer(nextCustomerId, name, city, occupation) ;
    } 
    else 
    {
        customer = new PremiumCustomer(nextCustomerId, name, city, occupation, 5000.0) ;
    } 

    customers[customerCount] = customer ;
    customerCount++ ;
    nextCustomerId++ ;

    cout<< "Customer registered successfully. Customer ID = "
        << customer->getPersonId() << " (" << customer->getRole() << ")" << endl ;
}

// Menu 2: Open an Account (rules R1, R2, R3)
void BankSystem::openAccount() 
{
    cout<< "\n--- Open an Account ---" << endl ;

    // C3: we need space for one account and for its opening deposit transaction
    if (accountCount >= MAX_ACCOUNTS) 
    {
        cout<< "Error: the system is full, no more accounts can be opened." << endl ;
        return;
    }
    if (transactionCount >= MAX_TRANSACTIONS) 
    {
        cout<< "Error: the system is full, no more transactions can be created." << endl ;
        return ;
    }

    int customerId , planId ;
    double openingDeposit ;
    Date date ;

    if (!readInt("Customer ID: ", customerId)) return ; 
    Customer* customer = findCustomer(customerId) ;
    if (customer == nullptr) 
    {
        cout<< "Error: customer " << customerId << " was not found." << endl ;
        return ;
    }

    if (!readInt("Plan ID: ", planId)) return ;
    AccountPlan* plan = findPlan(planId) ;
    if (plan == nullptr) {
        cout<< "Error: plan " << planId << " was not found." << endl ;
        return ;
    }

    // R1: at most 3 accounts
    if (!customer->canOpenAccount()) {
        cout<< "Error: this customer already has 3 accounts." << endl ;
        return;
    }

    // R2: STUDENT plan only for STUDENT customers
    if (plan->getType() == AccountType::STUDENT &&
        customer->getOccupation() != Occupation::STUDENT) 
        {
        cout<< "Error: a student plan can be opened only by a student." << endl ;
        return ;
    }

    if (!readDouble("Opening deposit: ", openingDeposit)) return ;

    // R4: positive amount
    if (openingDeposit <= 0) 
    {
        cout<< "Error: the amount must be greater than zero." << endl ;
        return ;
    }

    // R3: at least the minimum of the plan
    if (openingDeposit < plan->getMinOpeningDeposit()) 
    {
        cout<< fixed << setprecision(2) ;
        cout<< "Error: the minimum opening deposit for this plan is "
            << plan->getMinOpeningDeposit() << " EGP." << endl ;
        return ;
    }

    // the opening deposit is a DEPOSIT transaction, so it needs a date (R8)
    if (!readDate(date)) return ;

    // every rule is OK -> create the objects
    Account* account = new Account(nextAccountId , customer , plan , openingDeposit) ;
    Transaction* transaction = new Transaction(nextTransactionId , TransactionType:: DEPOSIT ,
                                               openingDeposit , account , nullptr , date) ;

    account->addTransaction(transaction) ;
    accounts[accountCount] = account ;
    accountCount++ ;
    nextAccountId++ ;
    transactions[transactionCount] = transaction ;
    transactionCount++ ;
    nextTransactionId++ ;

    customer->addAccount() ;   // accountsOpened + 1

    cout<< "Account opened successfully. Account ID = " << account->getAccountId() << endl ;
    cout<< *account << endl ;
}

// Menu 3: Deposit Money (anyone can deposit into any account)
void BankSystem::depositMoney() 
{
    cout<< "\n--- Deposit Money ---" << endl ;

    if (transactionCount >= MAX_TRANSACTIONS) 
    {
        cout<< "Error: the system is full, no more transactions can be created." << endl ;
        return ;
    }

    int accountId ;
    double amount ;
    Date date ;

    if (!readInt("Account ID: " , accountId)) return ;
    Account* account = findAccount(accountId) ;
    if (account == nullptr) 
    {
        cout<< "Error: account " << accountId << " was not found." << endl ;
        return;
    }

    if (!readDouble("Amount: " , amount)) return ;
    if (amount <= 0) 
    {   // R4
        cout<< "Error: the amount must be greater than zero." << endl ;
        return ;
    }

    if (!readDate(date)) return ;   // R8

    Transaction* transaction = new Transaction(nextTransactionId , TransactionType:: DEPOSIT ,
                                               amount , account , nullptr , date) ;

    *account += amount ;
    account->addTransaction(transaction) ;
    transactions[transactionCount] = transaction ;
    transactionCount++ ;
    nextTransactionId++ ;
    rewardOwner(account) ;

    cout<< fixed << setprecision(2);
    cout<< "Deposit completed. New balance = " << account->getBalance() << " EGP" << endl ;
}

// Menu 4: Withdraw Money (rules R4, R5, R6, R8)
void BankSystem:: withdrawMoney() 
{
    cout<< "\n--- Withdraw Money ---" << endl ;

    if (transactionCount >= MAX_TRANSACTIONS) 
    {
        cout<< "Error: the system is full, no more transactions can be created." << endl ;
        return;
    }

    int customerId , accountId ;
    double amount ;
    Date date ;

    if (!readInt("Customer ID: ", customerId)) return ;
    Customer* customer = findCustomer(customerId) ;
    if (customer == nullptr) 
    {
        cout<< "Error: customer " << customerId << " was not found." << endl ;
        return ;
    }

    if (!readInt("Account ID: ", accountId)) return ;
    Account* account = findAccount(accountId) ;
    if (account == nullptr) 
    {
        cout<< "Error: account " << accountId << " was not found." << endl ;
        return ;
    }

    // R6: only the owner can withdraw
    if (!account->isOwnedBy(customer)) 
    {
        cout<< "Error: only the owner of the account can withdraw from it." << endl ;
        return;
    }

    if (!readDouble("Amount: ", amount)) return ;
    if (amount <= 0) 
    {   // R4
        cout<< "Error: the amount must be greater than zero." << endl ;
        return;
    }

    if (!readDate(date)) return ;   // R8

    // R5: amount + fee must not be more than the available balance
    double total = amount + getPlanFee(account) ;
    if (!account->canWithdraw(total)) 
    {
        cout<< fixed << setprecision(2) ;
        cout<< "Error: not enough balance. Amount + fee = " << total
            << " EGP, available = " << account->getAvailableBalance() << " EGP." << endl ;
        return ;
    }

    // everything is OK -> create the transaction and change the balance
    Transaction* transaction = new Transaction(nextTransactionId , TransactionType:: WITHDRAWAL ,
                                               amount , account , nullptr , date );

    *account -= transaction->calculateTotalAmount() ;
    account->addTransaction(transaction) ;
    transactions[transactionCount] = transaction ;
    transactionCount++ ;
    nextTransactionId++ ;
    rewardOwner(account) ;

    cout<< fixed << setprecision(2);
    cout<< "Withdrawal completed. Fee = " << transaction->calculateFee()
        << " EGP. New balance = " << account->getBalance() << " EGP" << endl ;
}

// Menu 5: Transfer Money (rules R4 to R9)
void BankSystem::transferMoney() 
{
    cout<< "\n--- Transfer Money ---" << endl ;

    if (transactionCount >= MAX_TRANSACTIONS) 
    {
        cout<< "Error: the system is full, no more transactions can be created." << endl ;
        return ;
    }

    int customerId , sourceId , targetId ;
    double amount ;
    Date date ;

    if (!readInt("Customer ID: ", customerId)) return ;
    Customer* customer = findCustomer(customerId) ;
    if (customer == nullptr) 
    {
        cout<< "Error: customer " << customerId << " was not found." << endl ;
        return ;
    }

    if (!readInt("Source account ID: ", sourceId)) return ;
    Account* source = findAccount(sourceId) ;
    if (source == nullptr) 
    {
        cout<< "Error: account " << sourceId << " was not found." << endl ;
        return ;
    }

    if (!readInt("Target account ID: ", targetId)) return ;
    Account* target = findAccount(targetId) ;
    if (target == nullptr) 
    {
        cout<< "Error: account " << targetId << " was not found." << endl ;
        return ;
    }

    // R7: two different accounts
    if (source == target) 
    {
        cout<< "Error: the source and the target must be two different accounts." << endl ;
        return ;
    }

    // R6: only the owner of the source account can transfer
    if (!source->isOwnedBy(customer)) 
    {
        cout<< "Error: only the owner of the source account can transfer from it." << endl ;
        return ;
    }

    if (!readDouble("Amount: ", amount)) return ;
    if (amount <= 0) 
    {   // R4
        cout<< "Error: the amount must be greater than zero." << endl ;
        return ;
    }

    if (!readDate(date)) return ;   // R8

    // R5: amount + fee must not be more than the available balance
    double total = amount + getPlanFee(source) ;
    if (!source->canWithdraw(total)) 
    {
        cout << fixed << setprecision(2) ;
        cout << "Error: not enough balance. Amount + fee = " << total
            << " EGP, available = " << source->getAvailableBalance() << " EGP." << endl ;
        return ;
    }

    // R9: to compare with old transfers we need a Transaction object.
    // It is not saved anywhere until the check passes.
    Transaction* transaction = new Transaction(nextTransactionId , TransactionType:: TRANSFER ,
                                               amount , source , target , date );
    if (isDuplicateTransfer(*transaction)) 
    {
        delete transaction ;
        cout<< "Error: this transfer is a duplicate of a completed transfer." << endl ;
        return ;
    }

    // all rules passed -> move the money
    *source -= transaction->calculateTotalAmount() ;   // amount + fee
    *target += amount ;

    source->addTransaction(transaction) ;
    target->addTransaction(transaction) ;   // so it also shows in the target statement
    transactions[transactionCount] = transaction ;
    transactionCount++ ;
    nextTransactionId++ ;
    rewardOwner(source) ;

    cout<< "Transfer completed:" << endl ;
    cout<< *transaction << endl ;
}

// Menu 6: Reverse a Transfer (rules R6 and R10)
void BankSystem::reverseTransfer() {
    cout<< "\n--- Reverse a Transfer ---" << endl ;

    int customerId , transactionId ;

    if (!readInt("Customer ID: ", customerId)) return ;
    Customer* customer = findCustomer(customerId) ;
    if (customer == nullptr) 
    {
        cout<< "Error: customer " << customerId << " was not found." << endl ;
        return ;
    }

    if (!readInt("Transaction ID: " , transactionId)) return ;
    Transaction* transaction = findTransaction(transactionId) ;
    if (transaction == nullptr) 
    {
        cout<< "Error: transaction " << transactionId << " was not found." << endl ;
        return ;
    }

    if (transaction->getType() != TransactionType::TRANSFER) 
    {
        cout<< "Error: only a transfer can be reversed." << endl ;
        return ;
    }

    Account* source = transaction->getAccount() ;
    Account* target = transaction->getTargetAccount() ;
    if (source == nullptr || target == nullptr) 
    {
        cout<< "Error: this transfer has no valid accounts." << endl ;
        return ;
    }

    // R6: only the owner can reverse
    if (!source->isOwnedBy(customer)) 
    {
        cout<< "Error: only the owner of the source account can reverse this transfer." << endl ;
        return ;
    }

    // R10: only a COMPLETED transfer
    if (transaction->getStatus() != TransactionStatus::COMPLETED) 
    {
        cout<< "Error: this transfer is already reversed." << endl ;
        return ;
    }

    // R10: the target must be able to pay the amount back
    if (!target->canWithdraw(transaction->getAmount())) 
    {
        cout<< "Error: the target account cannot pay the amount back, so the transfer cannot be reversed." << endl ;
        return ;
    }

    // source gets the total (amount + fee) back, target gives back the amount
    *source += transaction->calculateTotalAmount() ;
    *target -= transaction->getAmount() ;
    transaction->reverse() ;

    cout<< "Transfer reversed successfully:" << endl ;
    cout<< *transaction << endl ;
}

// Menu 7: View Account Plans
void BankSystem:: viewPlans() 
{
    cout<< "\n Account Plans " << endl ;
    if (planCount == 0) 
    {
        cout<< "There are no plans." << endl ;
        return ;
    }
    for (int i = 0; i < planCount; i++) 
    {
        plans[i]->displayPlan() ;
    }
}

// Menu 8: View All Accounts
void BankSystem:: viewAllAccounts() 
{
    cout<< "\n--- All Accounts ---" << endl ;
    if (accountCount == 0) 
    {
        cout<< "There are no accounts yet." << endl ;
        return ;
    }
    for (int i = 0 ; i < accountCount ; i++) 
    {
        cout<< *accounts[i] << endl ;
    }
}

// Menu 9: View Account Statement
void BankSystem:: viewStatement() 
{
    cout<< "\n--- Account Statement ---" << endl ;

    int accountId ;
    if (!readInt("Account ID: ", accountId)) return ;

    Account* account = findAccount(accountId) ;
    if (account == nullptr) 
    {
        cout<< "Error: account " << accountId << " was not found." << endl ;
        return ;
    }
    account->printStatement() ;
}

// Menu 10: View All Customers (polymorphism through const Person*)
void BankSystem::displayAllCustomers() const 
{
    cout<< "\n--- All Customers ---" << endl ;
    if (customerCount == 0) 
    {
        cout<< "There are no customers yet." << endl ;
        return;
    }
    for (int i = 0; i < customerCount; i++) 
    {
        showPerson(customers[i]) ;   // Customer* is converted to const Person*
    }
}