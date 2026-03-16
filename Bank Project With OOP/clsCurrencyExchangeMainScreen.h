#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsInputValidate.h"
#include"clsDepositScreen.h"
#include"clsWithdrawScreen.h"
#include"clsTotalBalanceScreen.h"
#include"clsTransferScreen.h"
#include"clsTransferLogScreen.h"
#include"clsCurrenciesListScreen.h"
#include"clsFindCurrencyScreen.h"
#include"clsUpdateCurrencyRateScreen.h"
#include"clsCurrencyCalculator.h"

using namespace std;

class clsCurrencyExchangeMainScreen : protected clsScreen
{
private:

	enum enTransactionMenue
	{
		eListCurrency = 1,
		eFindCurrency = 2,
		eUpdateCurrency = 3,
		eCurrencyCalculator = 4,
		enMainMenue = 6,
	};

	static void _GoBackToTransactionMenue()
	{
		cout << "" << "\n\tPress any key to go back to Main Menue...\n";
		system("pause>0");
		ShowCurrencyExchangeMenue();
	}

	static short _ReadTransactionOption()
	{
		short Choice;
		Choice = clsInputValidate::ReadShortNumberBetween(1, 5, "\n\t\tEnter Number Between [1 to 5] : ");
		return Choice;
	}

	static void _ShowCurrencyListScreen()
	{
		clsCurrenciesListScreen::ShowCurrenciesListScreen();
	}

	static void _ShowFindCurrencyScreen()
	{
		clsFindCurrencyScreen::ShowFindCurrencyScreen();
	}

	static void _ShowUpdateCurrencyScreen()
	{
		clsUpdateCurrencyRateScreen::ShowUpdateCurrencyRateScreen();
	}

	static void _ShowCurrencyCalculatorScreen()
	{
		clsCurrencyCalculatorScreen::ShowCurrencyCalculatorScreen();
	}

	static void _PerformMainMenueOption(enTransactionMenue Option)
	{
		switch (Option)
		{
		case enTransactionMenue::eListCurrency:
			system("cls");
			_ShowCurrencyListScreen();
			_GoBackToTransactionMenue();
			break;
			case enTransactionMenue::eFindCurrency:
			system("cls");
			_ShowFindCurrencyScreen();
			_GoBackToTransactionMenue();
			break;
			case enTransactionMenue::eUpdateCurrency:
			system("cls");
			_ShowUpdateCurrencyScreen();
			_GoBackToTransactionMenue();
			break;
			case enTransactionMenue::eCurrencyCalculator:
			system("cls");
			_ShowCurrencyCalculatorScreen();
			_GoBackToTransactionMenue();
			break;
		case enTransactionMenue::enMainMenue:
			break;
		}

	}

public:

	void static ShowCurrencyExchangeMenue()
	{
		//if (!CheckAccessRight(clsUser::enUserPermission::eTransaction))
		//	return;
		system("cls");
		_DrawScreenHeader("\n\t\t\tCurrency Exchange Main Screen\n");
		cout << "\n\t\t===============================================\n";
		cout << "\t\t\t\tCurrency Exchange Menue";
		cout << "\n\t\t===============================================\n";
		cout << "\t\t\t  [1] List Currencies.";
		cout << "\n\t\t\t  [2] Find Currency.";
		cout << "\n\t\t\t  [3] Update Rate.";
		cout << "\n\t\t\t  [4] Currency Calculator.";
		cout << "\n\t\t\t  [5] Main Menue.";
		cout << "\n\t\t===============================================";
		cout << "\n\t\t  Choose what do you want to do? [1 to 5]? ";
		_PerformMainMenueOption(enTransactionMenue(_ReadTransactionOption()));
	}

};

