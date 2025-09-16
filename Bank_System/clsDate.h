#pragma once
#pragma warning(disable:4996)

#include<iostream>
#include<string>
#include"clsString.h"

using namespace std;


class clsDate
{
private:


	int Days;
	int Months;
	int Years;






	clsDate Line_To_Record(string line, string sepr = "/")
	{
		clsDate date;
		vector <string> VSplit = clsString::Split(line, sepr);

		date.Days = stoi(VSplit[0]);
		date.Months = stoi(VSplit[1]);
		date.Years = stoi(VSplit[2]);

		return date;

	}





public:



	clsDate()
	{

		time_t t = time(0);
		tm* now = localtime(&t);
		this->Years = now->tm_year + 1900;
		this->Months = now->tm_mon + 1;
		this->Days = now->tm_mday;

	}
	clsDate(string date)
	{
		vector <string> words = clsString::Split(date, "/");
		*this = Line_To_Record(date, "/");
	}
	clsDate(int days, int months, int years)
	{

		this->Days = days;
		this->Months = months;
		this->Years = years;
	}
	clsDate(int days, int year)
	{
		*this = Get_Date_From_Order(days, year);
	}

	void Set_Days(int Days)
	{
		this->Days = Days;
	}
	int Get_Days()
	{
		return Days;
	}
	__declspec(property(get = Get_Days, put = Set_Days))int Days;

	void Set_Months(int Months)
	{
		this->Months = Months;
	}
	int Get_Months()
	{
		return Months;
	}
	__declspec(property(get = Get_Months, put = Set_Months))int Months;

	void Set_Years(int Years)
	{
		this->Years = Years;
	}
	int Get_Years()
	{
		return Years;
	}
	__declspec(property(get = Get_Years, put = Set_Years))int Years;




	void Print_Date()
	{
		cout << this->Days << "/" << this->Months << "/" << this->Years << endl;
	}
	string Get_String_Date_D_M_Y()
	{
		string date;
		date = to_string(this->Days) + "/" + to_string(this->Months) + "/" + to_string(this->Years) ;
		return date;
	}
	string Get_String_Time_H_M_S()
	{
		int Hours, Minuits, Seconds;
		time_t t = time(0);
		tm* now = localtime(&t);
		Hours = now->tm_hour;
		Minuits = now->tm_min;
		Seconds = now->tm_sec;

		string sTime = to_string(Hours) + ":" + to_string(Minuits) + ":" + to_string(Seconds);

		return sTime;
	}
	string Get_String_Full_System_Time_Date_H_S_M_D_M_Y()
	{
		

		return Get_String_Date_D_M_Y() + " - " + Get_String_Time_H_M_S();
	}


	static clsDate Get_Date_Now()
	{
		int Days, Months, Years;
		time_t t = time(0);
		tm* now = localtime(&t);
		Years = now->tm_year + 1900;
		Months = now->tm_mon + 1;
		Days = now->tm_mday;
	
		return clsDate(Days, Months, Years);

	}


	static bool Check_Leap_Year(int year)
	{
		return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
	}
	bool Check_Leap_Year()
	{
		return Check_Leap_Year(Years);
	}

	static void Print_Month_Calendar(int month, int year)
	{
		int current = Index_Day(1, month, year);
		int NumberOfDay = Number_Of_Days_In_Month(month, year);

		cout << "\n---------------------[" << ShowMonthName(month) << "]---------------------\n\n";

		cout << "  Sun  Mon  Tue  Wed  Thu  Fri  Sat\n";
		int i = 0;
		for (i = 0;i < current;i++)
		{
			cout << "     ";
		}
		for (int x = 1;x <= NumberOfDay;x++)
		{
			printf("%5d", x);
			if (++i == 7)
			{
				cout << "\n";
				i = 0;
			}
		}







		cout << "\n-----------------------------------------------\n\n";


	}
	void Print_Month_Calendar()
	{
		Print_Month_Calendar(this->Months, this->Years);
	}

