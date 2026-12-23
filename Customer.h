/*
this file made by:

Adham Fares           | 78250040
Hussain Ibrahim       | 78250081
Ahmed Mohamed Khalil  | 78250006
Sherif Magdy          | 78250123
Hamza Moataz EL-Sebaay| 66628415
*/

#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <iostream>
#include <string>
#include <iomanip>
#include <limits>
#include "../Person/Person.h"

using namespace std;

enum class Occupation;

class Customer : public Person
{
private:

    Occupation occupation;
    int accountsOpened;

public:

    Customer();
    Customer(int id, string name, string city , Occupation occupation);

    void displayInfo() const override;
    string getRole() const override ;

    bool canOpenAccount() const;
    void addAccount();

    virtual double getOverdraftLimit () const;
    virtual void addRewardPoint();

    Occupation getOccupation() const ;
    void setOccupation(Occupation value);
    int getAccountsOpened() const;

};


#endif
