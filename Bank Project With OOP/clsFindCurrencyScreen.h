#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsCurrency.h"
#include"clsInputValidate.h"

using namespace std;

class clsFindCurrencyScreen:protected clsScreen
{
private:

	static void _PrintCurrency(clsCurrency& Currency)
	{
		cout << "\nCurrency Card:";
		cout << "\n----------------------------------------";
		cout << "\nCountry    : " << Currency.Country();
		cout << "\nCode       : " << Currency.CurrencyCode();
		cout << "\nName       : " << Currency.CurrencyName();
		cout << "\nRate(1$) = : " << Currency.Rate();
		cout << "\n----------------------------------------";
	}

	static void _ShowResult(clsCurrency& Currency)
	{
		if (!Currency.IsEmpty())
		{
			cout << "\nCurrency found :-)\n";
			_PrintCurrency(Currency);
		}
		else
		{
			cout << "\nCurrency not found :-(\n";
		}
	}

public:
	static void ShowFindCurrencyScreen()
	{

		_DrawScreenHeader("\n\t\t\t\tFind Currency Screen");
		short Number;
		cout << "\nFind By: [1] Code or [2] Country ? ";
		cin >> Number;

		if (Number == 1)
		{
			string Code = "";
			cout << "\nPlease Enter CurrencyCode: ";
			Code = clsInputValidate::ReadString();
			clsCurrency Currency = clsCurrency::FindByCode(Code);
			_ShowResult(Currency);
		}
		else
		{
			string Country = "";
			cout << "\nPlease Enter CurrencyCountry: ";
			Country = clsInputValidate::ReadString();
			clsCurrency Currency = clsCurrency::FindByCode(Country);
			_ShowResult(Currency);
		}
	}
};

