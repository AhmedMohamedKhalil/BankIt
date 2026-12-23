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
#include "Person.h"

int Person::totalPersons =0;

//default_constructor
Person::Person()
{

    personId=0000;
    name="default";
    city="default";

    totalPersons++;
}

//parameterized_constructor
Person::Person(int id, const string& n, const string& c)
{
    personId = id;
    name = n;
    city = c;

    totalPersons++;
}

//destructor
Person::~Person()
{

}

//getter
int Person::getPersonId() const
{
    return personId;
}

string Person::getName() const
{
    return name;
}

string Person::getCity() const
{
    return city;
}

//setter
void Person::setName(const string& n)
{
    name = n;
}

void Person::setCity(const string& c)
{
    city = c;
}

//static_function:return num of all persons
int Person::getTotalPersons()
{
    return totalPersons;
}
