#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsInputValidate.h"
#include"clsDepositScreen.h"
#include"clsWithdrawScreen.h"
#include"clsTotalBalanceScreen.h"
#include"clsTransferScreen.h"
#include"clsTransferLogScreen.h"

using namespace std;

class clsMainTransactionScreen : protected clsScreen
{
private:

	enum enTransactionMenue
	{
		enDeposit = 1,
		enWithdraw = 2,
		enTotalBalance = 3,
		eTransfer = 4,
		eTransferLog = 5,
		enMainMenue = 6,
	};

	static void _GoBackToTransactionMenue()
	{
		cout << "" << "\n\tPress any key to go back to Main Menue...\n";
		system("pause>0");
		ShowTransactionMenue();
	}

	static short _ReadTransactionOption()
	{
		short Choice;
		Choice = clsInputValidate::ReadShortNumberBetween(1, 6, "\n\t\tEnter Number Between [1 to 6] : ");
		return Choice;
	}

	static void _ShowDepositScreen()
	{
		clsDepositScreen::ShowDepositScreen();
	}

	static void _ShowWithdrawScreen()
	{
		clsWithdrawScreen::ShowWithdrawScreen();
	}

	static void _ShowTotalBalanceScreen()
	{
		clsTotalBalanceScreen::ShowTotalBalanceList();
	}

	static void _ShowTransferScreen()
	{
		clsTransferScreen::ShowTransferScreen();
	}

	static void _ShowTransferLogScreen()
	{
		clsTransferLogScreen::ShowTransferLogScreen();
	}

	static void _PerformMainMenueOption(enTransactionMenue Option)
	{
		switch (Option)
		{
		case enTransactionMenue::enDeposit:
			system("cls");
			_ShowDepositScreen();
			_GoBackToTransactionMenue();
			break;
		case enTransactionMenue::enWithdraw:
			system("cls");
			_ShowWithdrawScreen();
			_GoBackToTransactionMenue();
			break;
		case enTransactionMenue::enTotalBalance:
			system("cls");
			_ShowTotalBalanceScreen();
			_GoBackToTransactionMenue();
			break;
		case enTransactionMenue::eTransfer:
			system("cls");
			_ShowTransferScreen();
			_GoBackToTransactionMenue();
			break;
		case enTransactionMenue::eTransferLog:
			system("cls");
			_ShowTransferLogScreen();
			_GoBackToTransactionMenue();
			break;
		case enTransactionMenue::enMainMenue:
			break;
		}

	}

public:

	void static ShowTransactionMenue()
	{
		if (!CheckAccessRight(clsUser::enUserPermission::eTransaction))
			return;
		system("cls");
		_DrawScreenHeader("\n\t\t\tTransaction Menue Screen\n");
		cout << "\n\t\t===============================================\n";
		cout << "\t\t\t\tTransaction Menue";
		cout << "\n\t\t===============================================\n";
		cout << "\t\t\t  [1] Deposit.";
		cout << "\n\t\t\t  [2] Withdraw.";
		cout << "\n\t\t\t  [3] TotalBalance.";
		cout << "\n\t\t\t  [4] Transfer.";
		cout << "\n\t\t\t  [5] Transfer Log.";
		cout << "\n\t\t\t  [6] MainMenue.";
		cout << "\n\t\t===============================================";
		cout << "\n\t\t  Choose what do you want to do? [1 to 6]? ";
		_PerformMainMenueOption(enTransactionMenue(_ReadTransactionOption()));
	}

};

