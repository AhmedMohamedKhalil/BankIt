/*
this file made by:

Adham Fares           | 78250040
Hussain Ibrahim       | 78250081
Ahmed Mohamed Khalil  | 78250006
Sherif Magdy          | 78250123
Hamza Moataz EL-Sebaay| 66628415
*/

#include <iostream>
#include <string>
#include <iomanip>
#include <limits>
#include "Customer.h"
#include "../Enums.h"

using namespace std;

//
Customer::Customer()
    : Person(), occupation(static_cast<Occupation>(0)), accountsOpened(0){}

Customer::Customer(int id , string name , string city , Occupation occupation)
    : Person(id , name , city), occupation(occupation), accountsOpened(0){}

void Customer::displayInfo() const
{
    cout<< "Role: " << getRole() << endl ;
    cout<< " | ID: " << personId << endl;
    cout<< " | Name: " << name << endl ;
    cout<< " | City: " << city << endl ;
    cout<< " | Occupation: " << static_cast<int>(occupation) << endl;
    cout<< " | Accounts Opened: " << accountsOpened << endl ;
}

string Customer::getRole() const
    {return "Customer"; }

bool Customer::canOpenAccount() const
    {return accountsOpened < 3; }

void Customer::addAccount()
{
    if ( canOpenAccount() )
        {accountsOpened++ ;}
}

double Customer::getOverdraftLimit() const
    {return 0.0; }

void Customer::addRewardPoint(){}

Occupation Customer::getOccupation() const
    {return occupation ;}

void Customer::setOccupation(Occupation value)
    {occupation = value ;}

int Customer::getAccountsOpened() const
    {return accountsOpened;}
