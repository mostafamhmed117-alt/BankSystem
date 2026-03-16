#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsInputValidate.h"
#include"clsCurrency.h"

using namespace std;

class clsUpdateCurrencyRateScreen : protected clsScreen
{
private:

	static float _UpdateRate()
	{
		float NewRate = 0;
		cout << "\nUpdate Currency Rate:";
		cout << "\n---------------------------------";
		cout << "\nEnter New Rate: ";
		NewRate = clsInputValidate::ReadFloatNumber();
		return NewRate;
	}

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

public:

	static void ShowUpdateCurrencyRateScreen()
	{
		_DrawScreenHeader("\n\t\t\t\tUpdate Currency Screen\n");
		string Code;
		cout << "\nEnter Currency Code: ";
		Code = clsInputValidate::ReadString();

		while (!clsCurrency::IsCurrencyExist(Code))
		{
			cout << "\nThis Currency Code not found, Enter another one: ";
			Code = clsInputValidate::ReadString();
		}

		clsCurrency Currency = clsCurrency::FindByCode(Code);

		_PrintCurrency(Currency);

		char Answer = 'n';
		cout << "\nAre you sure you want to update the rate of this currency? y/n? ";
		cin >> Answer;

		if (Answer == 'y' || Answer == 'Y')
		{
			Currency.UpdateCurrencyRate(_UpdateRate());
			cout << "\nCurrency Rate Update Cuccessfully. :-)\n";
			_PrintCurrency(Currency);
		}
		
	}
};

