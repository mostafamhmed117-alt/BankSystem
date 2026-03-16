#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsInputValidate.h"
#include"Global.h"
#include"clsMainScreen.h"

using namespace std;

class clsLoginScreen : protected clsScreen
{
private:

	static bool _Login()
	{
		bool LoginFaild = false;
		short LoginFaildCount = 0;
		string UserName, Password;
	
		do
		{
			if (LoginFaild)
			{
				LoginFaildCount++;
				cout << "\nInvalid UserName/Password!";
				cout << "\nYou have " << (3-LoginFaildCount) << " Trial(s) to login.\n";
			}
			cout << "\nEnter User Name: ";
			UserName = clsInputValidate::ReadString();

			cout << "Enter Password: ";
			Password = clsInputValidate::ReadString();

			CurrentUser = clsUser::Find(UserName, Password);

			LoginFaild = CurrentUser.IsEmpty();

			if (LoginFaildCount == 2)
			{
				cout << "\nYou are locked after 3 faild trials\n\n";
				return false;
			}

		} while (LoginFaild);
		CurrentUser.LoginRegister();
		clsMainScreen::ShowMainMenue();
		return true;
	}

public:

	static bool ShowLoginScreen()
	{
		system("cls");
		_DrawScreenHeader("\n\t\t\t\tLogin Screen\n");
		return _Login();
	}

};

