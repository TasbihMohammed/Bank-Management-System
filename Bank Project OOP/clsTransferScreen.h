#pragma once
#include<iostream>
#include<iomanip>
#include"clsScreen.h"
#include"clsInputValidate.h"
#include"clsBankClient.h"
#include"Global.h"

using namespace std;

class clsTransferScreen : protected clsScreen
{
private:
    static void _PrintClientCard(clsBankClient Client)
    {
        cout << "\Client Card:";
        cout << "\n________________________";
        cout << "\nFull Name   : " << Client.FullName();
        cout << "\nAcc. Number : " << Client.AccountNumber();
        cout << "\nBalance     : " << Client.AccountBalance;
        cout << "\n________________________\n";
    }

    static string _ReadAccountNumber(string State)
    {
        string AccountNumber = "";
        cout << "\nPlease Enter Account Number To Transfer "<<State<<" : ";
        AccountNumber = clsInputValidate::ReadString();

        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nAccount number is not found, choose another one: ";
            AccountNumber = clsInputValidate::ReadString();
        }
        return AccountNumber;
    }

    static double _ReadAmount(clsBankClient SourceClient)
    {
        double Amount;
        cout << "\nEnter Transfer Amount:  ";
        Amount = clsInputValidate::ReadNumber<double>();

        while (!Amount>SourceClient.AccountBalance)
        {
            cout << "\nAmount Exceeds The Available Balance,Enter Another Amount: ";
            Amount = clsInputValidate::ReadNumber<double>();
        }
        return Amount;
    }

public:
	static void ShowTransferScreen()
	{

		_DrawScreenHeader("Transfer Screen");

        clsBankClient SourceClient = clsBankClient::Find(_ReadAccountNumber("From"));
        _PrintClientCard(SourceClient);

        clsBankClient DestinationClient = clsBankClient::Find(_ReadAccountNumber("To"));
        _PrintClientCard(DestinationClient);

        double Amount = _ReadAmount(SourceClient);
        char Answer;
        cout << "\nAre You Sure You Want To Perform This Operation?(y/n) ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            if (SourceClient.Transfer(Amount, DestinationClient,CurrentUser.UserName))
            {
                cout << "\nTransfer Done Successfully :-) \n";
            }
            else
            {
                cout << "\nTransfer Faild\n";
            }      
        }
        _PrintClientCard(SourceClient);
        _PrintClientCard(DestinationClient);
	}
};

