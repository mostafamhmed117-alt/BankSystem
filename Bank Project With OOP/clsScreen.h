#pragma once

#include<iostream>
#include"clsUser.h"
#include"Global.h"
#include"clsDate.h"

using namespace std;

class clsScreen
{

protected :

	static void _DrawScreenHeader(string Title,string SubTitle = "")
	{
		cout << "\t\t  ------------------------------------------\n";
		cout << Title;
		if (SubTitle != "")
		{
			cout << SubTitle;
		}
		cout << "\t\t  ------------------------------------------\n";
		cout << "\t\t  User:" << CurrentUser.UserName << endl;
		cout << "\t\t  Date:" << clsDate::DateToString(clsDate()) <<"\n\n";
	}

	static bool CheckAccessRight(clsUser::enUserPermission Permission)
	{
		if (!CurrentUser.CheckAccessPermission(Permission))
		{
			cout << "\t\t  ------------------------------------------\n";
			cout << "\n\t\t\tAccess Denied! Contact your Admin.\n\n";
			cout << "\t\t  ------------------------------------------\n";
			return false;
		}
		else
		{
			return true;
		}
	}
};

