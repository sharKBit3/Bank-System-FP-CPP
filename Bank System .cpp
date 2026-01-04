#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>

using namespace std;

void ShowMainMenu();
void ShowManageUsersScreen();

const string ClientsFileName = "Clients.txt";
const string UsersFileName = "Users.txt";

enum  enList {
	enClientList = 1, enAddNewClient = 2, enDeleteClient = 3,
	enUpdateClient = 4, enFindClient = 5,
	enTransactions = 6, enManageUsers = 7, enExit = 8
};

enum enTransactionList {

	enDeposit = 1, enWithdraw = 2, enTotalBalance = 3, enMainMenu = 4

};

enum enManage_Users {
	enUserList = 1, enAddUsers = 2, enDeleteUsers = 3, enUpdateUsers = 4, enFindUsers = 5, BackMainMenu = 6
};

struct sClient
{
	string AccountNumber;
	string PinCode;
	string Name;
	string Phone;

	double AccountBalance;

	bool MarkForDelete = false;

};

struct sUser {
	
	string Username;
	string Password;
	
	string Permission;
	
	bool MarkForDelete = false;

};


vector<string> SplitString(string S1, string Delim)
{
	vector<string> vString;
	short pos = 0;
	string sWord; // define a string variable
	// use find() function to get the position of the delimiters
	while ((pos = S1.find(Delim)) != std::string::npos)
	{
		sWord = S1.substr(0, pos); // store the word
		if (sWord != "")
		{
			vString.push_back(sWord);
		}
		S1.erase(0, pos + Delim.length());
	}
	if (S1 != "")
	{
		vString.push_back(S1); // it adds last word of the string.
	}
	return vString;
}


sClient ConvertLinetoRecord(string Line, string Seperator = "#//#")
{
	sClient Client;
	vector<string> vClientData = SplitString(Line, Seperator);

	if (vClientData.size() < 5)
		return Client;

	Client.AccountNumber = vClientData[0];
	Client.PinCode = vClientData[1];
	Client.Name = vClientData[2];
	Client.Phone = vClientData[3];
	Client.AccountBalance = stod(vClientData[4]);

	return Client;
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

sClient ReadNewClient()

{
	sClient Client;
	cout << "Enter Account Number? ";
	getline(cin >> ws, Client.AccountNumber);


	cout << "Enter PinCode? ";
	getline(cin, Client.PinCode);

	cout << "Enter Name? ";
	getline(cin, Client.Name);

	cout << "Enter Phone? ";
	getline(cin, Client.Phone);

	cout << "Enter AccountBalance? ";
	cin >> Client.AccountBalance;

	return Client;
}

void AddDataLineToFile(string FileName, string stDataLine)
{
	fstream MyFile;

	MyFile.open(FileName, ios::out | ios::app);

	if (MyFile.is_open())
	{
		MyFile << stDataLine << endl;
		MyFile.close();
	}
}

void AddNewClient()
{
	sClient Client;

	Client = ReadNewClient();
	AddDataLineToFile(ClientsFileName, ConvertRecordToLine(Client));
}

void AddClients()
{
	char AddMore = 'n';
	do
	{
		system("cls");

		cout << "Adding New Client:\n\n";
		AddNewClient();

		cout << "\nClient Added Successfully, do you want to add more clients ? Y / N ? ";
		cin >> AddMore;



	} while (toupper(AddMore) == 'Y' || toupper(AddMore) == 'y');
}




void PrintClientCard(sClient Client)
{
	cout << "\nThe following are the client details:\n";
	cout << "\nAccout Number: " << Client.AccountNumber;
	cout << "\nPin Code : " << Client.PinCode;
	cout << "\nName : " << Client.Name;
	cout << "\nPhone : " << Client.Phone;
	cout << "\nAccount Balance: " << Client.AccountBalance;
}

bool FindClientByAccountNumber(string AccountNumber, vector <sClient> vClients, sClient& Client)
{
	for (sClient C : vClients)
	{
		if (C.AccountNumber == AccountNumber)
		{
			Client = C;
			return true;
		}
	}
	return false;
}

sClient ChangeClientRecord(string AccountNumber)
{
	sClient Client;
	Client.AccountNumber = AccountNumber;

	cout << "\n\nEnter PinCode? ";
	getline(cin >> ws, Client.PinCode);

	cout << "Enter Name? ";
	getline(cin, Client.Name);

	cout << "Enter Phone? ";
	getline(cin, Client.Phone);

	cout << "Enter AccountBalance? ";
	cin >> Client.AccountBalance;

	return Client;
}

bool MarkClientForDeleteByAccountNumber(string AccountNumber, vector <sClient>& vClients)
{
	for (sClient& C : vClients)
	{
		if (C.AccountNumber == AccountNumber)
		{
			C.MarkForDelete = true;
			return true;
		}
	}
	return false;
}



vector <sClient> LoadCleintsDataFromFile(string FileName)
{
	vector <sClient> vClients;
	fstream MyFile;
	MyFile.open(FileName, ios::in);//read Mode
	if (MyFile.is_open())
	{
		string Line;
		sClient Client;
		while (getline(MyFile, Line))
		{
			Client = ConvertLinetoRecord(Line);
			vClients.push_back(Client);
		}
		MyFile.close();
	}
	return vClients;
}

vector <sClient> SaveCleintsDataToFile(string FileName, vector <sClient> vClients)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out);//overwrite
	string DataLine;
	if (MyFile.is_open())
	{
		for (sClient C : vClients)
		{
			if (C.MarkForDelete == false)
			{
				//we only write records that are not marked for delete.
				DataLine = ConvertRecordToLine(C);
				MyFile << DataLine << endl;
			}
		}
		MyFile.close();
	}
	return vClients;
}

