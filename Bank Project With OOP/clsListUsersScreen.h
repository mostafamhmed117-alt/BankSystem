#pragma once
#include<iostream>
#include<iomanip>
#include"clsScreen.h"
#include"clsUser.h"

using namespace std;

class clsListUsersScreen : protected clsScreen
{

private:

	static void _PrintUserRecordLine(clsUser& User)
	{
		string FullName = User.FirstName + " " + User.LastName;
		cout << "| " << left << setw(15) << User.UserName;
		cout << "| " << left << setw(20) << FullName;
		cout << "| " << left << setw(12) << User.Phone;
		cout << "| " << left << setw(20) << User.Email;
		cout << "| " << left << setw(10) << User.Password;
		cout << "| " << left << setw(12) << fixed << setprecision(2) << User.Permissions;
	}


public:

	static void ShowListUsersScreen()
	{
		vector<clsUser>vUsers = clsUser::GetUsersList();
		string Title = "\n\t\t\t\tUser List Screen";
		string SubTitle = "\n\t\t\t\t  (" + to_string(vUsers.size()) + ") User(s).\n";
		_DrawScreenHeader(Title, SubTitle);
		cout << "\n--------------------------------------------------------------------------------------------------\n";
		cout << "| " << left << setw(15) << "User Name";
		cout << "| " << left << setw(20) << "Full Name";
		cout << "| " << left << setw(12) << "Phone";
		cout << "| " << left << setw(20) << "Email";
		cout << "| " << left << setw(10) << "Password";
		cout << "| " << left << setw(12) << "Permission";
		cout << "\n--------------------------------------------------------------------------------------------------\n";
		if (vUsers.size() == 0)
		{
			cout << "\n\t\t\tNo User Available in the system.";
		}
		for (clsUser& U : vUsers)
		{
			_PrintUserRecordLine(U);
			cout << "\n";
		}
		cout << "\n--------------------------------------------------------------------------------------------------\n";
	}

};

