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
#include "PremiumCustomer.h"
#include "../Enums.h"

using namespace std;

PremiumCustomer::PremiumCustomer()
    : Customer() , overdraftLimit(5000.0) , rewardPoints(0){}

PremiumCustomer::PremiumCustomer(int id , string name, string city , Occupation occupation, double limit)
    : Customer(id , name , city , occupation), overdraftLimit(limit), rewardPoints(0){}

PremiumCustomer::PremiumCustomer(const Customer& c, double limit)
    : Customer(c.getPersonId(), c.getName() , c.getCity(), c.getOccupation()) , overdraftLimit(limit) , rewardPoints(0)
{
    for (int i = 0; i < c.getAccountsOpened(); i++)
        {addAccount(); }
}

void PremiumCustomer::displayInfo() const
{
    cout << "Role: " << getRole() << endl
         << " | ID: " << getPersonId() << endl
         << " | Name: " << getName() << endl
         << " | City: " << getCity() << endl
         << " | Occupation: " << static_cast<int> (getOccupation()) << endl
         << " | Accounts Opened: " << getAccountsOpened() << endl
         << " | Overdraft Limit: " << overdraftLimit << endl
         << " | Reward Points: " << rewardPoints << endl;
}

string PremiumCustomer::getRole() const
    {return " Premium ";}

double PremiumCustomer::getOverdraftLimit() const
    {return overdraftLimit ;}

void PremiumCustomer::addRewardPoint()
    {rewardPoints++ ;}

int PremiumCustomer::getRewardPoints() const
    {return rewardPoints ;}

void PremiumCustomer::setOverdraftLimit(double limit)
    {overdraftLimit = limit ;}
