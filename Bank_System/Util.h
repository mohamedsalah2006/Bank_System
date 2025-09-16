#pragma once
#include<iostream>

using namespace std;
class clsUtil
{
public:
	static void Srand()
	{
		srand((unsigned)time(NULL));
	}
	static int Random_Number(int from, int to)
	{
		return (rand() % (to - from + 1) + from);
	}
	static char Random_Small_Litter()
	{
		return char(Random_Number(97, 122));
	}
	static char Random_Capital_Litter()
	{
		return char(Random_Number(65, 90));
	}
	static char Random_Special_Charcter()
	{
		return char(Random_Number(33, 47));
	}
	static char Random_Mix_Litter()
	{
		int x = Random_Number(60, 122);
		if (x > 90 || x < 97)
			x = Random_Number(60, 90);
		return char(x);
	}

	static string Generate_Word_OF_Capital_Litters(int word_Lenght)
	{
		string word = "";
		for (int i = 0;i < word_Lenght;i++)
		{
			word += Random_Capital_Litter();
		}
		return word;
	}
	static string Generate_Word_OF_Small_Litters(int word_Lenght)
	{
		string word = "";
		for (int i = 0;i < word_Lenght;i++)
		{
			word += Random_Small_Litter();
		}
		return word;
	}
	static string Generate_Word_OF_Mix_Litters(int word_Lenght)
	{
		string word = "";
		for (int i = 0;i < word_Lenght;i++)
		{
			word += Random_Mix_Litter();
		}
		return word;
	}

	static string Generate_Key_Of_Capital_Litters()
	{
		string key = "";
		for (int i = 0;i < 3;i++)
		{
			key += Generate_Word_OF_Capital_Litters(4) + "-";
		}
		
		return key + Generate_Word_OF_Capital_Litters(4);
	}
	static string Generate_Key_Of_Small_Litters()
	{
		string key = "";
		for (int i = 0;i < 3;i++)
		{
			key += Generate_Word_OF_Small_Litters(4) + "-";
		}
		return key + Generate_Word_OF_Small_Litters(4);
	}
	static string Generate_Key_Of_Mix_Litters()
	{
		string key = "";
		for (int i = 0;i < 3;i++)
		{
			key += Generate_Word_OF_Mix_Litters(4) + "-";
		}
		return key + Generate_Word_OF_Mix_Litters(4);
	}

	static string Generate_Keys_Of_Capital_Litters(int num_key)
	{
		string keys = "";
		for (int i = 0;i < num_key;i++)
		{
			keys += Generate_Key_Of_Capital_Litters() + "\n";
		}
		return keys;
	}
	static string Generate_Keys_Of_Small_Litters(int num_key)
	{
		string keys = "";
		for (int i = 0;i < num_key;i++)
		{
			keys += Generate_Key_Of_Small_Litters() + "\n";
		}
		return keys;
	}
	static string Generate_Keys_Of_Mix_Word(int num_key)
	{
		string keys = "";
		for (int i = 0;i < num_key;i++)
		{
			keys += Generate_Key_Of_Mix_Litters() + "\n";
		}
		return keys;
	}

	static void Swap(int& x, int& y)
	{
		int temp;
		temp = x;
		x = y;
		y = temp;
	}
	static void Swap(double& x, double& y)
	{
		int temp;
		temp = x;
		x = y;
		y = temp;
	}
	static void Swap(string& x, string& y)
	{
		string temp;
		temp = x;
		x = y;
		y = temp;
	}

	static void Shuffle_Array(int arr[100], int arr_lenght)
	{
		for (int i = 0;i < arr_lenght;i++)
		{
			Swap(arr[Random_Number(1, arr_lenght) - 1], arr[Random_Number(1, arr_lenght) - 1]);
		}
	}
	static void Shuffle_Array(string arr[100], int arr_lenght)
	{
		for (int i = 0;i < arr_lenght / 2;i++)
		{
			Swap(arr[Random_Number(1, arr_lenght) - 1], arr[Random_Number(1, arr_lenght) - 1]);
		}
	}

