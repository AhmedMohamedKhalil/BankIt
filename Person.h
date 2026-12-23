/*
this file made by:

Adham Fares           | 78250040
Hussain Ibrahim       | 78250081
Ahmed Mohamed Khalil  | 78250006
Sherif Magdy          | 78250123
Hamza Moataz EL-Sebaay| 66628415
*/


#ifndef PERSON_H
#define PERSON_H
#include <string>
using namespace std;

class Person
{

protected:

    int personId;
    string name;
    string city;

private:

    static int totalPersons;

public:

    Person();
    Person(int id, const string& n, const string& c) ;
    virtual ~Person();

    virtual void displayInfo() const =0;
    virtual string getRole() const =0;

    int getPersonId() const;
    string getName() const;
    string getCity() const;

    void setName(const string& n) ;
    void setCity(const string& c) ;

    static int getTotalPersons();
};

#endif
