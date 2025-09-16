
#include "Util.h"
#include <iostream>
#include "clsLogin_Screen.h"
#include "clsCurrency.h"


static void _PrintCurrency(clsCurrency Currency)
{
    cout << "\nCurrency Card:\n";
    cout << "_____________________________\n";
    cout << "\nCountry    : " << Currency.Country_Name();
    cout << "\nCode       : " << Currency.Code();
    cout << "\nName       : " << Currency.Currency_Name();
    cout << "\nRate(1$) = : " << Currency.Rate();

    cout << "\n_____________________________\n";

}


int main()
{
    while (clsLoginScreen::LogIn())
    {
        clsLoginScreen::LogIn();
    }

   

    
}