bool UpdateClientByAccountNumber(string AccountNumber, vector <sClient>& vClients)
{
	sClient Client;
	char Answer = 'n';
	if (FindClientByAccountNumber(AccountNumber, vClients,
		Client))
	{
		PrintClientCard(Client);
		cout << "\n\nAre you sure you want update this client? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			for (sClient& C : vClients)
			{
				if (C.AccountNumber == AccountNumber)
				{
					C = ChangeClientRecord(AccountNumber);
					break;
				}
			}
			SaveCleintsDataToFile(ClientsFileName, vClients);
			cout << "\n\nClient Updated Successfully.";
			return true;
		}
	}
	else
	{
		cout << "\nClient with Account Number (" << AccountNumber
			<< ") is Not Found!";
		return false;
	}
}


bool DeleteClientByAccountNumber(string AccountNumber, vector <sClient>& vClients)
{
	sClient Client;
	char Answer = 'n';
	if (FindClientByAccountNumber(AccountNumber, vClients,
		Client))
	{
		PrintClientCard(Client);
		cout << "\n\nAre you sure you want delete this client? y/n ? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			MarkClientForDeleteByAccountNumber(AccountNumber, vClients);
			SaveCleintsDataToFile(ClientsFileName, vClients);
			//Refresh Clients
			vClients = LoadCleintsDataFromFile(ClientsFileName);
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



string ReadClientAccountNumber()
{
	string AccountNumber = "";
	cout << "\nPlease enter AccountNumber? ";
	cin >> AccountNumber;
	return AccountNumber;
}


void PrintClientRecord(sClient Client)
{
	cout << "| " << setw(15) << left << Client.AccountNumber;
	cout << "| " << setw(10) << left << Client.PinCode;
	cout << "| " << setw(40) << left << Client.Name;
	cout << "| " << setw(12) << left << Client.Phone;
	cout << "| " << setw(12) << left << Client.AccountBalance;
}

void PrintAllClientsData(vector <sClient> vClients)
{
	cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ")Client(s).";

	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	cout << "| " << left << setw(15) << "Accout Number";
	cout << "| " << left << setw(10) << "Pin Code";
	cout << "| " << left << setw(40) << "Client Name";
	cout << "| " << left << setw(12) << "Phone";
	cout << "| " << left << setw(12) << "Balance";

	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;


	for (sClient Client : vClients)
	{
		PrintClientRecord(Client);
		cout << endl;
	}


	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
}

void PrintClientRecordBalanceLine(sClient Client)
{

	cout << "| " << setw(15) << left << Client.AccountNumber;
	cout << "| " << setw(40) << left << Client.Name;
	cout << "| " << setw(12) << left << Client.AccountBalance;

}





void ShowClientList() {

	vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
	PrintAllClientsData(vClients);

}

void ShowAddClientScreen() {

	cout << "*******************************\n";
	cout << "\tAdd Client \n";
	cout << "*******************************\n";

	AddClients();

}

void ShowUpdateClient() {

	cout << "*******************************\n";
	cout << "\tUpdate Client \n";
	cout << "*******************************\n";

	vector <sClient> vClient;

	vClient = LoadCleintsDataFromFile(ClientsFileName);
	string Clients = ReadClientAccountNumber();
	UpdateClientByAccountNumber(Clients, vClient);


}

void ShowDeleteClient() {

	cout << "*******************************\n";
	cout << "\tDelete Client \n";
	cout << "*******************************\n";

	vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);

	string AccountNumber = ReadClientAccountNumber();


	DeleteClientByAccountNumber(AccountNumber, vClients);


}

void ShowFindClient() {

	cout << "*******************************\n";
	cout << "\tFind Client\n";
	cout << "*******************************\n";

	sClient Client;
	string AccountNumber = ReadClientAccountNumber();
	vector<sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);

	if (FindClientByAccountNumber(AccountNumber, vClients, Client))
		PrintClientCard(Client);
	else
		cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
}




