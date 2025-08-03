#include "MyLib.h"
#include <cctype>
#include<cmath>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream> 
#include <string>
#include <vector>
#pragma warning (disable : 4996)
using namespace std;
const string ClientsFileName = "Clients.txt";

struct sClient
{
	string AccountNumber;
	string PinCode;
	string Name;
	string Phone;
	double AccountBalance;
	bool MarkForDelet = false;
};

void MainScreenMenue(vector<sClient>& vClients);
sClient ReadNewClient()
{
	sClient Client;
	
	//cout << "please Enter Account Number ?" << endl;
   // getline(cin >> ws, Client.AccountNumber);

	cout << "Please PIN Code ?" << endl;
	getline(cin>> ws, Client.PinCode);

	cout << "Please Enter Name? " << endl;
	getline(cin, Client.Name);

	cout << "Please Enter Phone Number ?" << endl;
	getline(cin, Client.Phone);

	cout << "Please Enter Account Balance ? " << endl;
	cin >> Client.AccountBalance;

	return Client;
}
sClient ConvertLinetoRecord(string Line, string Seperator = "#//#")
{
	sClient Client;
	vector<string> vClientData;
	vClientData = MyLib::SplitString(Line, Seperator);
	Client.AccountNumber = vClientData[0];
	Client.PinCode = vClientData[1];
	Client.Name = vClientData[2];
	Client.Phone = vClientData[3];
	Client.AccountBalance = stod(vClientData[4]);
	return Client;
}
vector<sClient> LoadDataFromFile(string FileName)
{
	vector<sClient> vClient;
	fstream MyFile;
	MyFile.open(FileName, ios::in);//Read Only
	
	if (MyFile.is_open())
	{
		string Line;
		sClient Client;
		while (getline(MyFile,Line))
		{
			Client = ConvertLinetoRecord(Line);
			vClient.push_back(Client);
		}
		MyFile.close();
	}
	return vClient;
}
void PrintClientRecord(sClient Client)
{
	cout << "| " << setw(15) << left << Client.AccountNumber;
	cout << "| " << setw(10) << left << Client.PinCode;
	cout << "| " << setw(40) << left << Client.Name;
	cout << "| " << setw(12) << left << Client.Phone;
	cout << "| " << setw(12) << left << Client.AccountBalance;
}
void PrintAllClientData(vector<sClient> vClients)
{
	cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ") Client(s).";
		cout <<
		"\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	cout << "| " << left << setw(15) << "Accout Number";
	cout << "| " << left << setw(10) << "Pin Code";
	cout << "| " << left << setw(40) << "Client Name";
	cout << "| " << left << setw(12) << "Phone";
	cout << "| " << left << setw(12) << "Balance";
	cout <<
		"\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	for ( sClient Client : vClients )
	{
		PrintClientRecord(Client);
		cout << endl;
	}
	cout <<
		"\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
}
void totalbalance(vector<sClient> vClients)
{
	int total = 0;
	cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ") Client(s).";
	cout <<
		"\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	cout << "| " << left << setw(15) << "Accout Number";
	cout << "| " << left << setw(10) << "Pin Code";
	cout << "| " << left << setw(40) << "Client Name";
	cout << "| " << left << setw(12) << "Phone";
	cout << "| " << left << setw(12) << "Balance";
	cout <<
		"\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	for (sClient Client : vClients)
	{
		total = Client.AccountBalance + total;
		PrintClientRecord(Client);
		cout << endl;
	}
	cout <<
		"\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	cout << "                                                                       Total Balance = " << total << endl;

}
bool FindClientByAccNum(string AccNumber, vector <sClient> vClient, sClient & Client)
{

	vector <sClient> vClients = LoadDataFromFile(ClientsFileName);
	
	for (sClient C : vClients)
	{
		if (C.AccountNumber == AccNumber)
		{
			Client = C;
			return true;
		}
	}
	return false;
}   
string ReadClientAccNumber()
{
	string AccNumber = "";
	cout << "Please Enter Account Number ?" << endl;
	cin >> AccNumber;
	return AccNumber;

}
void PrintClientCard(sClient Client)
{
	cout << endl;
	cout << "\nThe following are the client details:\n"; 
	cout << "--------------------------------------------" << endl;
	cout << "\nAccout Number: " << Client.AccountNumber;     
	cout << "\nPin Code     : " << Client.PinCode;     
	cout << "\nName         : " << Client.Name;     
	cout << "\nPhone        : " << Client.Phone;     
	cout << "\nAccount Balance: " << Client.AccountBalance<<endl;
	cout << "--------------------------------------------" << endl;

	cout << endl;
}
sClient ChangeClientRecord(string AccNum)
{
	sClient Client;
	Client.AccountNumber = AccNum;

	cout << "Enter Pin Code?" << endl;
	getline(cin >> ws, Client.PinCode);

	cout << "Please Enter Name?" << endl;
	getline(cin>>ws,Client.Name);

	cout << "Enter Phone ?" << endl;	
	getline(cin >> ws, Client.Phone);

	cout << "Enter Acc Balance ?" << endl;
	cin >> Client.AccountBalance;

	return Client;
}
sClient ChangeClientB (string AccNum)
{
	sClient Client;
	Client.AccountNumber = AccNum;

	cout << "Enter Pin Code?" << endl;
	getline(cin >> ws, Client.PinCode);

	cout << "Please Enter Name?" << endl;
	getline(cin >> ws, Client.Name);

	cout << "Enter Phone ?" << endl;
	getline(cin >> ws, Client.Phone);

	cout << "Enter Acc Balance ?" << endl;
	cin >> Client.AccountBalance;

	return Client;
}
bool MarkClientForDeleteByAccNum(string AccNum, vector<sClient>& vClients)
{
	for (sClient& C : vClients)
	{

		if (C.AccountNumber == AccNum)
		{
			C.MarkForDelet = true;
			return true;
		}
	}
	return false;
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
vector <sClient>SaveClietDataToFile(string FileName, vector<sClient> vClients)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out);//OverWrite
	string DataLine;

	if (MyFile.is_open())
	{
		for (sClient C : vClients)
		{
			if (C.MarkForDelet == false )
			{
				DataLine = ConvertRecordToLine(C);
				MyFile << DataLine << endl;
			}
		}
		MyFile.close();
	}
	return vClients;
}
bool UpdateClientByAccNum(string AccNum, vector<sClient>& vClients)
{
	sClient Client;
	char Answer = 'n';

	if (FindClientByAccNum(AccNum , vClients,Client))
	{
		PrintClientCard(Client);
		cout << "Are You Sure You Want Update This Client ?! y/n? " << endl;
		cin >> Answer;
		if (Answer == 'y' or Answer == 'Y')
		{
			for (sClient& C : vClients)
			{

				if (C.AccountNumber == AccNum)
				{
					C = ChangeClientRecord(AccNum);
					break;
				}
			}
			
			SaveClietDataToFile(ClientsFileName, vClients);

			//vClients = LoadDataFromFile(ClientsFileName);
			cout << "Client Updated Successfully . ";
			return true;
		}
		
	}
	else
	{
		cout << "Client With Acc Number ( " << AccNum << " Is Not Found )";
		return false;
	}
}
void AddDataLineToFile(string FileName, string DataLine)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out | ios::app);
	if (MyFile.is_open())
	{
		MyFile << DataLine << endl;
		MyFile.close();
	}
}
void AddNewClientScreen(vector<sClient>& vClients)
{
	sClient Client;
	cout << "-------------------------------------------" << endl;
	cout << "           Add New Client Screen           " << endl;
	cout << "-------------------------------------------" << endl;
	cout << "Adding New Client:" << endl;

	string acc;
	bool AccountExists;
	do
	{
		//system("cls");
		acc = ReadClientAccNumber();
		AccountExists = false;

		for (sClient& C : vClients)
		{
			if (C.AccountNumber == acc)
			{
				system("cls");
				cout << "Client With [" << C.AccountNumber << "] already Exists. Enter another Number: " << endl;
				AccountExists = true;
				break;
			}
		}

	} while (AccountExists);

	Client = ReadNewClient();
	Client.AccountNumber = acc;
	AddDataLineToFile(ClientsFileName, ConvertRecordToLine(Client));
	//Refresh Clients 
	vClients = LoadDataFromFile (ClientsFileName);
}
bool DeleteClientByAccountNumber(string AccountNumber, vector<sClient>& vClients)
{
	sClient Client;
	char Answer = 'n';

	if (FindClientByAccNum(AccountNumber, vClients, Client))
	{
		PrintClientCard(Client);
		cout << "\n\nAre you sure you want delete this client? y/n ? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			MarkClientForDeleteByAccNum(AccountNumber, vClients);
			SaveClietDataToFile(ClientsFileName, vClients);

			//Refresh Clients 
			vClients = LoadDataFromFile(ClientsFileName);
			cout << "\n\nClient Deleted Successfully.";
			return true;
		}
	}
	else
	{

		cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
		return false;
	}
}
bool FindClientScreen(string AccNumber, vector <sClient> vClient, sClient& Client)
{
	
		vector <sClient> vClients = LoadDataFromFile(ClientsFileName);
		for (sClient C : vClients)
		{
			if (C.AccountNumber == AccNumber)
			{
				PrintClientCard(C);
				return true;
			}

		}
		cout << "Clinet With Account Number [" << AccNumber << "] Not Found !!" << endl;
	
	return false;
}
bool DepositClientBalance(string AccNum, vector<sClient>& vClients)
{
	sClient Client;
	char Answer = 'n';
	int Amount;
	if (FindClientByAccNum(AccNum, vClients, Client))
	{
		PrintClientCard(Client);
		cout << "Please Enter Deposit Amount" << endl;
		cin >> Amount;
		cout << "Are You Sure You Want Perform This Transaction ?! y/n? " << endl;
		cin >> Answer;
		if (Answer == 'y' or Answer == 'Y')
		{
			for (sClient& C : vClients)
			{

				if (C.AccountNumber == AccNum)
				{
					C.AccountBalance = C.AccountBalance + Amount;
					break;
				}
			}

			SaveClietDataToFile(ClientsFileName, vClients);

			//vClients = LoadDataFromFile(ClientsFileName);
			cout << "Client Updated Successfully . " << endl;
			cout << "New Balance is :" << Client.AccountBalance + Amount << endl;
			return true;
		}

	}
	else
	{
		cout << "Client With Acc Number ( " << AccNum << " Is Not Found )";
		return false;
	}
}
bool WithdrawClientBalance(string AccNum, vector<sClient>& vClients)
{
	sClient Client;
	char Answer = 'n';
	int Amount;
	if (FindClientByAccNum(AccNum, vClients, Client))
	{
		PrintClientCard(Client);
		cout << "Please Enter Withdraw Amount" << endl;
		cin >> Amount;
		while (Amount>Client.AccountBalance)
		{
			cout << "Amount Exceed The balance , you cant withdraw up to : " << Client.AccountBalance << endl;
			cout << "Please Enter Withdraw Amount" << endl;
			cin >> Amount;
		}
		cout << "Are You Sure You Want Perform This Transaction ?! y/n? " << endl;
		cin >> Answer;
		if (Answer == 'y' or Answer == 'Y')
		{
			for (sClient& C : vClients)
			{

				if (C.AccountNumber == AccNum)
				{
					C.AccountBalance = (C.AccountBalance - Amount);
					break;
				}
			}

			SaveClietDataToFile(ClientsFileName, vClients);

			//vClients = LoadDataFromFile(ClientsFileName);
			cout << "Client Updated Successfully . " << endl;
			cout << "New Balance is :" << Client.AccountBalance - Amount <<endl;
			return true;
		}

	}
	else
	{
		cout << "Client With Acc Number ( " << AccNum << " Is Not Found )";
		return false;
	}
}
void TransactionsMenueScreen(vector<sClient> & vClients)
{
	int Choice2;
	cout << "=======================================================" << endl;
	cout << "           Transactions Menue Screen                   " << endl;
	cout << "=======================================================" << endl;
	cout << "       [1] Deposit.                                    " << endl;
	cout << "       [2] Withdraw.                                   " << endl;
	cout << "       [3] Total Balance.                              " << endl;
	cout << "       [4] Main Menue.                                 " << endl;
	cout << "=======================================================" << endl;
	cout << "Choose what do you want to do ? [1 to 4]?" << endl;
	cin >> Choice2;
	if (Choice2 == 1) // Deposit Screen
	{
		system("cls");
		cout << "-------------------------------------------" << endl;
		cout << "           Deposit Screen                  " << endl;
		cout << "-------------------------------------------" << endl;

		DepositClientBalance(ReadClientAccNumber(), vClients);
		cout << "Press any key to go back to Transactions menue...";
		system("pause>0");
		system("cls");
		TransactionsMenueScreen(vClients);

	}
	else if (Choice2 == 2) //Withdraw Screen
	{
		system("cls");
		cout << "-------------------------------------------" << endl;
		cout << "           Withdraw Screen                 " << endl;
		cout << "-------------------------------------------" << endl;


		WithdrawClientBalance(ReadClientAccNumber(), vClients);
		cout << "Press any key to go back to Transactions menue...";
		system("pause>0");
		system("cls");
		TransactionsMenueScreen(vClients);
	}
	else if (Choice2 == 3)// Total Balance Screen 
	{
		system("cls");
		totalbalance(vClients);
		cout << "Press any key to go back to Transactions menue...";
		system("pause>0");
		system("cls");
		TransactionsMenueScreen(vClients);
	}
	else if (Choice2 == 4)// Main Menue Sceen
	{
		system("cls");
		//system("pause>0");
		MainScreenMenue(vClients);
	}

}
void MainScreenMenue(vector<sClient> & vClients)
{

	int Choice = 0;
		cout << "=======================================================" << endl;
		cout << "                   Main Menue Screen                   " << endl;
		cout << "=======================================================" << endl;
		cout << "       [1] Show Client List.                           " << endl;
		cout << "       [2] Add New Client.                             " << endl;
		cout << "       [3] Delete Client.                              " << endl;
		cout << "       [4] Updte Client Info.                          " << endl;
		cout << "       [5] Find Client.                                " << endl;
		cout << "       [6] Transactions.                                " << endl;
		cout << "       [7] Exit.                                       " << endl;
		cout << "=======================================================" << endl;
		cout << "Choose What do you want to do ? [1 to 7]? " << endl;
		cin >> Choice;

		if      (Choice == 1) //Show Client List Screen
		{
			system("cls");

			PrintAllClientData(vClients);

			cout << "Press any key to go back to main menue...";
			system("pause>0");
			//cin.ignore();
			//cin.get();
			system("cls");
			MainScreenMenue(vClients);
		}
		else if (Choice == 2) // Add New Client Screen
		{
			system("cls");

			AddNewClientScreen(vClients);
			cout << endl;
			cout << "Client Added successfully" << endl;
			cout << "Press any key to go back to main menue...";
			//cin.ignore();
			//cin.get();
			system("pause>0");
			system("cls");
			MainScreenMenue(vClients);

		}
		else if (Choice == 3) //Delete Client Screen 
		{
			system("cls");
			cout << "-------------------------------------------" << endl;
			cout << "           Delete Client Screen            " << endl;
			cout << "-------------------------------------------" << endl;

			DeleteClientByAccountNumber(ReadClientAccNumber(), vClients);
			cout << endl;
			cout << "Press any key to go back to main menue...";
			system("pause>0");
			system("cls");
			MainScreenMenue(vClients);
		}
		else if (Choice == 4) //Update Client Screen 
		{
			system("cls");
			cout << "-------------------------------------------" << endl;
			cout << "           Update Client Screen            " << endl;
			cout << "-------------------------------------------" << endl;

			UpdateClientByAccNum(ReadClientAccNumber(),vClients);

			system("pause>0");
			//cin.ignore();
			//cin.get();
			system("cls");
			MainScreenMenue(vClients);
		}
		else if (Choice == 5) // Find Client Screen
		{
			system("cls");
			cout << "-------------------------------------------" << endl;
			cout << "           Find Client Screen              " << endl;
			cout << "-------------------------------------------" << endl;

			sClient Clinent;
			FindClientScreen(ReadClientAccNumber(), vClients, Clinent);
			cout << "Press any key to go back to main menue...";

			system("pause>0");
			//cin.ignore();
			//cin.get();
			system("cls");
			MainScreenMenue(vClients);
		}
		else if (Choice == 6)
		{
				system("cls");
				TransactionsMenueScreen(vClients);	

		}
		else if (Choice == 7) // Exit Screen 
		{
			
			system("cls");

			cout << "--------------------------------" << endl;
			cout << "        Program Ends:-)         " << endl;
			cout << "--------------------------------" << endl;

			//Q = 'N';
			system("pause>0");
			//cin.ignore();
			//cin.get();
		}	
}

int main()
{
	vector <sClient> vClients = LoadDataFromFile(ClientsFileName);
	MainScreenMenue(vClients);
	system("pause>0");
	return 0;
}

 
