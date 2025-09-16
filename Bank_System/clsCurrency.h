#pragma once

#include "clsPerson.h"
#include <vector>
#include <fstream>
#include <string>
#include "clsString.h"


class clsCurrency
{
	enum enMode
	{
		Empty, Update
	};

	enMode _Mode;
	string _Country_Name;
	string _Code;
	string _Currency_Name;
	double _Rate = 0;

	static clsCurrency _Convert_Line_To_Records(string line)
	{
		vector <string> record = clsString::Split(line, "***");

		return clsCurrency(enMode::Update, record[0], record[1], record[2], stod(record[3]));
	}
	static string _Convert_Records_To_Line(clsCurrency record, string sepr)
	{
		string line = "";
		line += record._Country_Name + sepr;
		line += record._Code + sepr;
		line += record._Currency_Name + sepr;
		line += to_string(record._Rate);

		return line;
	}
	static vector <clsCurrency> _Fill_Vector_From_File(string file_name)
	{
		vector <clsCurrency> X;

		fstream File;
		File.open(file_name, ios::in);
		if (File.is_open())
		{
			string line;
			while (getline(File, line))
			{
				X.push_back(_Convert_Line_To_Records(line));
			}
		}
		File.close();
		return X;
	}
	static void Save_Date_To_File(vector <clsCurrency> info,string file_name)
	{
		fstream File;
		File.open(file_name, ios::out);
		if (File.is_open())
		{
			for (clsCurrency x : info)
			{
				File << _Convert_Records_To_Line(x, "***") << endl;
			}
		}
		File.close();
	}


	void _Update()
	{
		vector <clsCurrency> records = _Fill_Vector_From_File("Currency.txt");

		for (clsCurrency& record : records)
		{
			if (record.Code() == Code())
			{
				record = *this;
				break;
			}
		}
		Save_Date_To_File(records, "Currency.txt");
	}

public:

	clsCurrency(enMode Mode, string Country_Name, string Code, string Currency_Name, double Rate)
	{
		_Mode = Mode;
		_Country_Name = Country_Name;
		_Code = Code;
		_Currency_Name = Currency_Name;
		_Rate = Rate;
	}
	string Country_Name()
	{
		return _Country_Name;
	}
	string Code()
	{
		return _Code;
	}
	string Currency_Name()
	{
		return _Currency_Name;
	}
	double Rate()
	{
		return _Rate;
	}

	bool Is_Empty()
	{
		return (_Mode == enMode::Empty);
	}
	static bool Is_Currency_Exist(string currency_code)
	{
		clsCurrency C = clsCurrency::Find_By_Code(currency_code);
		return (!C.Is_Empty());
	}




	void Update_Rate(double new_rate)
	{
		_Rate = new_rate;
		_Update();
	}
	static clsCurrency Find_By_Country(string country)
	{
		country = clsString::Convert_All_Litters_ToUpper(country);

		vector <clsCurrency> info = _Fill_Vector_From_File("Currency.txt");

		for (clsCurrency c : info)
		{
			if (country == clsString::Convert_All_Litters_ToUpper(c.Country_Name()))
			{
				return c;
			}
		}
		return clsCurrency(enMode::Empty, "", "", "", 0);
	}
	static clsCurrency Find_By_Code(string code)
	{
		code = clsString::Convert_All_Litters_ToUpper(code);


		vector <clsCurrency> info = _Fill_Vector_From_File("Currency.txt");

		for (clsCurrency c : info)
		{
			if (code == clsString::Convert_All_Litters_ToUpper(c.Code()))
			{
				return c;
			}
		}
		return clsCurrency(enMode::Empty, "", "", "", 0);
	}

	static vector <clsCurrency> Get_Currency_From_File()
	{
		return _Fill_Vector_From_File("Currency.txt");
	}

};