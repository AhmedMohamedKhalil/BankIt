/*
this file made by:

Adham Fares           | 78250040
Hussain Ibrahim       | 78250081
Ahmed Mohamed Khalil  | 78250006
Sherif Magdy          | 78250123
Hamza Moataz EL-Sebaay| 66628415
*/

#include <iostream>
#include "BankSystem/BankSystem.h"

using namespace std;

// Prints the 11 menu options
static void showMenu()
{
    cout<< "\n========== BankIt ==========" << endl;
    cout<< " 1. Register Customer" << endl;
    cout<< " 2. Open an Account" << endl;
    cout<< " 3. Deposit Money" << endl;
    cout<< " 4. Withdraw Money" << endl;
    cout<< " 5. Transfer Money" << endl;
    cout<< " 6. Reverse a Transfer" << endl;
    cout<< " 7. View Account Plans" << endl;
    cout<< " 8. View All Accounts" << endl;
    cout<< " 9. View Account Statement" << endl;
    cout<< "10. View All Customers" << endl;
    cout<< "11. Exit" << endl;
    cout<< "Choose (1-11): ";
}

int main()
{
    BankSystem bank;   // its destructor frees all memory when main ends
    int choice = 0;

    do
    {
        showMenu();

        if (!(cin >> choice))
        {
            if (cin.eof()) break;   // no more input: stop instead of looping forever
            cin.clear();
            choice = 0;
        }
        cin.ignore(10000, '\n');   // remove the rest of the line

        switch (choice)
        {
            case 1: bank.registerCustomer(); break ;
            case 2: bank.openAccount(); break;
            case 3:  bank.depositMoney(); break ;
            case 4: bank.withdrawMoney(); break;
            case 5: bank.transferMoney(); break ;
            case 6: bank.reverseTransfer(); break ;
            case 7: bank.viewPlans(); break ;
            case 8: bank.viewAllAccounts(); break;
            case 9: bank.viewStatement(); break ;
            case 10: bank.displayAllCustomers(); break ;
            case 11: cout << "Goodbye!" << endl; break ;
            default: cout << "Error: please choose a number from 1 to 11." << endl ;
        }
    } while (choice != 11);

    return 0 ;
}