bool DepositBalanceToClientByAccountNumber(string AccountNumber, double Amount, vector <sClient>& vClients)
{


	char Answer = 'n';


	cout << "\n\nAre you sure you want perfrom this transaction? y/n ? ";
	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y')
	{

		for (sClient& C : vClients)
		{
			while (C.AccountNumber == AccountNumber)
			{
				C.AccountBalance += Amount;
				SaveCleintsDataToFile(ClientsFileName, vClients);
				cout << "\n\nDone Successfully. New balance is: " << C.AccountBalance;

				return true;
			}

		}


		return false;
	}

}



void ShowDeposit() {

	cout << "\n******************************************\n";
	cout << "\tDeposit Screen";
	cout << "\n******************************************\n";

	sClient Client;

	vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
	string AccountNumber = ReadClientAccountNumber();


	if (!FindClientByAccountNumber(AccountNumber, vClients, Client))
	{
		cout << "\nClient with [" << AccountNumber << "] does not exist.\n";
		AccountNumber = ReadClientAccountNumber();
	}


	PrintClientCard(Client);

	double Amount = 0;
	cout << "\nPlease enter deposit amount? ";
	cin >> Amount;

	DepositBalanceToClientByAccountNumber(AccountNumber, Amount, vClients);


}



void ShowWithdraw() {

	cout << "\n******************************************\n";
	cout << "\tWithdraw Screen";
	cout << "\n******************************************\n";

	sClient Client;

	vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
	string AccountNumber = ReadClientAccountNumber();


	while (!FindClientByAccountNumber(AccountNumber, vClients, Client))
	{
		cout << "\nClient with [" << AccountNumber << "] does not exist.\n";
		AccountNumber = ReadClientAccountNumber();
	}

	PrintClientCard(Client);

	double Amount = 0;
	cout << "\nPlease enter withdraw amount? ";
	cin >> Amount;

	while (Amount > Client.AccountBalance)
	{
		cout << "\nAmount Exceeds the balance, you can withdraw up to : " << Client.AccountBalance << endl;
		cout << "Please enter another amount? ";
		cin >> Amount;
	}

	DepositBalanceToClientByAccountNumber(AccountNumber, Amount * -1, vClients);

}



void ShowTotalBalance() {

	vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);

	cout << "\n\t\t\t\t\tBalances List (" << vClients.size() << ") Client(s).";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	cout << "| " << left << setw(15) << "Accout Number";
	cout << "| " << left << setw(40) << "Client Name";
	cout << "| " << left << setw(12) << "Balance";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	double TotalBalances = 0;

	if (vClients.size() == 0)
		cout << "\t\t\t\tNo Clients Available In the System!";
	else

		for (sClient Client : vClients)
		{

			PrintClientRecordBalanceLine(Client);
			TotalBalances += Client.AccountBalance;

			cout << endl;
		}

	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	cout << "\t\t\t\t\t   Total Balances = " << TotalBalances;



}

