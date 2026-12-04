#include<iostream>
#include"clsLoginScreen.h"
using namespace std;


int main()
{
	static short Trials = 3;
	while (true)
	{
		if (!clsLoginScreen::ShowLoginScreen())
		{
			break;
		}		
	}

	return 0;
}
