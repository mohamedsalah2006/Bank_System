#pragma once
#include <iostream>
#include "Util.h"
#include "clsBank_Client.h"
#include "clsInput_Validation.h"
#include "cls_Bank_Users.h"
#include "Global.h"
#include "clsDate.h"
#include "clsCurrency.h"


using namespace std;
class clsScreen
{
private:


	static int Read_Permission()
	{
		cls_Bank_Users::EnPermission;
		int Permission = 0;
		char ans = 'n';
		cout << "\t\t\t\tDo You Want TO Giv Full Access? y/n : ";
		cin >> ans;
		if (ans == 'y' || ans == 'Y')
			return Permission = cls_Bank_Users::EnPermission::allPermission;

		cout << "\n\t\t\t\tDo You Want To Give Access To : \n";

		cout << "\n\t\t\t\tShow Client List : ";
		cin >> ans;
		if (ans == 'y' || ans == 'Y')
			Permission += cls_Bank_Users::EnPermission::showList;

		cout << "\n\t\t\t\tAdd New Client : ";
		cin >> ans;
		if (ans == 'y' || ans == 'Y')
			Permission += cls_Bank_Users::EnPermission::addClient;

		cout << "\n\t\t\t\tDelete Client : ";
		cin >> ans;
		if (ans == 'y' || ans == 'Y')
			Permission += cls_Bank_Users::EnPermission::deletClient;

		cout << "\n\t\t\t\tUpdate Client : ";
		cin >> ans;
		if (ans == 'y' || ans == 'Y')
			Permission += cls_Bank_Users::EnPermission::updateClient;

		cout << "\n\t\t\t\tFind Client : ";
		cin >> ans;
		if (ans == 'y' || ans == 'Y')
			Permission += cls_Bank_Users::EnPermission::findClient;

		cout << "\n\t\t\t\tTransaction : ";
		cin >> ans;
		if (ans == 'y' || ans == 'Y')
			Permission += cls_Bank_Users::EnPermission::transaction;

		cout << "\n\t\t\t\tManger User : ";
		cin >> ans;
		if (ans == 'y' || ans == 'Y')
			Permission += cls_Bank_Users::EnPermission::mangerUser;

		cout << "\n\t\t\t\tLogin Register : ";
		cin >> ans;
		if (ans == 'y' || ans == 'Y')
			Permission += cls_Bank_Users::EnPermission::RegisterLogin;
		cout << "\n\t\t\t\tCurrency : ";
		cin >> ans;
		if (ans == 'y' || ans == 'Y')
			Permission += cls_Bank_Users::EnPermission::Currancey;

		return Permission;
	}

protected:
	static void _DrawScreenHeader(string Title, string SubTitle = "")
	{
		cout << "\t\t\t\t" << clsUtil::YELLOW << "------------------------------------------------------" << clsUtil::RESET << "\n";

		cout << "\t\t\t\t\t\t\t" << Title << "\n\n";
		cout << "\t\t\t\t\t\t\t" << SubTitle << "\n";

		cout << "\t\t\t\t" << clsUtil::YELLOW << "------------------------------------------------------" << clsUtil::RESET << "\n";

		clsDate date;
		cout << "\n\n\t\t\t\tDate : "<< date.Get_String_Full_System_Time_Date_H_S_M_D_M_Y();
		

		cout << "\n\t\t\t\tUser Name : " << Current_User.First_Name << " " << Current_User.Last_Name << "\n\n";


		cout << "\t\t\t\t" << clsUtil::YELLOW << "------------------------------------------------------" << clsUtil::RESET << "\n";
	}

	static void _Print_Client(clsBank_Client client)
	{
		cout << "\n\t\t\t\t--------------------- Client Card ---------------------\n";
		cout << "\t\t\t\tFirst Name      : " << client.First_Name << endl;
		cout << "\t\t\t\tLast Name       : " << client.Last_Name << endl;
		cout << "\t\t\t\tFull Name       : " << client.First_Name << " " << client.Last_Name << endl;
		cout << "\t\t\t\tPhone Number    : " << client.Phone << endl;
		cout << "\t\t\t\tAccount Number  : " << client.Account_Number() << endl;
		cout << "\t\t\t\tEmail           : " << client.Email << endl;
		cout << "\t\t\t\tPIN Code        : " << client.PIN_Code << endl;
		cout << "\t\t\t\tAccount Balance : " << client.Account_Balance << endl;
		cout << "\n\t\t\t\t------------------------------------------------------\n";
	}
	static void Read_Client_Info(clsBank_Client& client)
	{

		client.First_Name = clsInput_Validation<string>::Read_String("\t\t\t\tEnter First Name      : ");
		client.Last_Name = clsInput_Validation<string>::Read_String("\t\t\t\tEnter Last Name       : ");
		client.Email = clsInput_Validation<string>::Read_String("\t\t\t\tEnter Email           : ");
		client.Phone = clsInput_Validation<string>::Read_String("\t\t\t\tEnter Phone           : ");
		client.PIN_Code = clsInput_Validation<string>::Read_String("\t\t\t\tEnter PIN Code        : ");
		client.Account_Balance = (clsInput_Validation<double>::Read_Number("\t\t\t\tEnter Account Balance : ", "\t\t\t\tInvalid Number Please Enter Account Balance Again : "));
		cout << "\t\t\t\t" << clsUtil::YELLOW << "======================================================" << clsUtil::RESET << "\n";

	}