void GoBackToMainMenu() {

	cout << "\n\n<Enter any Key to back to Main Menu...!!>";
	system("pause>0");
	ShowMainMenu();

}

void GoManageUserScreen() {
	cout << "\n\n<Enter any Key to back to Main Menu...!!>";
	system("pause>0");
	ShowManageUsersScreen();
}

void ShowExitScreen() {

	cout << "*******************************\n";
	cout << "\tThe End\n";
	cout << "*******************************\n";

}


void TransactionMenu(int Choose_L) {

	switch (Choose_L) {

	case enTransactionList::enDeposit:
		system("cls");
		ShowDeposit();
		GoBackToMainMenu();
		break;
	case enTransactionList::enWithdraw:
		system("cls");
		ShowWithdraw();
		GoBackToMainMenu();
		break;
	case enTransactionList::enTotalBalance:
		system("cls");
		ShowTotalBalance();
		GoBackToMainMenu();
		break;
	case enTransactionList::enMainMenu:
		system("cls");
		ShowMainMenu();
		break;
	default:
		break;
	}

}

int ReadTransactionOption() {

	int EnterNumber;
	cout << "\n<Choose a Number below> [1] To [4]>";
	cin >> EnterNumber;

	return EnterNumber;

}


void ShowTransactionsMenu() {
	cout << "*******************************************************\n";
	cout << "\t\tTransactions Menu\n";
	cout << "*******************************************************\n";
	cout << "\t\t [1] Deposit." << endl;
	cout << "\t\t [2] Withdraw." << endl;
	cout << "\t\t [3] Total Balances." << endl;
	cout << "\t\t [4] Main Menu." << endl;
	cout << "********************************************************\n";
	TransactionMenu(ReadTransactionOption());

}











sUser ConvertLinetoRecordForUsers(string Line, string Seperator = "#//#")
{
	sUser User;
	vector<string> vUserData = SplitString(Line, Seperator);

	if (vUserData.size() < 2)
		return User;

	User.Username = vUserData[0];
	User.Password = vUserData[1];

		return User;
}



string ConvertRecordToLineForUsers(sUser User, string Seperator = "#//#")
{
	string stUserRecord = "";

	stUserRecord += User.Username + Seperator;
	stUserRecord += User.Password + Seperator;

	return stUserRecord;
}


bool MarkUserForDelete(string Username, string Password, vector <sUser>& vUser)
{
	for (sUser& U : vUser)
	{
		if (U.Username == Username && U.Password == Password)
		{
			U.MarkForDelete = true;
			return true;
		}
	}
	return false;
}

vector <sUser> LoadUserDataFromFile(string FileName)
{
	vector <sUser> vUser;
	fstream MyFile;
	MyFile.open(FileName, ios::in);//read Mode
	if (MyFile.is_open())
	{
		string Line;
		sUser User;
		while (getline(MyFile, Line))
		{
			User = ConvertLinetoRecordForUsers(Line);
			vUser.push_back(User);
		}
		MyFile.close();
	}
	return vUser;
}


vector <sUser> SaveUsersDataToFile(string FileName, vector <sUser> vUser)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out);
	string DataLine;
	if (MyFile.is_open())
	{
		for (sUser U : vUser)
		{
			if (U.MarkForDelete == false)
			{
				//we only write records that are not marked for delete.
				DataLine = ConvertRecordToLineForUsers(U);
				MyFile << DataLine << endl;
			}
		}
		MyFile.close();
	}
	return vUser;
}

bool FindUserByUsernameAndPassword(string Username, string Password, vector <sUser> vUser, sUser& User)
{
	for (sUser U : vUser)
	{
		if (U.Username == Username && U.Password == Password)
		{
			User = U;
			return true;
		}
	}
	return false;
}


void PrintUserCard(sUser User)
{
	cout << "\nThe following are the User details:\n";
	cout << "\nUsername: " << User.Username;
	cout << "\nPassword: " << User.Password;

}


sUser ChangeUserRecord(string Username, string Password)
{
	sUser User;
	User.Username = Username;
	User.Password = Password;

	cout << "\n\nEnter Username: ";
	getline(cin >> ws, User.Username);
	 
	cout << "\nEnter Password:  ";
	getline(cin >> ws, User.Password);
	

	return User;
}

