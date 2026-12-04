#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsUser.h"
#include"clsInputValidate.h"
#include"clsMainScreen.h"
#include"Global.h"
using namespace std;

class clsLoginScreen : protected clsScreen
{
private:
	static bool _Login()
	{
		bool LoginFailed = false;
		short FailedLoginCount = 0;

		string UserName, Password;
		do
		{
			if (LoginFailed)
			{
				FailedLoginCount++;
				cout << "\nInvalid Username/Password ! \n";
				cout << "You Have " << (3 - FailedLoginCount) << " Trial(s) To Login !\n\n";
			}
			if (FailedLoginCount == 3)
			{
				cout << "You Are Locked After 3 Failed Trials !\n\n";
				return false;
			}
			cout << "\nEnter Username: ";
			UserName = clsInputValidate::ReadString();
			cout << "Enter Password : ";
			Password = clsInputValidate::ReadString();

			CurrentUser = clsUser::Find(UserName, Password);
			LoginFailed = CurrentUser.IsEmpty();
		} while (LoginFailed);

		CurrentUser.RegesterLogin();
		clsMainScreen::ShowMainMenu();

		return true;
	}
public:
	static bool ShowLoginScreen()
	{
		system("cls");
		_DrawScreenHeader("\t\tLOGIN SCREEN");
		return _Login();
	}
};

