/*
this file made by:

Adham Fares           | 78250040
Hussain Ibrahim       | 78250081
Ahmed Mohamed Khalil  | 78250006
Sherif Magdy          | 78250123
Hamza Moataz EL-Sebaay| 66628415
*/

#ifndef ACCOUNTPLAN_H
#define ACCOUNTPLAN_H

#include <string>

using namespace std;

enum class AccountType;

class AccountPlan
{

private:

    int planId ;
    string name ;
    AccountType type ;
    double interestRate;
    double transactionFee;
    double minOpeningDeposit ;

public:

    AccountPlan();
    AccountPlan(int id ,  string n, AccountType type , double rate ,
                double tFee , double amount );

    void displayPlan() const;

    int getPlanId() const ;
    string getName() const ;
    AccountType getType() const ;
    double getInterestRate()  const;
    double getTransactionFee() const;
    double getMinOpeningDeposit() const;

    void setName(string n) ;
    void setType(AccountType t);
    void setInterestRate(double r);
    void setTransactionFee(double fee) ;
    void setMinOpeningDeposit(double amount);

};

#endif
