#pragma once
#include<iostream>
#include"clsInputValidate.h"
#include"clsUser.h"
#include"clsScreen.h"


using namespace std;

class clsDeleteUserScreen : protected clsScreen
{
private:

	static void _PrintUser(clsUser& User)
	{
		cout << "\nUser Card:";
		cout << "\n___________________";
		cout << "\nFirstName   : " << User.FirstName;
		cout << "\nLastName    : " << User.LastName;
		cout << "\nFull Name   : " << User.FullName();
		cout << "\nEmail       : " << User.Email;
		cout << "\nPhone       : " << User.Phone;
		cout << "\nUser Name   : " << User.UserName;
		cout << "\nPassword    : " << User.Password;
		cout << "\nPermission  : " << User.Permissions;
		cout << "\n___________________\n";
	}
public:

	static void ShowDeleteUserScreen()
	{
		_DrawScreenHeader("\n\t\t\t\tDelete User Screen\n");
		string UserName = "";
		cout << "Please Enter user name: ";
		UserName = clsInputValidate::ReadString();

		while (!clsUser::IsUserExist(UserName))
		{
			cout << "\nUser with user name not found, Choose another one: ";
			UserName = clsInputValidate::ReadString();
		}

		clsUser User = clsUser::Find(UserName);
		_PrintUser(User);

		char Answer = 'n';
		cout << "\nAre you sure you want to delete this user. (Y/N) ? ";
		cin >> Answer;

		if (Answer == 'Y' || Answer == 'y')
		{
			if (User.Delete())
			{
				cout << "\nUser Deleted Successfuly.\n";
				_PrintUser(User);
			}
			else
			{
				cout << "\nError User can't be deleted.\n";
			}
		}
	}
};

