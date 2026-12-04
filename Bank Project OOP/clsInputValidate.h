#pragma once

#include <iostream>
#include <string>
#include <limits>
#include "clsString.h"
#include "clsDate.h"
#include "clsUtil.h"

using namespace std;

class clsInputValidate
{
private:
    template <typename T>
    static void _EnsureOrder(T& From, T& To)
    {
        if (From > To)
            clsUtil::Swap(From, To);
    }

public:

    template <typename T>
    static bool IsNumberBetween(T Number, T From, T To)
    {
        _EnsureOrder(From, To);
        return (Number >= From && Number <= To);
    }

    static bool IsDateBetween(clsDate Date, clsDate From, clsDate To)
    {
        if (clsDate::IsDate1AfterDate2(From, To))
            clsDate::SwapDates(From, To);

        return (clsDate::IsDate1AfterDate2(Date, From) || clsDate::IsDate1EqualDate2(Date, From))
            && (clsDate::IsDate1BeforeDate2(Date, To) || clsDate::IsDate1EqualDate2(Date, To));
    }

    static bool IsValideDate(clsDate Date)
    {
        return clsDate::IsValidDate(Date);
    }

    template <typename T>
    static T ReadNumber(string ErrorMessage = "")
    {
        T Number;
        while (!(cin >> Number))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << ErrorMessage;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return Number;
    }

    template <typename T>
    static T ReadNumberBetween(T From, T To, string ErrorMessage = "")
    {
        T Number = ReadNumber<T>(ErrorMessage);
        while (!IsNumberBetween(Number, From, To))
        {
            cout << ErrorMessage;
            Number = ReadNumber<T>(ErrorMessage);
        }
        return Number;
    }

    static string ReadString(string ErrorMessage = "Input cannot be empty, Enter again:\n")
    {
        string Input;
        getline(cin >> ws, Input);
        while (Input.empty())
        {
            cout << ErrorMessage;
            getline(cin >> ws, Input);
        }
        return Input;
    }
};