#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsInputValidate.h"
#include"clsBankClient.h"

using namespace std;

class clsWithdrawScreen : protected clsScreen
{
private:

	static void _PrintClient(clsBankClient& Client)
	{
		cout << "\nClient Card:";
		cout << "\n___________________";
		cout << "\nFirstName   : " << Client.FirstName;
		cout << "\nLastName    : " << Client.LastName;
		cout << "\nFull Name   : " << Client.FullName();
		cout << "\nEmail       : " << Client.Email;
		cout << "\nPhone       : " << Client.Phone;
		cout << "\nAcc. Number : " << Client.AccountNumber();
		cout << "\nPassword    : " << Client.PinCode;
		cout << "\nBalance     : " << Client.AccountBalance;
		cout << "\n___________________\n";
	}

public:

	static void ShowWithdrawScreen()
	{
		_DrawScreenHeader("\n\t\t\tWithdraw Screen\n");
		string AccountNumber = "";
		cout << "\nPlease enter  Account Number? ";
		AccountNumber = clsInputValidate::ReadString();

		while (!clsBankClient::IsClientExist(AccountNumber))
		{
			cout << "\nClient with Account Number [" << AccountNumber << "] does not exist.";
			cout << "\nPlease enter  Account Number? ";
			AccountNumber = clsInputValidate::ReadString();
		}

		clsBankClient Client = clsBankClient::Find(AccountNumber);
		_PrintClient(Client);

		double WithdrawAmount = 0;
		cout << "\nPlease Enter withdraw amount? ";
		WithdrawAmount = clsInputValidate::ReadDblNumber();

		char Answer = 'n';
		cout << "\nAre you sure you want to perform this transaction? y/n ? ";
		cin >> Answer;

		if (Answer == 'y' || Answer == 'Y')
		{

			if (Client.Withdraw(WithdrawAmount))
			{
				cout << "\nDone Succeesfuly.\n";
				cout << "\nNew Balance Is : " << Client.AccountBalance << endl;
			}
			else
			{
				cout << "\nCannot Withdraw, Insuffecient Balance!";
				cout << "\nAmount Withdraw is: " << WithdrawAmount;
				cout << "\nYour Balance is: " << Client.AccountBalance << endl;
			}
			

		}
		else
		{
			cout << "\nOperation was canceled\n";
		}
	}

};

