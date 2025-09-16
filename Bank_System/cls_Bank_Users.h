#pragma once

#include "clsPerson.h"
#include <vector>
#include <fstream>
#include <string>
#include "clsString.h"
#include "clsDate.h"


class cls_Bank_Users : public clsPerson
{
private:


	enum enMode
	{
		Empty_Mode, Update_Mode, Add_Mode, Delete_Mode
	};
	enMode _Mode;
	int _Permission;
	string _User_Name;
	string _Password;
	bool _Mark = false;

	static cls_Bank_Users Convert_Line_To_User_Records(string line, string sepr)
	{
		vector <string> VSplit;
		VSplit = clsString::Split(line, sepr);

		return cls_Bank_Users(VSplit[0], VSplit[1], VSplit[2], VSplit[3], enMode::Update_Mode, VSplit[4],clsUtil::Decryption( VSplit[5],2), stoi(VSplit[6]));

	}
	static vector < cls_Bank_Users> Fill_User_Vector_From_File(string file_name, string sepr)
	{
		vector < cls_Bank_Users> Users;
		fstream File;
		File.open(file_name, ios::in);
		if (File.is_open())
		{
			string line;
			while (getline(File, line))
			{
				Users.push_back(Convert_Line_To_User_Records(line, sepr));

			}
			File.close();
		}
		return Users;

	}
	static cls_Bank_Users Get_Empty_User()
	{
		return cls_Bank_Users("", "", "", "", enMode::Empty_Mode, "", "", 0);
	}
	static string convert_User_Record_To_Line(cls_Bank_Users user, string sepr)
	{


		string line = "";
		line += user.First_Name + sepr;
		line += user.Last_Name + sepr;
		line += user.Email + sepr;
		line += user.Phone + sepr;
		line += user.User_Name() + sepr;
		line += clsUtil::Encryption(user.Password,2) + sepr;
		line += to_string(user.Permission);
		return line;
	}
	void _Add_Data_Line_To_File(string  stDataLine)
	{
		fstream MyFile;
		MyFile.open("Users.txt", ios::out | ios::app);

		if (MyFile.is_open())
		{

			MyFile << stDataLine << endl;

			MyFile.close();
		}

	}
	static void _Save_Users_Data_To_File(string filename, vector <cls_Bank_Users> Users)
	{

		fstream MyFile;
		MyFile.open(filename, ios::out);
		string dataline;
		if (MyFile.is_open())
		{
			for (cls_Bank_Users& User : Users)
			{
				if (User._Mark == false)
				{
					dataline = convert_User_Record_To_Line(User, "***");
					MyFile << dataline << endl;
				}
			}
		}
		MyFile.close();
	}



	void _Update_User()
	{
		vector <cls_Bank_Users> Users;
		Users = Fill_User_Vector_From_File("Users.txt", "***");

		for (cls_Bank_Users& User : Users)
		{
			if (User.User_Name() == User_Name())
			{
				User = *this;
				break;
			}
		}
		_Save_Users_Data_To_File("Users.txt", Users);
	}
	void _Add_User()
	{
		_Add_Data_Line_To_File(convert_User_Record_To_Line(*this, "***"));
	}
	bool _Delete_User()
	{
		vector <cls_Bank_Users> Users;
		Users = Fill_User_Vector_From_File("Users.txt", "***");

		for (cls_Bank_Users& User : Users)
		{
			if (User.User_Name() == User_Name())
			{
				User._Mark = true;
				break;
			}
		}
		_Save_Users_Data_To_File("Users.txt", Users);
		*this = Get_Empty_User();

		return 1;
	}

	


public:



	void Set_Permission(int permission)
	{
		_Permission = permission;
	}
	int Get_Permission()
	{
		return _Permission;
	}
	__declspec(property(get = Get_Permission, put = Set_Permission))int Permission;



	string User_Name()
	{
		return _User_Name;
	}


	void Set_Password(string password)
	{
		_Password = password;
	}
	string Get_Password()
	{
		return _Password;
	}
	__declspec(property(get = Get_Password, put = Set_Password))string Password;


	cls_Bank_Users(string First_Name, string Last_Name, string Email, string Phone, enMode Mode, string User_Name, string Password, int Permission)
		:clsPerson(First_Name, Last_Name, Email, Phone)
	{
		_Mode = Mode;
		_User_Name = User_Name;
		_Password = Password;
		_Permission = Permission;
	}

	bool Is_Empty()
	{
		return (_Mode == enMode::Empty_Mode);
	}

	static cls_Bank_Users Find_User(string user_name)
	{
		vector < cls_Bank_Users> Users = Fill_User_Vector_From_File("Users.txt", "***");
		for (cls_Bank_Users user : Users)
		{
			if (user.User_Name() == user_name)
			{
				return user;
			}
		}
		return Get_Empty_User();
	}
	static cls_Bank_Users Find_User(string user_name,string password)
	{
		vector < cls_Bank_Users> Users = Fill_User_Vector_From_File("Users.txt", "***");
		for (cls_Bank_Users user : Users)
		{
			if (user.User_Name() == user_name && user.Password == password)
			{
				return user;
			}
		}
		return Get_Empty_User();
	}

	static bool Is_User_Exist(string user_name)
	{
		cls_Bank_Users user = Find_User(user_name);
		return (user.User_Name() == user_name);
	}

	static cls_Bank_Users Add_New_User(string user_name)
	{
		return cls_Bank_Users("", "", "", "", enMode::Add_Mode, user_name, "", 0);
	}
	void Delete_User()
	{
		this->_Mode = enMode::Delete_Mode;
	}



	enum enSave_Result
	{
		svFaild_Empty_Object, svSucceeded
	};
	enSave_Result Save_User()
	{
		switch (_Mode)
		{
		case cls_Bank_Users::Empty_Mode:
			return enSave_Result::svFaild_Empty_Object;
			break;

		case cls_Bank_Users::Update_Mode:
			_Update_User();
			return enSave_Result::svSucceeded;
			break;

		case cls_Bank_Users::Add_Mode:
			if (cls_Bank_Users::Is_User_Exist(User_Name()))
			{
				return enSave_Result::svFaild_Empty_Object;
			}
			else
			{
				_Add_User();
				return enSave_Result::svSucceeded;
			}
			break;
		case cls_Bank_Users::Delete_Mode:
			_Delete_User();
			return enSave_Result::svSucceeded;
			break;
		default:
			break;
		}
	}







	static vector <cls_Bank_Users> Get_Users_From_File()
	{
		return Fill_User_Vector_From_File("Users.txt", "***");
	}



	static enum EnPermission
	{
		allPermission = -1,
		showList = 1,
		addClient = 2,
		deletClient = 4,
		updateClient = 8,
		findClient = 16,
		transaction = 32,
		mangerUser = 64,
		RegisterLogin = 128,
		Currancey = 256,


	};

	bool Check_Access_Permission(EnPermission permission)
	{
		if (this->Permission == EnPermission::allPermission)
			return 1;
		if ((permission & this->Permission) == permission)
			return 1;
		else
			return 0;

	}

	


	
	

};

