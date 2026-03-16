#pragma once
#include<iostream>
#include<iomanip>
#include"clsBankClient.h"
#include"clsScreen.h"
#include"clsUtil.h"

using namespace std;

class clsTotalBalanceScreen : protected clsScreen
{
private:

	static void _PrintClientRecordLine(clsBankClient& Client)
	{
		string FullName = Client.FirstName + " " + Client.LastName;
		cout << "| " << left << setw(15) << Client.AccountNumber();
		cout << "| " << left << setw(20) << FullName;
		cout << "| " << left << setw(12) << fixed << setprecision(2) << Client.AccountBalance;
	}

public:

	static void ShowTotalBalanceList()
	{
		vector<clsBankClient>vClients = clsBankClient::GetAllClient();
		string Title = "\n\t\t\t\tBalance List Screen";
		string SubTitle = "\n\t\t\t\t  (" + to_string(vClients.size()) + ") Client(s).\n";
		_DrawScreenHeader(Title, SubTitle);

		cout << "\n-----------------------------------------------------------------------\n";
		cout << "| " << left << setw(15) << "Account Number";
		cout << "| " << left << setw(20) << "Client Name";
		cout << "| " << left << setw(12) << "Balance";
		cout << "\n-----------------------------------------------------------------------\n";
		
		
		if (vClients.size() == 0)
		{
			cout << "\n\t\t\tNo Client Available in the system.";
		}

		double TotalBalance = clsBankClient::GetTotalBalance();

		for (clsBankClient& C : vClients)
		{
			_PrintClientRecordLine(C);
			cout << "\n";
		}
		cout << "\n-----------------------------------------------------------------------\n";

		cout << "\n\t\t\t\tTotal Balance = " << TotalBalance ;
		cout << "\n\t\t\t(" << clsUtil::NumberToText(TotalBalance) << ")\n";
	}
};