	static void Print_User(cls_Bank_Users user)
	{
		cout << "\n\t\t\t\t--------------------- User Card ---------------------\n";
		cout << "\t\t\t\tFirst Name  : " << user.First_Name << endl;
		cout << "\t\t\t\tLast Name   : " << user.Last_Name << endl;
		cout << "\t\t\t\tFull Name   : " << user.First_Name << " " << user.Last_Name << endl;
		cout << "\t\t\t\tPhone Number: " << user.Phone << endl;
		cout << "\t\t\t\tEmail       : " << user.Email << endl;
		cout << "\t\t\t\tUser Name   : " << user.User_Name() << endl;
		cout << "\t\t\t\tPassword    : " << user.Password << endl;
		cout << "\t\t\t\tpermission  : " << user.Permission << endl;
		cout << "\n\t\t\t\t\t[Permissions]\n\n";

		if (user.Permission == -1)
			user.Permission = 511;
		if ((cls_Bank_Users::EnPermission::showList & user.Permission) == cls_Bank_Users::EnPermission::showList)
			cout << "\t\t\t\t   _Show Client List\n";
		if ((cls_Bank_Users::EnPermission::addClient & user.Permission) == cls_Bank_Users::EnPermission::addClient)
			cout << "\t\t\t\t   _Add New Client List\n";
		if ((cls_Bank_Users::EnPermission::deletClient & user.Permission) == cls_Bank_Users::EnPermission::deletClient)
			cout << "\t\t\t\t   _Delete Client List\n";
		if ((cls_Bank_Users::EnPermission::updateClient & user.Permission) == cls_Bank_Users::EnPermission::updateClient)
			cout << "\t\t\t\t   _Update Client List\n";
		if ((cls_Bank_Users::EnPermission::findClient & user.Permission) == cls_Bank_Users::EnPermission::findClient)
			cout << "\t\t\t\t   _Find Clinet List\n";
		if ((cls_Bank_Users::EnPermission::transaction & user.Permission) == cls_Bank_Users::EnPermission::transaction)
			cout << "\t\t\t\t   _Transaction List\n";
		if ((cls_Bank_Users::EnPermission::mangerUser & user.Permission) == cls_Bank_Users::EnPermission::mangerUser)
			cout << "\t\t\t\t   _Manger User List\n";
		if ((cls_Bank_Users::EnPermission::RegisterLogin & user.Permission) == cls_Bank_Users::EnPermission::RegisterLogin)
			cout << "\t\t\t\t   _Register Login List\n";

		if (user.Permission == 511)
			user.Permission = -1;

		cout << "\n\t\t\t\t------------------------------------------------------\n";
	}
	static void Read_User_Info(cls_Bank_Users& user)
	{

		user.First_Name = clsInput_Validation<string>::Read_String("\t\t\t\tEnter First Name : ");
		user.Last_Name = clsInput_Validation<string>::Read_String("\t\t\t\tEnter Last Name  : ");
		user.Email = clsInput_Validation<string>::Read_String("\t\t\t\tEnter Email      : ");
		user.Phone = clsInput_Validation<string>::Read_String("\t\t\t\tEnter Phone      : ");
		user.Password = clsInput_Validation<string>::Read_String("\t\t\t\tPassword         : ");
		user.Permission = Read_Permission();

		cout << "\t\t\t\t" << clsUtil::YELLOW << "======================================================" << clsUtil::RESET << "\n";

	}

	static bool Check_Access_Right(cls_Bank_Users::EnPermission permission)
	{
		if (!Current_User.Check_Access_Permission(permission))
		{
			cout << "\n------------------------------\n";
			cout << "Access Denied, \n";
			cout << "You Don't Have Permission To Do This,\n";
			cout << "Pleas Contact Admin\n";
			cout << "\n------------------------------\n";
		
			return 0;
		}
		else
		{
			return 1;
		}
	}

	static void Print_Currency(clsCurrency C)
	{
		cout << "\n\t\t\t\t------------ [ Currency Card ]------------\n\n";
	
		cout << "\t\t\t\tCountry Name  : " << C.Country_Name() << endl;
		cout << "\t\t\t\tCode          : " << C.Code() << endl;
		cout << "\t\t\t\tCurrency Name : " << C.Currency_Name() << endl;
		cout << "\t\t\t\tRate (1$)     : " << C.Rate() << endl;
		cout << "\n\t\t\t\t--------------------------------------------\n";
	}

};

