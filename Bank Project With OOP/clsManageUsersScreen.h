#pragma once
#include<iostream>
#include"clsInputValidate.h"
#include"clsScreen.h"
#include"clsListUsersScreen.h"
#include"clsAddNewUserScreen.h"
#include"clsDeleteUserScreen.h"
#include"clsUpdateUserScreen.h"
#include"clsFindUserScreen.h"
#include<iomanip>

using namespace std;

class clsManageUsersScreen : protected clsScreen
{
private:

	enum enManageUsersMenue
	{
		eListUsers = 1,
		eAddNewUser = 2,
		eDeleteUser = 3,
		eUpdateUser = 4,
		eFindUser = 5,
		eMainMenue = 6,
	};

	static void _GoBackToManageUsersMenue()
	{
		cout << "" << "\n\tPress any key to go back to Main Menue...\n";
		system("pause>0");
		ShowManageUsersMenue();
	}

	static short _ReadManageUserOption()
	{
		short Choice;
		Choice = clsInputValidate::ReadShortNumberBetween(1, 6, "\n\t\tEnter Number Between [1 to 6] : ");
		return Choice;
	}

	static void _ShowListUsersScreen()
	{
		clsListUsersScreen::ShowListUsersScreen();
	}

	static void _ShowAddNewUserScreen()
	{
		clsAddNewUserScreen::ShowAddNewUserScreen();
	}

	static void _ShowDeleteUserScreen()
	{
		clsDeleteUserScreen::ShowDeleteUserScreen();
	}

	static void _ShowUpdateUserScreen()
	{
		clsUpdateUserScreen::ShowUpdateUserScreen();
	}

	static void _ShowFindUserScreen()
	{
		clsFindUserScreen::ShowFindUserScreen();
	}


	static void _PerformManageUserOption(enManageUsersMenue Option)
	{
		switch (Option)
		{
		case enManageUsersMenue::eListUsers:
			system("cls");
			_ShowListUsersScreen();
			_GoBackToManageUsersMenue();
			break;
		case enManageUsersMenue::eAddNewUser:
			system("cls");
			_ShowAddNewUserScreen();
			_GoBackToManageUsersMenue();
			break;
		case enManageUsersMenue::eDeleteUser:
			system("cls");
			_ShowDeleteUserScreen();
			_GoBackToManageUsersMenue();
			break;
		case enManageUsersMenue::eUpdateUser:
			system("cls");
			_ShowUpdateUserScreen();
			_GoBackToManageUsersMenue();
			break;
		case enManageUsersMenue::eFindUser:
			system("cls");
			_ShowFindUserScreen();
			_GoBackToManageUsersMenue();
			break;
		case enManageUsersMenue::eMainMenue:
			
			break;
		}

	}

public:

	static void ShowManageUsersMenue()
	{
		if (!CheckAccessRight(clsUser::enUserPermission::eManageUsers))
			return;
		system("cls");
		_DrawScreenHeader("\n\t\t\t\tManage Users Screen\n");
		cout << "\n\t\t===============================================\n";
		cout << "\t\t\t\tManage Users Menue";
		cout << "\n\t\t===============================================\n";
		cout << "\t\t\t  [1] List Users.";
		cout << "\n\t\t\t  [2] Add New User.";
		cout << "\n\t\t\t  [3] Delete User.";
		cout << "\n\t\t\t  [4] Update User.";
		cout << "\n\t\t\t  [5] Find User.";
		cout << "\n\t\t\t  [6] Main Menue.";
		cout << "\n\t\t===============================================";
		cout << "\n\t\t  Choose what do you want to do? [1 to 6]? ";
		_PerformManageUserOption(enManageUsersMenue(_ReadManageUserOption()));
	}
};