	static void Print_Year_Calendar(int year)
	{
		cout << "\n---------------------------------------------------[" << year << "]---------------------------------------------------\n\n";
		int x = 0;
		for (int i = 1;i <= 12;i++)
		{
			Print_Month_Calendar(i, year);
		}
	}
	void Print_Year_Calendar()
	{
		Print_Year_Calendar(this->Years);
	}

	static bool Validation_Date(clsDate date)
	{

		if (date.Days < 1 || date.Days>31)
			return 0;

		if (date.Months > 12 || date.Months < 1)
			return 0;

		if (date.Years < 1)
			return 0;




		if (date.Days > Number_Of_Days_In_Month(date.Months, date.Years) || date.Days < 1)
			return 0;

		return 1;
	}
	bool Validation_Date()
	{
		return  Validation_Date(*this);
	}

	static int Number_Of_Days_From_Date_To_Now(clsDate date)
	{

		clsDate NowDate;
		time_t t = time(0);
		tm* now = localtime(&t);
		NowDate.Years = now->tm_year + 1900;
		NowDate.Months = now->tm_mon + 1;
		NowDate.Days = now->tm_mday;

		return Diffrince_Between_Date1_and_Date2(NowDate, date);
	}
	int Number_Of_Days_From_Date_To_Now()
	{
		return  Number_Of_Days_From_Date_To_Now(*this);
	}

	static int Number_Of_Days_In_Year(int year)
	{
		return (Check_Leap_Year(year)) ? 366 : 365;
	}
	int Number_Of_Days_In_Year()
	{
		return  Number_Of_Days_In_Year(Years);
	}


	static bool Is_Date1_After_Date2(clsDate date1, clsDate date2)
	{
		if (date1.Years > date2.Years)
		{
			return 1;
		}
		else  if (date1.Years = date2.Years)
		{
			if (Total_Days_From_Beginning_Year(date1.Days, date1.Months, date1.Years) > Total_Days_From_Beginning_Year(date2.Days, date2.Months, date2.Years))
				return 1;
			return 0;
		}
		else
		{
			return 0;
		}
	}
	bool Is_Date1_After_Date2(clsDate date2)
	{
		return  Is_Date1_After_Date2(*this, date2);
	}

	static bool Is_Date1_Equel_Date2(clsDate date1, clsDate date2)
	{
		return ((date1.Years == date2.Years) && (date1.Months == date2.Months) && (date1.Days == date2.Days));

	}
	bool Is_Date1_Equel_Date2(clsDate date2)
	{
		return   Is_Date1_Equel_Date2(*this, date2);
	}

	static bool Check_Date1_Befor_Date2(clsDate date1, clsDate date2)
	{
		return (!(Is_Date1_After_Date2(date1, date2)) && !(Is_Date1_Equel_Date2(date1, date2)));
	}
	bool Is_Date1_Befor_Date2(clsDate date2)
	{
		return Check_Date1_Befor_Date2(*this, date2);
	}

	static int Diffrince_Between_Date1_and_Date2(clsDate date1, clsDate date2)
	{
		int diffrince = 0;
		if (!(Is_Date1_Equel_Date2(date1, date2)))
		{
			int Sign = 1;
			if (!(Is_Date1_After_Date2(date1, date2)))
			{
				SwapDates(date1, date2);
				Sign = -1;
			}

			while (date1.Years > date2.Years)
			{
				diffrince = diffrince + Number_Of_Days_In_Year(date1.Years);
				date1.Years--;
			}
			diffrince = diffrince + (Total_Days_From_Beginning_Year(date1.Days, date1.Months, date1.Years) - Total_Days_From_Beginning_Year(date2.Days, date2.Months, date2.Years));
			return diffrince * Sign;

		}
		return 0;
	}
	int Diffrince_Between_Date1_and_Date2(clsDate date2)
	{
		return Diffrince_Between_Date1_and_Date2(*this, date2);
	}