	static void Fill_Array_With_Random_Number(int arr[100], int arr_lenght, int from, int to)
	{
		for (int i = 0;i < arr_lenght;i++)
		{
			arr[i] = Random_Number(from, to);
		}
	}
	static void Fill_Array_With_Random_Words_Capital_Litters(string arr[100], int arr_lenght, int word_lenght)
	{
		for (int i = 0;i < arr_lenght;i++)
		{
			arr[i] = Generate_Word_OF_Capital_Litters(word_lenght);
		}
	}
	static void Fill_Array_With_Random_Words_Small_Litters(string arr[100], int arr_lenght, int word_lenght)
	{
		for (int i = 0;i < arr_lenght;i++)
		{
			arr[i] = Generate_Word_OF_Small_Litters(word_lenght);
		}
	}
	static void Fill_Array_With_Random_Words_Mix_Litters(string arr[100], int arr_lenght, int word_lenght)
	{
		for (int i = 0;i < arr_lenght;i++)
		{
			arr[i] = Generate_Word_OF_Mix_Litters(word_lenght);
		}
	}

	static void reset_screen()
	{
		system("cls");
		system("color 0F");
	}

	static string Print_Text_Int_Number(int int_number)
	{


		if (int_number < 0)
			return "Negative " + Print_Text_Int_Number(-1 * int_number);

		if (int_number >= 0 && int_number <= 19)
		{
			string arr[] = { "", "One","Two","Three","Four","Five","Six","Seven","Eight","Nine",
			"Ten","Eleven","Twelve","Therteen","Fourteen","Fifteen","Sixteen","Seventeen","Eighteen","Ninteen" };
			return arr[int_number];
		}
		if (int_number >= 20 && int_number <= 99)
		{
			string arr[]{ "","","Twenty","Therty","Fourty","Fifty","Sixty","Seventy","Eighty","Ninty" };
			return arr[int_number / 10] + " " + Print_Text_Int_Number(int_number % 10);
		}
		if (int_number >= 100 && int_number < 200)
		{
			return "One Hundred " + Print_Text_Int_Number(int_number % 100);
		}
		if (int_number >= 200 && int_number < 1000)
		{
			return Print_Text_Int_Number(int_number / 100) + " Hundreds " + Print_Text_Int_Number(int_number % 100);
		}
		if (int_number >= 1000 && int_number < 2000)
		{
			return "One Thounds " + Print_Text_Int_Number(int_number % 1000);
		}
		if (int_number >= 2000 && int_number < 1000000)
		{
			return Print_Text_Int_Number(int_number / 1000) + " Thounds " + Print_Text_Int_Number(int_number % 1000);
		}
		if (int_number >= 1000000 && int_number < 2000000)
		{
			return "One Million " + Print_Text_Int_Number(int_number % 1000000);
		}
		if (int_number >= 2000000 && int_number < 1000000000)
		{
			return Print_Text_Int_Number(int_number / 1000000) + " Millions " + Print_Text_Int_Number(int_number % 1000000);
		}
		if (int_number >= 1000000000 && int_number < 2000000000)
		{
			return "One Billion " + Print_Text_Int_Number(int_number % 1000000000);
		}
		else
		{
			return Print_Text_Int_Number(int_number / 1000000000) + " Billions " + Print_Text_Int_Number(int_number % 1000000000);
		}

	}
	static string Print_Text_Double_Number(double D_number)
	{
		int int_number = D_number;
		int frac_number = (D_number - int_number) * 1000;

		if (frac_number == 0)
			return Print_Text_Int_Number(int_number);
		else
			return Print_Text_Int_Number(int_number) + clsUtil::RED + " poit " + clsUtil::RESET + Print_Text_Int_Number(frac_number);
	}

	static string Encryption(string word,int key)
	{
		for (char& x : word)
		{
			x = char(x + key);
		}
		return word;
	}
	static string Decryption(string word, int key)
	{
		for (char& x : word)
		{
			x = char(x - key);
		}
		return word;
	}

	// ???? ANSI ???????
	static const string RED;
	static const string GREEN;
	static const string YELLOW;
	static const string BLUE;
	static const string MAGENTA;
	static const string CYAN;
	static const string RESET;









};

const string clsUtil::RED = "\033[31m";
const string clsUtil::GREEN = "\033[32m";
const string clsUtil::YELLOW = "\033[33m";
const string clsUtil::BLUE = "\033[34m";
const string clsUtil::MAGENTA = "\033[35m";
const string clsUtil::CYAN = "\033[36m";
const string clsUtil::RESET = "\033[0m";