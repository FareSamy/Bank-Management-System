#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <cctype>
#include <fstream>
#include <ctime>
#include<cmath>
#include <iomanip>
#pragma warning (disable : 4996)
using namespace std;

namespace MyLib
{


	int ReadPositiveNumber(string Message)
	{
		int Number = 0;
		do
		{
			cout << Message << endl;
			cin >> Number;
		} while (Number <= 0);
		return Number;

	}
	int ReadNumber()
	{
		int Number;
		cout << "Please enter your Number" << endl;
		cin >> Number;
		return Number;
	}
	void Sum2Numbers(int Num1, int Num2)
	{
		cout << " total is " << Num1 + Num2;

	}
	string UpperAllString(string S1)
	{
		for (short i = 0; i < S1.length(); i++)
		{
			S1[i] = toupper(S1[i]);
		}
		return S1;
	}
	string LowerAllString(string S1)
	{
		for (short i = 0; i < S1.length(); i++)
		{
			S1[i] = tolower(S1[i]);
		}
		return S1;
	}
	string ReadString()
	{
		string S1;
		cout << "Please Enter Your String?\n";
		getline(cin,S1);
		return S1;
	}
	char ReadCharacter()
	{
		char C;
		cout << "Please Enter a Character ?\n\a";
		cin >> C;
		return C;
	}
	struct sClient
	{
		string AccountNumber;
		string PinCode;
		string Name;
		string Phone;
		double AccountBalance;
	};
	char InverterletterCase(char C1)
	{
		return isupper(C1) ? tolower(C1) : toupper(C1);
	}
	string InvertAllLetterCase(string S1)
	{
		for (short i = 0; i < S1.length(); i++)
		{
			S1[i] = InverterletterCase(S1[i]);
		}
		return S1;
	}
	vector<string> SplitString(string S1, string Delim)
	{
		vector<string> vString;

		short pos = 0;
		string sWord;
		while ((pos = S1.find(Delim)) != std::string::npos)
		{
			sWord = S1.substr(0, pos);
			if (sWord != "")
			{
				vString.push_back(sWord);
			}
			S1.erase(0, pos + Delim.length());

		}
		if (S1 != "")
		{
			vString.push_back(S1);

		}
		return vString;
	}
	string JoinString(vector<string> vString, string Delim)
	{
		string S1;
		for (string& s : vString)
		{
			S1 = S1 + s + Delim;
		}
		return S1.substr(0, S1.length() - Delim.length());
	}
	string ConvertRecordToLine(sClient Client, string Seperator = "#//#")
	{
		string stClientRecord = "";
		stClientRecord += Client.AccountNumber + Seperator;
		stClientRecord += Client.PinCode + Seperator;
		stClientRecord += Client.Name + Seperator;
		stClientRecord += Client.Phone + Seperator;
		stClientRecord += to_string(Client.AccountBalance);
		return stClientRecord;
	}
	sClient ConvertLinetoRecord(string Line, string Seperator ="#//#")
	{
		sClient Client;
		vector<string> vClientData;
		vClientData = SplitString(Line, Seperator);
		Client.AccountNumber = vClientData[0];
		Client.PinCode = vClientData[1];
		Client.Name = vClientData[2];
		Client.Phone = vClientData[3];
		Client.AccountBalance = stod(vClientData[4]);
	    return Client;
	}

}
