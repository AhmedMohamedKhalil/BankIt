/*
this file made by:

Adham Fares           | 78250040
Hussain Ibrahim       | 78250081
Ahmed Mohamed Khalil  | 78250006
Sherif Magdy          | 78250123
Hamza Moataz EL-Sebaay| 66628415
*/

#include <string>
#include <iomanip>
#include <limits>
#include "AccountPlan.h"
#include "../Enums.h"
#include <iostream>

using namespace std;

//default_constructor
AccountPlan :: AccountPlan()
{
    planId =0;
    name =" ";
    type =AccountType :: SAVINGS;
    interestRate =0 ;
    transactionFee =0;
    minOpeningDeposit =0 ;
}

//parameterized_constructor
AccountPlan :: AccountPlan(int id , string n , AccountType t ,double rate, double tfee, double amount )
{

    planId = id ;
    name = n ;
    type = t;
    interestRate = rate;
    transactionFee = tfee ;
    minOpeningDeposit = amount;
}

//display_all_plan_information
void AccountPlan::displayPlan() const
{
    cout << "Plan ID: " << planId << endl;
    cout << "Plan Name: " << name << endl ;
    cout << "Account Type: " << accountTypeToString(type) << endl;
    cout << "Interest Rate: " << interestRate << endl ;
    cout << "Transaction Fee: " << transactionFee << endl;
    cout << "Minimum Opening Deposit: " << minOpeningDeposit << endl;
}

int AccountPlan::getPlanId() const
    { return planId; }

string AccountPlan::getName() const
    { return name; }

AccountType AccountPlan::getType() const
    { return type; }

double AccountPlan::getInterestRate() const
    { return interestRate; }

double AccountPlan::getTransactionFee() const
    { return transactionFee; }

double AccountPlan::getMinOpeningDeposit() const
    { return minOpeningDeposit; }


void AccountPlan::setName(string n)
    { name = n; }

void AccountPlan::setType(AccountType t)
    { type = t; }

void AccountPlan::setInterestRate(double rate)
    { interestRate = rate; }

void AccountPlan::setTransactionFee(double fee)
    { transactionFee = fee; }

void AccountPlan::setMinOpeningDeposit(double amount)
    { minOpeningDeposit = amount ; }
