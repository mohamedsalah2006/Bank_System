#pragma once

#include<iostream>
#include"clsBank_Client.h"
#include"clsInput_Validation.h"
#include "clsScreen_Header.h"
using namespace std;

class clsFind_Client_Screen : protected clsScreen
{
public:
	static void Find_Client()
	{
	   if(!Check_Access_Right(cls_Bank_Users::EnPermission::findClient))
	   {
		   return;
	   }

		clsScreen::_DrawScreenHeader("Find Client Screen");
		clsScreen::_Print_Client(clsBank_Client::Find_Client(clsInput_Validation<string>::Read_String("\t\t\t\tEnter The Account Number To Finde : ")));

	}
};