bool UpdateUserByUsernameAndPassword(string Username,string Password, vector <sUser>& vUser)
{
	sUser User;
	char Answer = 'n';
	if (FindUserByUsernameAndPassword(Username, Password, vUser, User))
	{
		PrintUserCard(User);
		cout << "\n\nAre you sure you want update this user? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			for (sUser& U : vUser)
			{
				if (U.Username == Username && U.Password == Password)
				{
					U = ChangeUserRecord(Username, Password);
					break;
				}
			}
			SaveUsersDataToFile(UsersFileName, vUser);
			cout << "\n\nUser Updated Successfully.";
			return true;
		}
	}
	else
	{
		cout << "\nUsername : (" << Username << ") is Not Found!";
		return false;
	}
}


bool DeleteUserByUsernameAndPassword(string Username, string Password, vector <sUser>& vUser)
{
	sUser User;
	char Answer = 'n';
	if (FindUserByUsernameAndPassword(Username, Password, vUser, User))
	{
		PrintUserCard(User);
		cout << "\n\nAre you sure you want to delete this user? y/n ? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			MarkUserForDelete(Username, Password, vUser);
			SaveUsersDataToFile(UsersFileName, vUser);
			//Refresh Clients
			vUser = LoadUserDataFromFile(UsersFileName);
			cout << "\n\nUser Deleted Successfully.";
			return true;
		}
	}
	else
	{
		cout << "\nUsername : (" << Username << ") is Not Found!";
		return false;
	}
}



string ReadUsername()
{
	string Username = "";
	cout << "\nPlease enter username? ";
	cin >> Username;
	return Username;

}


void PrintUserRecord(sUser User)
{
	cout << "| " << setw(15) << left << User.Username;
	cout << "| " << setw(10) << left << User.Password;

}

void PrintAllUsers(vector <sUser> vUser)
{
	cout << "\n\t\t\t\t\tUser List (" << vUser.size() << ")User(s).";

	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	cout << "| " << left << setw(15) << "Username";
	cout << "| " << left << setw(10) << "Password";
	

	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;


	for (sUser User : vUser)
	{
		PrintUserRecord(User);
		cout << endl;
	}


	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
}


short ReadUserTableOption() {
	short UserOption;
	
	cout << "\n<Choose a Number below> [1] To [6]>";
	cin >> UserOption;

	return UserOption;

}




void ShowUserList() {

	vector <sUser> vUser = LoadUserDataFromFile(UsersFileName);
	PrintAllUsers(vUser);

}

sUser ReadNewUser() {
	sUser User;
	cout << "Enter username? ";
	getline(cin >> ws, User.Username);


	cout << "Enter Password? ";
	getline(cin >> ws, User.Password);

	return User;
}

void AddNewUser()
{
	sUser User;

	User = ReadNewUser();
	AddDataLineToFile(UsersFileName, ConvertRecordToLineForUsers(User));
}

void AddUser()
{
	char AddMore = 'n';
	do
	{
		system("cls");

		cout << "Adding New User:\n\n";
		AddNewUser();

		cout << "\nUser Added Successfully, do you want to add more users? Y / N ? ";
		cin >> AddMore;



	} while (toupper(AddMore) == 'Y' || toupper(AddMore) == 'y');
}


void ShowAddUser() {
	cout << "*******************************\n";
	cout << "\tAdd User \n";
	cout << "*******************************\n";
	
	AddUser();

}


string ReadUsername2() {
	
	string Username;
	
	cout << "Username: ";
	cin >> Username;
	
	return Username;
}

string ReadPassword2() {

	string Password;

	cout << "Password: ";
	cin >> Password;

	return Password;
}


void ShowDeleteUser() {
	cout << "*******************************\n";
	cout << "\tDelete User \n";
	cout << "*******************************\n";

	vector <sUser> vUser = LoadUserDataFromFile(UsersFileName);

	string Username = ReadUsername2();
	string Password = ReadPassword2();

	DeleteUserByUsernameAndPassword(Username, Password, vUser);
}




