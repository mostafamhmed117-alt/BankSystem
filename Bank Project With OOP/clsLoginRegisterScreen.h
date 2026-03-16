#pragma once
#include<iostream>
#include<iomanip>
#include"clsUser.h"
#include"clsScreen.h"


using namespace std;

class clsLoginRegisterScreen : protected clsScreen
{
private:

	static void _PrintLoginRegisterRecord(clsUser::stLoginRegisterRecord& Record)
	{
		cout << "| " << left << setw(25) << Record.DateTime;
		cout << "| " << left << setw(20) << Record.UserName;
		cout << "| " << left << setw(12) << Record.Password;
		cout << "| " << left << setw(20) << Record.Permission;
	}

public:

	static void ShowLoginRegisterScreen()
	{ 
		if (!CheckAccessRight(clsUser::enUserPermission::eLoginRegister))
			return;

		vector<clsUser::stLoginRegisterRecord>LoginRegisterRecord = clsUser::GetLoginRegisterList();
		string Title = "\n\t\t\t\tLogin Register List Screen";
		string SubTitle = "\n\t\t\t\t  (" + to_string(LoginRegisterRecord.size()) + ") Record(s).\n";
		_DrawScreenHeader(Title, SubTitle);
		cout << "\n--------------------------------------------------------------------------------------------------\n";
		cout << "| " << left << setw(25) << "Date/Time";
		cout << "| " << left << setw(20) << "UserName";
		cout << "| " << left << setw(12) << "Password";
		cout << "| " << left << setw(20) << "Permission";
		cout << "\n--------------------------------------------------------------------------------------------------\n";
		if (LoginRegisterRecord.size() == 0)
		{
			cout << "\n\t\t\tNo Login Register Available in the system.";
		}
		for (clsUser::stLoginRegisterRecord& Record : LoginRegisterRecord)
		{
			_PrintLoginRegisterRecord(Record);
			cout << "\n";
		}
		cout << "\n--------------------------------------------------------------------------------------------------\n";
	}
};

