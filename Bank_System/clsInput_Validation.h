#pragma once
#include<iostream>
#include"clsDate.h"
using namespace std;
template<class T>
class clsInput_Validation
{

public:


	
	static bool Is_Number_Between(T num, T from, T to)
	{
		if (num >= from && num <= to)
			return 1;
		else
			return 0;
	}
	
	static bool Is_Date_Between(clsDate day, clsDate start_date1, clsDate end_date1)
	{
		if (!(clsDate::Compare_Two_dates(start_date1, end_date1) == clsDate::EnCompare::Before))
		{
			clsDate::SwapDates(start_date1, end_date1);
		}

		if (!(clsDate::Compare_Two_dates(day, start_date1) == clsDate::EnCompare::Before)
			&& !(clsDate::Compare_Two_dates(day, end_date1) == clsDate::EnCompare::After))
			return 1;
		else
			return 0;
	}

	static T Read_Number(string massage, string Invalid_massage)
	{

		T num;
		cout << massage;
		cin >> num;
		while (cin.fail())
		{
			cin.clear();
			cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			cout << Invalid_massage;
			cin >> num;
		}
		return num;
	}
	

	static int Read_Number_Between(T from, T to, string Massage, string Invalid_Massage)
	{
		T num = Read_Number(Massage, Invalid_Massage);
		while (!(Is_Number_Between(num, from, to)))
		{
			//cout << "\nInvalid Number,Please ";
			num = Read_Number(Massage, Invalid_Massage);
		}
		return num;
	}

	static bool Is_Validation_Date(clsDate date)
	{
		return clsDate::Validation_Date(date);
	}
	static T Read_Positive_Number(string massage, string Invalid_Massage)
	{
		T num = Read_Number(massage, Invalid_Massage);
		while (num < 0)
		{
			cout << "\nInvalid Number\n,Please ";
			num = Read_Number(massage, Invalid_Massage);
		}
		return num;
	}
	static string Read_String(string massage)
	{
		string S1;
		cout << massage;
		getline(cin >> ws, S1);

		return S1;
	}

	static bool Are_You_Sure(string massage)
	{
		char ans;
		cout << massage;
		cin >> ans;
		if (ans == 'y' || ans == 'Y')
			return 1;
		else
			return 0;
	}









};