void ShowUpdateUser() {

	cout << "*******************************\n";
	cout << "\tUpdate User \n";
	cout << "*******************************\n";

	vector <sUser> vUser;

	vUser = LoadUserDataFromFile(UsersFileName);
	string User = ReadUsername2();
	string Password = ReadPassword2();

	UpdateUserByUsernameAndPassword(User, Password, vUser);

}

void ShowFindUser() {

	cout << "*******************************\n";
	cout << "\tFind User\n";
	cout << "*******************************\n";

	sUser User;
	string Username = ReadUsername2();
	string Password = ReadPassword2();

	vector<sUser> vUser = LoadUserDataFromFile(UsersFileName);

	if (FindUserByUsernameAndPassword(Username, Password, vUser, User))
		PrintUserCard(User);
	else
		cout << "\nUsername : (" << Username << ") is Not Found!";


}




void Users(int User) {

	switch (User) {
	case enManage_Users::enUserList:
		system("cls");
		ShowUserList();
		GoManageUserScreen();
		break;
	case enManage_Users::enAddUsers:
		system("cls");
		ShowAddUser();
		GoManageUserScreen();
		break;
	case enManage_Users::enDeleteUsers:
		system("cls");
		ShowDeleteUser();
		GoManageUserScreen();
		break;
	case enManage_Users::enUpdateUsers:
		system("cls");
		ShowUpdateUser();
		GoManageUserScreen();
		break;
	case enManage_Users::enFindUsers:
		system("cls");
		ShowFindUser();
		GoManageUserScreen();
		break;
	case enManage_Users::BackMainMenu:
		ShowMainMenu();

	default:
		GoManageUserScreen();
		    break;
	}

}


void ShowManageUsersScreen() {
	system("cls");
	cout << "*******************************************************\n";
	cout << "\t\tManage Users\n";
	cout << "********************************************************\n";
	cout << "\t\t [1] Users List.\n";
	cout << "\t\t [2] Add User.\n";
	cout << "\t\t [3] Delete User.\n";
	cout << "\t\t [4] Update User.\n";
	cout << "\t\t [5] Find User.\n";
	cout << "\t\t [6] Back Main Menu.\n";
	cout << "********************************************************\n";
	Users(ReadUserTableOption());
}






void List(int EnterNumber) {


	if (EnterNumber == enList::enClientList) {
		system("cls");
		ShowClientList();
		GoBackToMainMenu();

	}
	else if (EnterNumber == enList::enAddNewClient) {
		system("cls");
		ShowAddClientScreen();
		GoBackToMainMenu();
	}
	else if (EnterNumber == enList::enDeleteClient) {
		system("cls");
		ShowDeleteClient();
		GoBackToMainMenu();
	}
	else if (EnterNumber == enList::enUpdateClient) {
		system("cls");
		ShowUpdateClient();
		GoBackToMainMenu();
	}
	else if (EnterNumber == enList::enFindClient) {
		system("cls");
		ShowFindClient();
		GoBackToMainMenu();
	}
	else if (EnterNumber == enList::enTransactions) {
		system("cls");
		ShowTransactionsMenu();
		GoBackToMainMenu();
	}
	else if (EnterNumber == enList::enManageUsers) {
		system("cls");
		ShowManageUsersScreen();
		GoBackToMainMenu();

	}
	else if (EnterNumber == enList::enExit) {
		system("cls");
		ShowExitScreen();
	}


};


short ReadShowMenuOption() {
	short ReadShowMenuOption;
	cout << "\n<Choose a Number below [1] To [8]>";
	cin >> ReadShowMenuOption;
	return ReadShowMenuOption;
}

void ShowMainMenu() {

	system("cls");
	cout << "=============================================================\n";
	cout << "\t\tMain Menu Screen" << endl;
	cout << "=============================================================\n";
	cout << "\t\t[1] Show Client List.\n";
	cout << "\t\t[2] Add New Client.\n";
	cout << "\t\t[3] Delete Client.\n";
	cout << "\t\t[4] Update Client Info.\n";
	cout << "\t\t[5] Find Client.\n";
	cout << "\t\t[6] Transactions.\n";
	cout << "\t\t[7] Manage Users.\n";
	cout << "\t\t[8] Logout." << flush;
	cout << "\n=============================================================\n";
	List(ReadShowMenuOption());

}



int main() {

	ShowMainMenu();

	system("pause>0");
	return 0;
}