	static int Index_Day(int day, int month, int year)
	{
		int a, y, m;

		a = (14 - month) / 12;
		y = year - a;
		m = month + (12 * a) - 2;

		return (day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;
	}
	int Index_Day()
	{
		return  Index_Day(Days, Months, Years);
	}

	static string ShowDayName(int day, int month, int year)
	{
		int index_day = Index_Day(day, month, year);
		string arr[] = { "Sun","Mon","Tue","Wed","Thu","Fri","Sat" };

		return arr[index_day];
	}
	string ShowDayName()
	{
		return   ShowDayName(Days, Months, Years);
	}

	static string ShowMonthName(int month)
	{
		string arr[] = { "Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec" };
		return arr[month - 1];
	}
	string ShowMonthName()
	{

		return ShowMonthName(Months);
	}

	static int Total_Days_From_Beginning_Year(int day, int month, int year)
	{
		int NumberDay = 0;
		for (int i = 1;i < month;i++)
		{
			NumberDay = NumberDay + Number_Of_Days_In_Month(i, year);
		}
		return NumberDay + day;
	}
	int Total_Days_From_Beginning_Year()
	{
		return Total_Days_From_Beginning_Year(Days, Months, Years);
	}

	static clsDate Add_One_Day_On_Date(clsDate& date)
	{
		if (!(Is_Last_Day_In_month(date)))
		{
			date.Days++;
		}
		else if (!(Is_Last_month_In_year(date)))
		{
			date.Days = 1;
			date.Months++;
		}
		else
		{
			date.Days = 1;
			date.Months = 1;
			date.Years++;
		}
		return date;
	}
	clsDate Add_One_Day_On_Date()
	{
		return  Add_One_Day_On_Date(*this);
	}

	static clsDate Add_Days_On_Date(clsDate& date, int add_days)
	{

		for (int i = 0;i < add_days;i++)
		{
			date = Add_One_Day_On_Date(date);
		}
		return date;
	}
	clsDate Add_Days_On_Date(int add_days)
	{
		return Add_Days_On_Date(*this, add_days);
	}

	static void SwapDates(clsDate& date1, clsDate& date2)
	{
		clsDate temp;
		temp = date1;
		date1 = date2;
		date2 = temp;
	}

	static bool Is_Last_Day_In_month(clsDate date)
	{
		return (Number_Of_Days_In_Month(date.Months, date.Years) == date.Days);
	}
	bool Is_Last_Day_In_month()
	{
		return  Is_Last_Day_In_month(*this);
	}

	static bool Is_Last_month_In_year(clsDate date)
	{
		return (date.Months == 12);
	}
	bool Is_Last_month_In_year()
	{
		return Is_Last_month_In_year(*this);
	}

	static int Number_Of_Days_In_Month(int month, int year)
	{
		int arr[] = { 31,30,31,30,31,30,31,31,30,31,30,31 };

		if (month > 12 || month < 1)
		{
			return 0;
		}
		return (month == 2) ? (Check_Leap_Year(year) ? 29 : 28) : arr[month - 1];

	}
	int Number_Of_Days_In_Month()
	{
		return   Number_Of_Days_In_Month(Months, Years);
	}

	static clsDate Get_Date_From_Order(int days, int year)
	{
		clsDate date;
		date.Years = year;
		date.Months = 1;


		int i = 1;
		for (i = 1;i <= 12;i++)
		{
			if (days > Number_Of_Days_In_Month(i, year))
			{
				days = days - Number_Of_Days_In_Month(i, year);
				date.Months = i + 1;
			}
			else
			{

				break;
			}

		}
		date.Days = days;

		return date;
	}


	static clsDate Add_One_Week_On_Date(clsDate& date)
	{

		return Add_Days_On_Date(date, 7);
	}
	clsDate Add_One_Week_On_Date()
	{
		return  Add_One_Week_On_Date(*this);
	}

	static clsDate Add_Weeks_On_Days(clsDate date, int Weeks)
	{

		return  Add_Days_On_Date(date, Weeks * 7);
	}
	clsDate Add_Weeks_On_Days(int Weeks)
	{
		return  Add_Weeks_On_Days(*this, Weeks);
	}

	static clsDate Add_One_Month_On_Date(clsDate date)
	{
		clsDate after = date;
		if (!(Is_Last_month_In_year(date)))
		{
			after.Months++;
		}
		else
		{
			after.Months = 1;
			after.Years++;
		}
		if (date.Days > Number_Of_Days_In_Month(date.Months, date.Years))
		{
			date.Days = Number_Of_Days_In_Month(date.Months, date.Years);
		}
		return after;
	}
	clsDate Add_One_Month_On_Date()
	{
		return Add_One_Month_On_Date(*this);
	}

	static clsDate Add_Months_On_Date(clsDate& date, int months)
	{


		for (int i = 1;i <= months;i++)
		{
			date = Add_One_Month_On_Date(date);
		}
		return date;
	}
	clsDate Add_Months_On_Date(int months)
	{
		return Add_Months_On_Date(*this, months);
	}

	static clsDate Add_One_Year_On_Date(clsDate& date)
	{
		date.Years++;
		return date;
	}
	clsDate Add_One_Year_On_Date()
	{
		return  Add_One_Year_On_Date(*this);
	}

	static clsDate Add_Years_On_Date(clsDate& date, int years)
	{
		date.Years += years;
		return date;
	}
	clsDate Add_Years_On_Date(int years)
	{
		return Add_Years_On_Date(*this, years);
	}



	static clsDate Sub_One_Day_On_Date(clsDate& date)
	{
		if (date.Days == 1)
		{
			if (date.Months == 1)
			{
				date.Months = 12;
				date.Years--;
				date.Days = 31;
			}
			else
			{
				date.Months--;
				date.Days = Number_Of_Days_In_Month(date.Months, date.Years);
			}

		}
		else
		{
			date.Days--;
		}
		return date;
	}
	static clsDate Sub_Days_On_Date(clsDate& date, int add_days)
	{

		for (int i = 0;i < add_days;i++)
		{
			date = Sub_One_Day_On_Date(date);
		}
		return date;
	}
	static clsDate Sub_One_Week_On_Date(clsDate& date)
	{
		date = Sub_Days_On_Date(date, 7);
		return date;
	}
	static clsDate Sub_Weeks_On_Days(clsDate& date, int Weeks)
	{
		for (int i = 0;i < Weeks;i++)
		{
			date = Sub_One_Week_On_Date(date);
		}
		return date;
	}
	static clsDate Sub_One_Month_On_Date(clsDate& date)
	{
		if (date.Months == 1)
		{
			date.Months = 12;
			date.Years--;
		}
		else
		{
			date.Months--;
		}
		if (date.Days > Number_Of_Days_In_Month(date.Months, date.Years))
		{
			date.Days = Number_Of_Days_In_Month(date.Months, date.Years);
		}
		return date;
	}
	static clsDate Sub_Months_On_Date(clsDate& date, int months)
	{
		for (int i = 0;i < months;i++)
		{
			date = Sub_One_Month_On_Date(date);
		}
		return date;
	}
	static clsDate Sub_One_Year_On_Date(clsDate& date)
	{
		date.Years--;
		return date;
	}
	static clsDate Sub_Years_On_Date(clsDate& date, int years)
	{
		date.Years -= years;
		return date;
	}





	enum EnCompare
	{
		Before,
		After,
		Equel
	};
	static EnCompare Compare_Two_dates(clsDate date1, clsDate date2)
	{

		if (Is_Date1_After_Date2(date1, date2))
			return EnCompare::After;
		else if (Check_Date1_Befor_Date2(date1, date2))
			return EnCompare::Before;
		else
			return EnCompare::Equel;
	}
	static bool Is_Overlap_Of_Tow_Periods(clsDate start_date1, clsDate end_date1, clsDate start_date2, clsDate end_date2)
	{
		if ((Compare_Two_dates(end_date2, start_date1) == EnCompare::Before) ||
			Compare_Two_dates(start_date2, end_date1) == EnCompare::After)
			return 0;
		else
			return 1;

	}




};

