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
#include <iostream>
#include "Date.h"

//default_constructor
Date::Date()
{
    day = 1 ;
    month = 1 ;
    year = 2020 ;
}

Date::Date(int d , int m ,int y )
{
    day = d ;
    month = m ;
    year = y ;
}

//check_whether_the_date_is_valid
bool Date::isValid() const
{
    if (day < 1 || day > 31)
        {return false; }

    if (month < 1 || month > 12 )
        {return false; }

    if (year < 2020 || year > 2035 )
        {return false; }

    return true;
}

//compare_two_dates
bool Date::operator==(const Date& other) const
{
    return day   == other.day &&
           month == other.month &&
           year  == other.year;
}

//convert_the_date_to_a_string

string Date::toString() const
{
    string result = "" ;

    if (day < 10)
        {result += "0" ;}

    result += to_string(day) + "/" ;

    if (month < 10)
        {result += "0" ;}

    result += to_string(month) + "/" + to_string(year) ;

    return result;
}

int Date::getDay() const
    {return day ;}

int Date::getMonth() const
    {return month ;}

int Date::getYear() const
    {return year ;}

void Date::setDay(int d)
    {day = d ;}

void Date::setMonth(int m)
    {month = m ;}

void Date::setYear(int y)
    {year = y ;}
