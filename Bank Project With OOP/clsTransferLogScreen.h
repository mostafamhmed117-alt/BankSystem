#pragma once
#pragma once
#include<iostream>
#include<iomanip>
#include"clsUser.h"
#include"clsBankClient.h"
#include"clsScreen.h"


using namespace std;

class clsTransferLogScreen : clsScreen
{
private:

	static void _PrintTransferLogRecord(clsBankClient::stTransferLog& Record)
	{
		cout << "| " << left << setw(25) << Record.DateTime;
		cout << "| " << left << setw(10) << Record.sAccountNumber;
		cout << "| " << left << setw(10) << Record.dAccountNumber;
		cout << "| " << left << setw(10) << Record.Amount;
		cout << "| " << left << setw(10) << Record.sBalance;
		cout << "| " << left << setw(10) << Record.dBalance;
		cout << "| " << left << setw(10) << Record.UserName;
	}

public:

	static void ShowTransferLogScreen()
	{
		//if (!CheckAccessRight(clsUser::enUserPermission::eLoginRegister))
		//	return;

		vector<clsBankClient::stTransferLog>vTransferLogsRecord = clsBankClient::GetTransferLogList();
		string Title = "\n\t\t\t\tTransfer Log List Screen";
		string SubTitle = "\n\t\t\t\t  (" + to_string(vTransferLogsRecord.size()) + ") Record(s).\n";
		_DrawScreenHeader(Title, SubTitle);
		cout << "\n--------------------------------------------------------------------------------------------------\n";
		cout << "| " << left << setw(25) << "Date/Time";
		cout << "| " << left << setw(10) << "s.Acct";
		cout << "| " << left << setw(10) << "d.Acct";
		cout << "| " << left << setw(10) << "Amount";
		cout << "| " << left << setw(10) << "s.Balance";
		cout << "| " << left << setw(10) << "d.Balance";
		cout << "| " << left << setw(10) << "User";
		cout << "\n--------------------------------------------------------------------------------------------------\n";
		if (vTransferLogsRecord.size() == 0)
		{
			cout << "\n\t\t\tNo Transfer Log Available in the system.";
		}
		for (clsBankClient::stTransferLog& Record : vTransferLogsRecord)
		{
			_PrintTransferLogRecord(Record);
			cout << "\n";
		}
		cout << "\n--------------------------------------------------------------------------------------------------\n";
	}
};


