/*
this file made by:

Adham Fares           | 78250040
Hussain Ibrahim       | 78250081
Ahmed Mohamed Khalil  | 78250006
Sherif Magdy          | 78250123
Hamza Moataz EL-Sebaay| 66628415
*/

#ifndef DATE_H
#define DATE_H

#include <string>

using namespace std;

class Date
{

private:

    int day ;
    int month ;
    int year ;

public:

    Date();
    Date(int d, int m, int y) ;

    bool isValid() const;
    bool operator==(const Date& other) const ;
    string toString() const ;

    int getDay() const ;
    int getMonth() const ;
    int getYear() const ;

    void setDay(int d) ;
    void setMonth(int m) ;
    void setYear(int y) ;

};

#endif
