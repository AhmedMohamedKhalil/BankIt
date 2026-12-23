/*
this file made by:

Adham Fares           | 78250040
Hussain Ibrahim       | 78250081
Ahmed Mohamed Khalil  | 78250006
Sherif Magdy          | 78250123
Hamza Moataz EL-Sebaay| 66628415
*/

#ifndef ENUMS_H
#define ENUMS_H

#include <string>


enum class AccountType
{SAVINGS , CURRENT , STUDENT };

enum class Occupation
{STUDENT , EMPLOYEE , SELF_EMPLOYED , RETIRED};

enum class TransactionType
{DEPOSIT , WITHDRAWAL , TRANSFER };

enum class TransactionStatus
{COMPLETED , REVERSED };

// Each stringTo function accepts the text or the menu number.
// Unknown input gives the first value of the enum.

inline std::string accountTypeToString(AccountType type)
{
    switch (type)
    {
        case AccountType::SAVINGS: return " SAVINGS ";
        case AccountType::CURRENT: return " CURRENT " ;
        case AccountType::STUDENT: return " STUDENT ";
    }
    return "UNKNOWN";
}

inline AccountType stringToAccountType(const std::string& text)
{
    if (text == "CURRENT" || text == "2") return AccountType::CURRENT ;
    if (text == "STUDENT" || text == "3") return AccountType::STUDENT;
    return AccountType::SAVINGS ;
}

inline std::string occupationToString(Occupation occupation)
{
    switch (occupation)
    {
        case Occupation::STUDENT:       return " STUDENT " ;
        case Occupation::EMPLOYEE:      return " EMPLOYEE ";
        case Occupation::SELF_EMPLOYED: return " SELF_EMPLOYED " ;
        case Occupation::RETIRED:       return " RETIRED ";
    }
    return " UNKNOWN ";
}

inline Occupation stringToOccupation(const std::string& text)
{
    if (text == " EMPLOYEE " || text == "2")      return Occupation::EMPLOYEE;
    if (text == " SELF_EMPLOYED " || text == "3") return Occupation::SELF_EMPLOYED;
    if (text == " RETIRED " || text == "4")       return Occupation::RETIRED;
    return Occupation::STUDENT;
}

inline std::string transactionTypeToString(TransactionType type)
{
    switch (type)
    {
        case TransactionType::DEPOSIT:    return "DEPOSIT" ;
        case TransactionType::WITHDRAWAL: return "WITHDRAWAL";
        case TransactionType::TRANSFER:   return "TRANSFER" ;
    }
    return " UNKNOWN ";
}

inline TransactionType stringToTransactionType(const std::string& text)
{
    if (text == "WITHDRAWAL" || text == "2") return TransactionType::WITHDRAWAL ;
    if (text == "TRANSFER" || text == "3")   return TransactionType::TRANSFER ;
    return TransactionType::DEPOSIT ;
}

inline std::string transactionStatusToString(TransactionStatus status)
{
    switch (status)
    {
        case TransactionStatus::COMPLETED : return "COMPLETED";
        case TransactionStatus::REVERSED :  return "REVERSED";
    }
    return " UNKNOWN " ;
}

inline TransactionStatus stringToTransactionStatus(const std::string& text)
{
    if (text == "REVERSED" || text == "2") return TransactionStatus::REVERSED ;
    return TransactionStatus::COMPLETED ;
}

#endif