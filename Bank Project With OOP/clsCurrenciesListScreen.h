#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsCurrency.h"
#include<iomanip>

using namespace std;

class clsCurrenciesListScreen : protected clsScreen
{
private:

	static void _PrintCurrency(clsCurrency &Currency)
	{
		cout << "|" << left << setw(30) << Currency.Country();
		cout << "|" << left << setw(10) << Currency.CurrencyCode();
		cout << "|" << left << setw(45) << Currency.CurrencyName();
		cout << "|" << left << setw(20) << Currency.Rate();
		cout << "\n";
	}

public:
	
	static void ShowCurrenciesListScreen()
	{
		vector<clsCurrency> vCurrencies = clsCurrency::GetCurrenciesList();

		string Title = "\n\t\t\t\tCurrencies List Screen\n";
		string SubTitle = "\n\t\t\t\t  (" + to_string(vCurrencies.size()) + ") Currency.\n";

		_DrawScreenHeader(Title, SubTitle);

		cout << "\n--------------------------------------------------------------------------------------------------\n";
		cout << "|" << left << setw(30) << "Country";
		cout << "|" << left << setw(10) << "Code";
		cout << "|" << left << setw(45) << "Name";
		cout << "|" << left << setw(20) << "Rate";
		cout << "\n--------------------------------------------------------------------------------------------------\n";

		for (clsCurrency& Currency : vCurrencies)
		{
			_PrintCurrency(Currency);
		}

		cout << "--------------------------------------------------------------------------------------------------\n";
	}
};

