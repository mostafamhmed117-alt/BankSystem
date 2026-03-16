#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsUser.h"
#include"clsInputValidate.h"

using namespace std;

class clsAddNewUserScreen : protected clsScreen
{
private:

	static void _ReadUserInfo(clsUser& User)
	{
		cout << "\nEnter First Name: ";
		User.FirstName = clsInputValidate::ReadString();
		cout << "\nEnter Last Name : ";
		User.LastName = clsInputValidate::ReadString();
		cout << "\nEnter Email     : ";
		User.Email = clsInputValidate::ReadString();
		cout << "\nEnter Phone     : ";
		User.Phone = clsInputValidate::ReadString();
		cout << "\nEnter Password  : ";
		User.Password = clsInputValidate::ReadString();
		cout << "\nEnter Permission: ";
		User.Permissions = _ReadPermission();
	}

	static int _ReadPermission()
	{
		short Permission = 0;
		char Answer;

		cout << "\nDo you want to give full access? y/n ? ";
		cin >> Answer;
		if (Answer == 'Y' || Answer == 'y')
		{
			return -1;
		}

		cout << "\nDo you want to give access to :";
		cout << "\n\nShow Client List? y/n ? ";
		cin >> Answer;

		if (Answer == 'y' || Answer == 'Y')
		{
			Permission += clsUser::enUserPermission::eListClient;
		}

		cout << "\n\nAdd Client? y/n ? ";
		cin >> Answer;

		if (Answer == 'y' || Answer == 'Y')
		{
			Permission += clsUser::enUserPermission::eAddNewClient;
		}

		cout << "\nDelete Client? y/n ? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			Permission += clsUser::enUserPermission::eDeleteClient;
		}

		cout << "\nUpdate Client? y/n ? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			Permission += clsUser::enUserPermission::eUpdateClient;
		}

		cout << "\nFind Client? y/n ? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			Permission += clsUser::enUserPermission::eFindClient;
		}

		cout << "\nTransaction? y/n ? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			Permission += clsUser::enUserPermission::eTransaction;
		}

		cout << "\nManage Users? y/n ? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			Permission += clsUser::enUserPermission::eManageUsers;
		}

		cout << "\nShow Login Register? y/n ? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			Permission += clsUser::enUserPermission::eLoginRegister;
		}

		return Permission;

	}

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

	static void ShowAddNewUserScreen()
	{
		_DrawScreenHeader("\n\t\t\t\tAdd New User Screen\n");
		string UserName = "";
		cout << "Enter User Name: ";
		UserName = clsInputValidate::ReadString();

		while (clsUser::IsUserExist(UserName))
		{
			cout << "\nUser Name Already exist, choose another one: ";
			UserName = clsInputValidate::ReadString();
		}

		clsUser User = clsUser::GetAddNewUserObject(UserName);
		_ReadUserInfo(User);

		clsUser::enSaveResults SaveResult;
		SaveResult = User.Save();

		switch (SaveResult)
		{
		case clsUser::enSaveResults::svSucceeded:
			cout << "\nClient Added Succeesfuly.";
			_PrintUser(User);
			break;
		case clsUser::enSaveResults::svFaildEmptyObject:
			cout << "\nClient can't be added because it's empty.\n";
			break;
		}
	}
};

