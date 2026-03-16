#pragma once
#include<iostream>
#include"clsUser.h"
#include"clsScreen.h"
#include"clsInputValidate.h"

using namespace std;

class clsUpdateUserScreen : protected clsScreen
{
private:

	static void ReadUserInfo(clsUser& User)
	{
		cout << "\nEnter First Name: ";
		User.FirstName = clsInputValidate::ReadString();
		cout << "\nEnter Last Name: ";
		User.LastName = clsInputValidate::ReadString();
		cout << "\nEnter Email: ";
		User.Email = clsInputValidate::ReadString();
		cout << "\nEnter Phone: ";
		User.Phone = clsInputValidate::ReadString();
		cout << "\nEnter Password: ";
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

	static void ShowUpdateUserScreen()
	{
		_DrawScreenHeader("\n\t\t\t\tUpdate User Screen\n");
		string UserName = "";
		cout << "Please Enter User Name: ";
		UserName = clsInputValidate::ReadString();

		while (!clsUser::IsUserExist(UserName))
		{
			cout << "\nUser with User name not found, enter another one: ";
			UserName = clsInputValidate::ReadString();
		}

		clsUser User = clsUser::Find(UserName);
		_PrintUser(User);
		cout << "\nAre you sure you want to update this User? (Y/N)? ";
		char Answer = 'n';
		cin >> Answer;

		if (Answer == 'Y' || Answer == 'y')
		{
			cout << "\nUpdate Info:\n";
			ReadUserInfo(User);

			clsUser::enSaveResults SaveResult;
			SaveResult = User.Save();

			switch (SaveResult)
			{
			case clsUser::enSaveResults::svSucceeded:
				cout << "\nUser Updated Succeeded :-)";
				_PrintUser(User);
				break;
			case clsUser::enSaveResults::svFaildEmptyObject:
				cout << "\nError User can't be updated because it's empty :-(";
				break;
			}
		}

	}

};

