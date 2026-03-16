#pragma once
#include<iostream>
#include"clsInputValidate.h"
#include"clsScreen.h"
#include"clsBankClient.h"
#include"clsManageUsersScreen.h"
#include"clsClientListScreen.h"
#include"clsAddNewClientScreen.h"
#include"clsDeleteClientScreen.h"
#include"clsUpdateClientScreen.h"
#include"clsFindClientScreen.h"
#include"clsMainTransactionScreen.h"
#include"clsLoginScreen.h"
#include"Global.h"
#include"clsLoginRegisterScreen.h"
#include"clsCurrencyExchangeMainScreen.h"
#include<iomanip>

using namespace std;

class clsMainScreen : protected clsScreen
{
private :

	enum enMainMenue
	{
		ShowClientList = 1,
		AddClient = 2,
		DeleteClient = 3,
		UpdateClient = 4,
		FindClient = 5,
		Transaction = 6,
		ManageUsers = 7,
		LoginRegister = 8,
		CurrencyExchange = 9,
		Logout = 10
	};

	static void _GoBackToMainMenue()
	{
		cout << "" << "\n\tPress any key to go back to Main Menue...\n";
		system("pause>0");
		ShowMainMenue();
	}

	static short _ReadMainMenueOption()
	{
		short Choice;
		Choice = clsInputValidate::ReadShortNumberBetween(1, 10, "\n\t\tEnter Number Between [1 to 10] : ");
		return Choice;
	}

	static void _ShowAllClientScreen()
	{
		clsClientListScreen::ShowClientsList();
	}

	static void _ShowAddNewClientScreen()
	{
		clsAddNewClientScreen::ShowAddNewClientScreen();
	}

	static void _ShowDeleteClientScreen()
	{
		clsDeleteClientScreen::ShowDeleteClientScreen();
	}

	static void _ShowUpdateClientScreen()
	{
		clsUpdateClientScreen::ShowUpdateClientScreen();
	}

	static void _ShowFindClientScreen()
	{
		clsFindClientScreen::ShowFindClientScreen();
	}

	static void _ShowTransactionMenueScreen()
	{
		clsMainTransactionScreen::ShowTransactionMenue();
	}

	static void _ShowManageUserMenueScreen()
	{
		clsManageUsersScreen::ShowManageUsersMenue();
	}

	static void _ShowLoginRegisterScreen()
	{
		clsLoginRegisterScreen::ShowLoginRegisterScreen();
	}

	static void _ShowCurrencyExchangeScreen()
	{
		clsCurrencyExchangeMainScreen::ShowCurrencyExchangeMenue();
	}

	static void _ShowLogoutScreen()
	{
		CurrentUser = clsUser::Find("", "");
	}

	static void _PerformMainMenueOption(enMainMenue Option)
	{
		switch (Option)
		{
		case enMainMenue::ShowClientList:
			system("cls");
			_ShowAllClientScreen();
			_GoBackToMainMenue();
			break;
		case enMainMenue::AddClient:
			system("cls");
			_ShowAddNewClientScreen();
			_GoBackToMainMenue();
			break;
		case enMainMenue::DeleteClient:
			system("cls");
			_ShowDeleteClientScreen();
			_GoBackToMainMenue();
			break;
		case enMainMenue::UpdateClient:
			system("cls");
			_ShowUpdateClientScreen();
			_GoBackToMainMenue();
			break;
		case enMainMenue::FindClient:
			system("cls");
			_ShowFindClientScreen();
			_GoBackToMainMenue();
			break;
		case enMainMenue::Transaction:
			system("cls");
			_ShowTransactionMenueScreen();
			_GoBackToMainMenue();
			break;
		case enMainMenue::ManageUsers:
			system("cls");
			_ShowManageUserMenueScreen();
			_GoBackToMainMenue();
			break;
		case enMainMenue::LoginRegister:
			system("cls");
			_ShowLoginRegisterScreen();
			_GoBackToMainMenue();
			break;
		case enMainMenue::CurrencyExchange:
			system("cls");
			_ShowCurrencyExchangeScreen();
			_GoBackToMainMenue();
			break;
		case enMainMenue::Logout:
			system("cls");
			_ShowLogoutScreen();
			break;
		}
		
	}

public :

	static void ShowMainMenue()
	{
		system("cls");
		_DrawScreenHeader("\n\t\t\t\tMain Screen\n");
		cout << "\n\t\t===============================================\n";
		cout << "\t\t\t\tMain Menue";
		cout << "\n\t\t===============================================\n";
		cout << "\t\t\t  [1] Show Client List.";
		cout << "\n\t\t\t  [2] Add New Client.";
		cout << "\n\t\t\t  [3] Delete Client.";
		cout << "\n\t\t\t  [4] Update Client.";
		cout << "\n\t\t\t  [5] Find Client.";
		cout << "\n\t\t\t  [6] Transactions.";
		cout << "\n\t\t\t  [7] Manage Users.";
		cout << "\n\t\t\t  [8] Login Register.";
		cout << "\n\t\t\t  [9] Currency Exchange.";
		cout << "\n\t\t\t  [10] Logout.";
		cout << "\n\t\t===============================================";
		cout << "\n\t\t  Choose what do you want to do? [1 to 10]? ";
		_PerformMainMenueOption(enMainMenue(_ReadMainMenueOption()));
	}
};

