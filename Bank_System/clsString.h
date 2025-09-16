#pragma once
#include<iostream>
#include<vector>
using namespace std;


class clsString
{
private:
	string _Value;
	static char Invert_Litter(char litter)
	{
		if (isupper(litter))
			return tolower(litter);
		else
			return toupper(litter);
	}
public:
	clsString(string Value = "")
	{
		this->_Value = Value;
	}

	void Set_Value(string Value)
	{
		this->_Value = Value;
	}
	string Get_Value()
	{
		return Value;
	}
	__declspec(property(get = Get_Value, put = Set_Value)) string Value;



	static int Count_Words_In_String(string words)
	{
		string delim = " ";
		int pos = 0;
		int counter = 0;
		string sword;
		while ((pos = words.find(delim)) != std::string::npos)
		{
			sword = words.substr(0, pos + delim.length());

			if (words != "")
				counter++;
			words.erase(0, pos + delim.length());
		}
		if (words != "")
			counter++;
		return counter;
	}
	int Count_Words_In_String()
	{
		return  Count_Words_In_String(_Value);
	}

	static int Count_Char_In_String(string words, char litter)
	{
		int count = 0;
		for (int i = 0;i < words.length();i++)
		{

			if (words[i] == litter)
			{
				count++;
			}
		}
		return count;
	}
	int Count_Char_In_String(char litter)
	{
		return Count_Char_In_String(_Value, litter);
	}

	static string Invert_all_Litters(string words)
	{
		for (int i = 0;i < words.length();i++)
		{
			words[i] = Invert_Litter(words[i]);
		}
		return words;
	}
	string Invert_all_Litters()
	{
		return  Invert_all_Litters(_Value);
	}

	static vector<string> Split(string S1, string Delim)
	{

		vector<string> vString;

		short pos = 0;
		string sWord;


		while ((pos = S1.find(Delim)) != std::string::npos)
		{
			sWord = S1.substr(0, pos); // store the word   
			if (sWord != "")
			{
				vString.push_back(sWord);
			}

			S1.erase(0, pos + Delim.length());  /* erase() until positon and move to next word. */
		}

		if (S1 != "")
		{
			vString.push_back(S1); // it adds last word of the string.
		}

		return vString;

	}
	vector <string> Split(string sepr)
	{
		return   Split(_Value, sepr);
	}







	static string Revers_String(string words)
	{
		vector <string> split = Split(words, " ");

		string Reversed_Word = "";
		for (int i = (split.size() - 1);i >= 0;i--)
		{
			Reversed_Word = Reversed_Word + split[i] + " ";
		}
		return Reversed_Word;
	}
	string Revers_String()
	{
		return   Revers_String(_Value);
	}

	static string Convert_All_Litters_ToUpper(string words)
	{
		for (int i = 0;i < words.length();i++)
		{
			words[i] = toupper(words[i]);
		}
		return words;
	}
	static string Convert_All_Litters_ToLower(string words)
	{
		for (int i = 0;i < words.length();i++)
		{
			words[i] = tolower(words[i]);
		}
		return words;
	}

};
