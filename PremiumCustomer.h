/*
this file made by:

Adham Fares           | 78250040
Hussain Ibrahim       | 78250081
Ahmed Mohamed Khalil  | 78250006
Sherif Magdy          | 78250123
Hamza Moataz EL-Sebaay| 66628415
*/

#ifndef PREMIUMCUSTOMER_H
#define PREMIUMCUSTOMER_H

#include <iostream>
#include <string>
#include <iomanip>
#include <limits>
#include "../Customer/Customer.h"

using namespace std;

class PremiumCustomer  :  public Customer
{
private:
    double overdraftLimit;
    int rewardPoints;

public:
    PremiumCustomer();
    PremiumCustomer(int id, string name ,string city , Occupation occupation , double limit);
    PremiumCustomer(const Customer& c , double limit);

    void displayInfo() const override;
    string getRole() const override;

    double getOverdraftLimit() const override;
    void addRewardPoint() override;

    int getRewardPoints() const ;
    void setOverdraftLimit(double limit);
};

#endif
