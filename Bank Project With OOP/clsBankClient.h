#pragma once
#include <iostream>
#include <string>
#include "clsPerson.h"
#include "clsString.h"
#include"clsDate.h"
#include"Global.h"
#include <vector>
#include <fstream>

    using namespace std;
    class clsBankClient : public clsPerson
    {
    private:

        enum enMode { EmptyMode = 0, UpdateMode = 1 , AddNew = 2};
        enMode _Mode;
        string _AccountNumber;
        string _PinCode;
        double _AccountBalance;
        bool _MarkToDelete = false;

        static clsBankClient _ConvertLinetoClientObject(string Line, string Seperator = "#//#")
        {
            vector<string> vClientData;
            vClientData = clsString::Split(Line, Seperator);

            return clsBankClient(enMode::UpdateMode, vClientData[0], vClientData[1], vClientData[2],
                vClientData[3], vClientData[4], vClientData[5], stod(vClientData[6]));

        }

        static string _ConverClientObjectToLine(clsBankClient Client, string Seperator = "#//#")
        {

            string stClientRecord = "";
            stClientRecord += Client.FirstName + Seperator;
            stClientRecord += Client.LastName + Seperator;
            stClientRecord += Client.Email + Seperator;
            stClientRecord += Client.Phone + Seperator;
            stClientRecord += Client.AccountNumber() + Seperator;
            stClientRecord += Client.PinCode + Seperator;
            stClientRecord += to_string(Client.AccountBalance);

            return stClientRecord;

        }

        static  vector <clsBankClient> _LoadClientsDataFromFile()
        {

            vector <clsBankClient> vClients;

            fstream MyFile;
            MyFile.open("Clients.txt", ios::in);//read Mode

            if (MyFile.is_open())
            {

                string Line;


                while (getline(MyFile, Line))
                {

                    clsBankClient Client = _ConvertLinetoClientObject(Line);

                    vClients.push_back(Client);
                }

                MyFile.close();

            }

            return vClients;

        }

        static void _SaveCleintsDataToFile(vector <clsBankClient> vClients)
        {

            fstream MyFile;
            MyFile.open("Clients.txt", ios::out);//overwrite

            string DataLine;

            if (MyFile.is_open())
            {
              
                for (clsBankClient C : vClients)
                {
                    if (C._MarkToDelete != true)
                    {
                        DataLine = _ConverClientObjectToLine(C);
                        MyFile << DataLine << endl;
                    }
                    

                }

                MyFile.close();

            }

        }

        void _Update()
        {
            vector <clsBankClient> _vClients;
            _vClients = _LoadClientsDataFromFile();

            for (clsBankClient& C : _vClients)
            {
                if (C.AccountNumber() == AccountNumber())
                {
                    C = *this;
                    break;
                }

            }

            _SaveCleintsDataToFile(_vClients);

        }

        void _AddDataLineToFile(string  stDataLine)
        {
            fstream MyFile;
            MyFile.open("Clients.txt", ios::out | ios::app);

            if (MyFile.is_open())
            {

                MyFile << stDataLine << endl;

                MyFile.close();
            }

        }

        static clsBankClient _GetEmptyClientObject()
        {
            return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
        }

        string _PrepareTransferLogRecord(clsBankClient& DestinationClient,float Amount,string Seperator = "#//#")
        {
            string TransferRecord = "";
            TransferRecord += clsDate::GetSystemDateTimeString() + Seperator;
            TransferRecord += AccountNumber() + Seperator;
            TransferRecord += DestinationClient.AccountNumber() + Seperator;
            TransferRecord += to_string(Amount) + Seperator;
            TransferRecord += to_string(AccountBalance) + Seperator;
            TransferRecord += to_string(DestinationClient.AccountBalance) + Seperator;
            TransferRecord += CurrentUser.UserName;
            return TransferRecord;
        }

        void _RegisterTransferLog(clsBankClient& DestinationClient, float Amount)
        {
            fstream MyFile;
            MyFile.open("TransferLog.txt", ios::out | ios::app);
            if (MyFile.is_open())
            {
                MyFile << _PrepareTransferLogRecord(DestinationClient, Amount) << endl;
                MyFile.close();
            }
        }

        struct stTransferLog;
        static stTransferLog _ConvertTransferLogLineToRecord(string Line,string Seperator = "#//#")
        {
            vector<string>vTransferLog = clsString::Split(Line, Seperator);
            stTransferLog TransferRecord;
            TransferRecord.DateTime = vTransferLog[0];
            TransferRecord.sAccountNumber = vTransferLog[1];
            TransferRecord.dAccountNumber = vTransferLog[2];
            TransferRecord.Amount = stof(vTransferLog[3]);
            TransferRecord.sBalance = stof(vTransferLog[4]);
            TransferRecord.dBalance = stof(vTransferLog[5]);
            TransferRecord.UserName = vTransferLog[6];
            return TransferRecord;
        }

    public:

        struct stTransferLog
        {
            string DateTime;
            string sAccountNumber;
            string dAccountNumber;
            float Amount;
            float sBalance;
            float dBalance;
            string UserName;
        };

        clsBankClient(enMode Mode, string FirstName, string LastName,
            string Email, string Phone, string AccountNumber, string PinCode,
            float AccountBalance) :
            clsPerson(FirstName, LastName, Email, Phone)

        {
            _Mode = Mode;
            _AccountNumber = AccountNumber;
            _PinCode = PinCode;
            _AccountBalance = AccountBalance;

        }

        void Deposit(double Amount)
        {
            _AccountBalance += Amount;
            Save();
        }

        bool Withdraw(double Amount)
        {
            if (Amount > _AccountBalance)
            {
                return false;
            }
            else
            {
                _AccountBalance -= Amount;
                Save();
            }
        }

        static double GetTotalBalance()
        {
            vector<clsBankClient>vClients;
            vClients = _LoadClientsDataFromFile();

            double TotalBalance = 0;
            for (clsBankClient& C : vClients)
            {
                TotalBalance += C.AccountBalance;
            }
            return TotalBalance;
        }

        bool IsEmpty()
        {
            return (_Mode == enMode::EmptyMode);
        }


        string AccountNumber()
        {
            return _AccountNumber;
        }

        void SetPinCode(string PinCode)
        {
            _PinCode = PinCode;
        }

        string GetPinCode()
        {
            return _PinCode;
        }
        __declspec(property(get = GetPinCode, put = SetPinCode)) string PinCode;

        void SetAccountBalance(float AccountBalance)
        {
            _AccountBalance = AccountBalance;
        }

        float GetAccountBalance()
        {
            return _AccountBalance;
        }
        __declspec(property(get = GetAccountBalance, put = SetAccountBalance)) float AccountBalance;


        static clsBankClient Find(string AccountNumber)
        {


            fstream MyFile;
            MyFile.open("Clients.txt", ios::in);//read Mode

            if (MyFile.is_open())
            {
                string Line;
                while (getline(MyFile, Line))
                {
                    clsBankClient Client = _ConvertLinetoClientObject(Line);
                    if (Client.AccountNumber() == AccountNumber)
                    {
                        MyFile.close();
                        return Client;
                    }

                }

                MyFile.close();

            }

            return _GetEmptyClientObject();
        }

        static clsBankClient Find(string AccountNumber, string PinCode)
        {



            fstream MyFile;
            MyFile.open("Clients.txt", ios::in);//read Mode

            if (MyFile.is_open())
            {
                string Line;
                while (getline(MyFile, Line))
                {
                    clsBankClient Client = _ConvertLinetoClientObject(Line);
                    if (Client.AccountNumber() == AccountNumber && Client.PinCode == PinCode)
                    {
                        MyFile.close();
                        return Client;
                    }

                }

                MyFile.close();

            }
            return _GetEmptyClientObject();
        }

        enum enSaveResults { svFaildEmptyObject = 0, svSucceeded = 1 , svFaildAddNew = 2 , svFaildDelete = 3};

        enSaveResults Save()
        {

            switch (_Mode)
            {
            case enMode::EmptyMode:
            {

                return enSaveResults::svFaildEmptyObject;
            }

            case enMode::UpdateMode:
            {


                _Update();

                return enSaveResults::svSucceeded;

                break;
            }

            case enMode::AddNew:
            {
                if (clsBankClient::IsClientExist(_AccountNumber))
                {
                    return enSaveResults::svFaildAddNew;
                }
                else
                {
                    _AddDataLineToFile(_ConverClientObjectToLine(*this));
                    _Mode = enMode::UpdateMode;
                    return enSaveResults::svSucceeded;
                }
            }

            }



        }

        static bool IsClientExist(string AccountNumber)
        {

            clsBankClient Client1 = clsBankClient::Find(AccountNumber);
            return (!Client1.IsEmpty());
        }

        static clsBankClient GetNewClient(string AccountNumber)
        {
            return clsBankClient(enMode::AddNew, "", "", "", "",AccountNumber,"", 0);
        }

        bool Delete()
        {
            vector<clsBankClient>vClients;
            vClients = _LoadClientsDataFromFile();

            for (clsBankClient& C : vClients)
            {
                if (C.AccountNumber() == _AccountNumber)
                {
                    C._MarkToDelete = true;
                    break;
                }
            }
            _SaveCleintsDataToFile(vClients);
            *this = _GetEmptyClientObject();
            return true;
        }

        static vector<clsBankClient> GetAllClient()
        {
            return _LoadClientsDataFromFile();
        }

        bool Transfer(float Amount, clsBankClient& DestinationClient)
        {
            if (Amount > AccountBalance)
                return false;
            Withdraw(Amount);
            _RegisterTransferLog(DestinationClient, Amount);
            DestinationClient.Deposit(Amount);
            return true;
        }

        static vector<stTransferLog> GetTransferLogList()
        {
            vector<stTransferLog>vTransferLogs;

            fstream MyFile;
            MyFile.open("TransferLog.txt", ios::in);
            if (MyFile.is_open())
            {
                string Line;
                stTransferLog TransferLogRecord;

                while (getline(MyFile, Line))
                {
                    TransferLogRecord = _ConvertTransferLogLineToRecord(Line);
                    vTransferLogs.push_back(TransferLogRecord);
                }
                MyFile.close();
            }
            return vTransferLogs;
        }

    };


