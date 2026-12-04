#pragma once
#include<iostream>
#include"clsCurrency.h"
#include"clsInputValidate.h"
#include"clsScreen.h"
using namespace std;
class clsFindCurrencyScreen : protected clsScreen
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
	static void _ShowResult(clsCurrency Currency)
	{
		if (!Currency.IsEmpty())
		{
			cout << "\nCurrency Found :-) \n";
			_PrintCurrencyCard(Currency);
		}
		else
		{
			cout << "\nCurrency Not Found :-( \n";
		}
	}
	
	static void _FindCurrencyByCode()
	{
		string CurrencyCode;
		cout << "Please Enter Currency Code: ";
		CurrencyCode=clsInputValidate::ReadString() ;
		clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);
		_ShowResult(Currency);
	}
	static void _FindCurrencyByCountryName()
	{
		string CountryName;
		cout << "Please Enter Country Name: ";
		CountryName=clsInputValidate::ReadString() ;
		clsCurrency Currency = clsCurrency::FindByCountry(CountryName);
		_ShowResult(Currency);
	}

public:
	static void ShowFindCurrencyScreen()
	{
		_DrawScreenHeader("\t  Find Currency Screen");

		short Answer;
		cout << "Find By: [1]Code or [2]Country: ";
		Answer = clsInputValidate::ReadNumberBetween<short>(1, 2,"Invalid Choise, Try Again! ");

		if (Answer == 1)
		{
			_FindCurrencyByCode();
		}
		else
		{
			_FindCurrencyByCountryName();
		}
		



	}
};

