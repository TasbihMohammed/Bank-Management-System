#pragma once
#include<iostream>
#include"clsCurrency.h"
#include"clsInputValidate.h"
#include"clsScreen.h"

using namespace std;

class clsUpdateCurrencyRateScreen : protected clsScreen
{
private:
	static void _PrintCurrencyCard(clsCurrency Currency)
	{
		cout << "\nCurrency Card:\n";
		cout << "_____________________________\n";
		cout << "\nCountry    : " << Currency.Country();
		cout << "\nCode       : " << Currency.CurrencyCode();
		cout << "\nName       : " << Currency.CurrencyName();
		cout << "\nRate(1$) = : " << Currency.Rate();
		cout << "\n_____________________________\n";
	}
	static float _ReadRate()
	{
		float NewRate;
		cout << "Enter new Rate: ";
		NewRate= clsInputValidate::ReadNumber<float>();
		return NewRate;
	}

public:
	static void ShowUpdateCurrencyRateScreen()
	{
		_DrawScreenHeader("\tUpdate Currency Screen");

		string CurrencyCode;

		cout << "Please Enter Currency Code: ";
		CurrencyCode = clsInputValidate::ReadString();
		while (!clsCurrency::IsCurrencyExist(CurrencyCode))
		{
			cout << "Currency Is Not Found , Choose Another One: ";
			CurrencyCode = clsInputValidate::ReadString();
		}

		clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);
		_PrintCurrencyCard(Currency);
			
		cout << "\nAre You Sure You Want To Update The Rate Of This Currency? y/n ";
		char Answer='n';
		cin >> Answer;

		if (Answer == 'y' || Answer == 'Y')
		{
			cout << "\n\nUpdate Currency Rate: \n";
			cout << "_____________________________\n";
			Currency.UpdateRate(_ReadRate());
			cout << "\nCurrency Rate Updated Successfully :-) \n";
			_PrintCurrencyCard(Currency);
		}
	}

};

