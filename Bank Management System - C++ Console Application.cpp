#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
#include <vector>
#include <fstream> 
#include <iomanip> 
using namespace std;

// Global variable for the data file name
string FileName = "Clients.txt";
string FileName1 = "Users.txt";

// Structure to represent a bank client
struct sClient
{
    string AccountNumber = "";  // Unique identifier for the client
    string PinCode = "";        // Security code for client access
    string ClientName = "";     // Full name of the client
    string Phone = "";          // Contact phone number
    double Balance = 0;         // Account balance
    bool MarkForDelete = false; // Flag to mark client for deletion
};

struct sUser
{
    string UserName = "";  
    string Password = "";                
    int Permissions = 0;       
    bool MarkForDelete = false; 
};

// Permission constants
enum enPermissions {
    pListClients = 1,
    pAddNewClient = 2,
    pDeleteClient = 4,
    pUpdateClient = 8,
    pFindClient = 16,
    pTransactions = 32,
    pManageUsers = 64,
    pAll = -1
};

// Global current user
sUser CurrentUser;

// Forward declarations
bool CheckAccessPermissions(int permission);
void ShowAccessDeniedMessage();
vector<sUser> loadDataToUsersFile(string FileName);

// Function to display the main menu
void PrintMenuScreen()
{
   cout << "\t  Bank Management System :" << endl;  
   cout << endl;
   cout << "====================================================" << endl;  
   cout << "\t\tMain Menu Screen" << endl;
   cout << "====================================================" << endl;  
   cout << "\t1** Show Clients List" << endl;
   cout << "\t2** Add New Client" << endl;
   cout << "\t3** Delete Client" << endl;
   cout << "\t4** Update Client Info" << endl;
   cout << "\t5** Find Client Info" << endl;
   cout << "\t6** Transactions" << endl;
   cout << "\t7** Manage Users" << endl;
   cout << "\t8** Logout" << endl;
   cout << "=====================================================" << endl;  
}

// Function to get user's menu choice with validation
int ChooseChoiceFromMenu()
{
    int choice = 1;
    do
    {
       cout << "Please, choose what do you want to do (1 to 8): ";
       cin >> choice;
    } while (choice < 1 || choice > 8);
    
    return choice;
}

// Function to get account number from user
string EnterAccountNumber()
{
    string AccountNumber;
    cout << "Please, Enter Account Number: ";
    cin >> AccountNumber; 
    return AccountNumber;
}

// Function to split a string into parts using a delimiter
vector<string> SplitString(string S1, string Delim)
{
    vector<string> vString;
    string word;
    int pos;
    
    while ((pos = S1.find(Delim)) != string::npos)
    {
        word = S1.substr(0, pos);
        if (word != "")
        {
            vString.push_back(word);
        }
        S1.erase(0, pos + Delim.length());
    }

    if (S1 != "")
    {
        vString.push_back(S1);
    }
    
    return vString;
}

// Function to convert a line from file into a client record
sClient ConvertLineToRecord(string Line, string Seperator = "#//#")
{
    sClient Client;
    vector<string> vDataClients = SplitString(Line, Seperator);
   
    if (vDataClients.size() >= 5)
    {
        Client.AccountNumber = vDataClients[0];
        Client.PinCode = vDataClients[1];
        Client.ClientName = vDataClients[2];
        Client.Phone = vDataClients[3];
        Client.Balance = stod(vDataClients[4]);
    }
    
    return Client;
}

// Function to convert a client record into a string line for file storage
string ConvertRecordToLine(sClient Client, string Seperator = "#//#")
{
    string sDataRecord = "";
    sDataRecord += Client.AccountNumber + Seperator;
    sDataRecord += Client.PinCode + Seperator;
    sDataRecord += Client.ClientName + Seperator;
    sDataRecord += Client.Phone + Seperator;
    sDataRecord += to_string(Client.Balance);
    return sDataRecord;
}

// Function to load client data from file into a vector
vector<sClient> loadDataToFile(string FileName)
{
    vector<sClient> vClients;
    fstream MyFile;
    MyFile.open(FileName, ios::in);
    
    if (MyFile.is_open())
    {
        string Line;
        sClient Client;
        
        while (getline(MyFile, Line))
        {
            if (!Line.empty())
            {
                Client = ConvertLineToRecord(Line);
                vClients.push_back(Client);
            }
        }  
        MyFile.close();
    }
    
    return vClients;
}

// Function to display all clients in a formatted table
void PrintEachClientData(vector<sClient> vClients) 
{
    for (sClient Client : vClients)
    {
        cout << "|" << setw(15) << left << Client.AccountNumber;
        cout << "|" << setw(12) << left << Client.PinCode;
        cout << "|" << setw(40) << left << Client.ClientName;
        cout << "|" << setw(10) << left << Client.Phone;
        cout << "|" << setw(10) << left << Client.Balance << "|" << endl;
    }
}

void ShowClientsList(vector<sClient> vClients)
{
    if (!CheckAccessPermissions(pListClients))
    {
        ShowAccessDeniedMessage();
        return;
    }

    cout << "_____________________________________________________________________________________________" << endl;
    cout << "|" << left << setw(15) << "AccountNumber";
    cout << "|" << left << setw(12) << "PinCode";
    cout << "|" << left << setw(40) << "Client Name";
    cout << "|" << left << setw(10) << "Phone";
    cout << "|" << left << setw(10) << "Balance" << "|" << endl;
    cout << "_____________________________________________________________________________________________" << endl;
   
    PrintEachClientData(vClients);
    cout << "_____________________________________________________________________________________________" << endl; 
}

// Function to check if a client exists by account number
bool IsClientExistByAccountNumber(vector<sClient>& vClients, string AccountNumber) 
{
    for (sClient& Client : vClients)
    {
        if (Client.AccountNumber == AccountNumber)
        {
            return true;
        }
    }
    return false;
}

// Function to save clients to file
void SaveClientsToFile(vector<sClient>& vClients, string FileName)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out);
    
    if (MyFile.is_open())
    {
        for (sClient& Client : vClients)
        {
            if (!Client.MarkForDelete)
            {
                string Line = ConvertRecordToLine(Client);
                MyFile << Line << endl;
            }
        }  
        MyFile.close();
    }
}    

// Function to add new clients to the system
vector<sClient> AddNewClient(vector<sClient> vClients)
{
    if (!CheckAccessPermissions(pAddNewClient))
    {
        ShowAccessDeniedMessage();
        return vClients;
    }

    sClient Client;
    char Answer = 'Y';
    
    cout << "_______________________________________" << endl;
    cout << " ADD New Clients Screen" << endl;
    cout << "_______________________________________" << endl;
    
    do
    {
        cout << "Adding New Client:" << endl;
        string AccountNumber;
        
        do
        {
            AccountNumber = EnterAccountNumber();
            if (IsClientExistByAccountNumber(vClients, AccountNumber))
            {
                cout << "Client with Account Number (" << AccountNumber << ") already Exists." << endl;
            }
        } while (IsClientExistByAccountNumber(vClients, AccountNumber));
        
        Client.AccountNumber = AccountNumber;
        
        cout << "Enter Pin Code: ";
        getline(cin >> ws, Client.PinCode);
        
        cout << "Enter Client Name: ";
        getline(cin >> ws, Client.ClientName);
        
        cout << "Enter Phone: ";
        getline(cin >> ws, Client.Phone);
        
        cout << "Enter Balance: ";
        cin >> Client.Balance;
        
        vClients.push_back(Client);
        SaveClientsToFile(vClients, FileName);
        
        cout << "Client Added Successfully!" << endl;
        cout << "Do you want to add more Clients Y/N: ";
        cin >> Answer;
        
    } while (toupper(Answer) == 'Y');
    
    return vClients;
}

// Function to find a client by account number
bool FindClientByAccountNumber(vector<sClient> vClients, string AccountNumber, sClient& FoundClient)
{
    for (sClient Client : vClients)
    {
        if (Client.AccountNumber == AccountNumber)
        {
            FoundClient = Client;
            return true;
        }
    }
    return false;
}

// Function to mark a client for deletion
bool MarkClientForDeleteByAccountNumber(vector<sClient>& vClients, string AccountNumber) 
{
    for (sClient& Client : vClients) 
    {
        if (Client.AccountNumber == AccountNumber)
        {
            Client.MarkForDelete = true;
            return true;
        }
    }
    return false;
}

// Function to display client data
void PrintClientData(vector<sClient> vClients, string AccountNumber)
{
    cout << "The following are the Client details: " << endl;
    cout << "-----------------------------------------------------" << endl;
    for (sClient Client : vClients)
    {
       if (Client.AccountNumber == AccountNumber)
       {
           cout << "AccountNumber: " << Client.AccountNumber << endl; 
           cout << "PinCode: " << Client.PinCode << endl;
           cout << "ClientName: " << Client.ClientName << endl;
           cout << "Phone: " << Client.Phone << endl;
           cout << "Balance: " << Client.Balance << endl;
       } 
    }
    cout << "-----------------------------------------------------" << endl;
}

// Function to delete a client by account number
vector<sClient> DeleteClientByAccountNumber(vector<sClient> vClients, string FileName)
{
    if (!CheckAccessPermissions(pDeleteClient))
    {
        ShowAccessDeniedMessage();
        return vClients;
    }

    sClient Client;
    char Answer = 'Y';
    
    cout << "_______________________________________" << endl;
    cout << " Delete Client Screen" << endl;
    cout << "_______________________________________" << endl;
    
    string AccountNumber;

    do
    {
        AccountNumber = EnterAccountNumber();
        if (!FindClientByAccountNumber(vClients, AccountNumber, Client))
        {
            cout << "Client with Account Number (" << AccountNumber << ") does not Exist!" << endl;
        }
    } while (!FindClientByAccountNumber(vClients, AccountNumber, Client));

    PrintClientData(vClients, AccountNumber);
    
    cout << "Are you sure you want to Delete this Client Y/N: ";
    cin >> Answer;
    cin.ignore();

    if (toupper(Answer) == 'Y')
    {
        MarkClientForDeleteByAccountNumber(vClients, AccountNumber);
        SaveClientsToFile(vClients, FileName);
        vClients = loadDataToFile(FileName);
        cout << "Client Deleted Successfully!" << endl;
    }
    
    return vClients;
}

// Function to get updated client data
sClient ChangeClientData(sClient Client) 
{
    cout << "Enter new data for client " << Client.AccountNumber << ":" << endl;
    cout << "PinCode: ";
    cin.ignore();
    getline(cin, Client.PinCode);
    cout << "Client Name: ";
    getline(cin, Client.ClientName);
    cout << "Phone: ";
    getline(cin, Client.Phone);
    cout << "Balance: ";
    cin >> Client.Balance;
    return Client;
}

// Function to update existing client information
vector<sClient> UpdateClientData(vector<sClient> vClients, string FileName)
{
    if (!CheckAccessPermissions(pUpdateClient))
    {
        ShowAccessDeniedMessage();
        return vClients;
    }

    sClient Client;
    char Answer = 'Y';
    
    cout << "_______________________________________" << endl;
    cout << " Update Client Info Screen" << endl;
    cout << "_______________________________________" << endl;

    string AccountNumber;
        
    do
    {
        AccountNumber = EnterAccountNumber();
        if (!IsClientExistByAccountNumber(vClients, AccountNumber))
        {
            cout << "Client with Account Number (" << AccountNumber << ") Does Not Exist." << endl;
        }
    } while (!IsClientExistByAccountNumber(vClients, AccountNumber));
    
    PrintClientData(vClients, AccountNumber);

    cout << "Do you want to update this client Y/N: ";
    cin >> Answer;

    if (toupper(Answer) == 'Y')
    {
        for (sClient& Client : vClients)
        {
            if (Client.AccountNumber == AccountNumber)
            {
                Client = ChangeClientData(Client);
                break;
            }   
        }
        SaveClientsToFile(vClients, FileName);
        cout << "Client Updated Successfully!" << endl;
    }
         
    return vClients;
}

// Function to find and display a specific client
void FindClient(vector<sClient> vClients)
{
    if (!CheckAccessPermissions(pFindClient))
    {
        ShowAccessDeniedMessage();
        return;
    }

    string AccountNumber;
    sClient FoundClient;
    
    cout << "_______________________________________" << endl;
    cout << " Find Client Screen" << endl;
    cout << "_______________________________________" << endl;
    
    AccountNumber = EnterAccountNumber();
    
    if (FindClientByAccountNumber(vClients, AccountNumber, FoundClient))
    {
        PrintClientData(vClients, AccountNumber);
    }
    else
    {
        cout << "Client with Account Number (" << AccountNumber << ") not found!" << endl;
    }
}

// Transactions Functions
void PrintTransactionsMenuScreen()
{
    if (!CheckAccessPermissions(pTransactions))
    {
        ShowAccessDeniedMessage();
        return;
    }
   
    cout << "====================================================" << endl;  
    cout << "\t\tTransactions Menu Screen" << endl;
    cout << "====================================================" << endl;  
    cout << "\t1** Deposit" << endl;
    cout << "\t2** Withdraw" << endl;
    cout << "\t3** Total Balances" << endl;
    cout << "\t4** Main Menu" << endl;
    cout << "=====================================================" << endl;  
}

int ChooseChoiceFromTransactionsMenu()
{
    int TransactionsChoice = 1;
    do
    {
       cout << "Please, choose what do you want to do (1 to 4): ";
       cin >> TransactionsChoice;
    } while (TransactionsChoice < 1 || TransactionsChoice > 4);
    
    return TransactionsChoice;
}

void ShowDepositScreen(vector<sClient>& vClients)
{
    string AccountNumber;
    sClient Client;
    double DepositAmount = 0;
    char DepositAnswer = 'Y';
    
    cout << "_______________________________________" << endl;
    cout << " Deposit Screen" << endl;
    cout << "_______________________________________" << endl;
    
    do
    {
        AccountNumber = EnterAccountNumber();
        if (!FindClientByAccountNumber(vClients, AccountNumber, Client))
        {
            cout << "Client with Account Number (" << AccountNumber << ") not found!" << endl;
        }
    } while (!FindClientByAccountNumber(vClients, AccountNumber, Client));
    
    PrintClientData(vClients, AccountNumber);
    
    do {
        cout << "Please, enter deposit amount: ";
        cin >> DepositAmount;
        if (DepositAmount <= 0) {
            cout << "Amount must be positive. Please try again." << endl;
        }
    } while (DepositAmount <= 0);

    cout << "Are you sure you want to perform this transaction Y/N: ";
    cin >> DepositAnswer;

    if (toupper(DepositAnswer) == 'Y')
    {
        for (sClient& Client : vClients)
        {
            if (Client.AccountNumber == AccountNumber)
            {
                Client.Balance += DepositAmount;
                SaveClientsToFile(vClients, FileName);
                cout << "Deposit Successful! New Balance: " << Client.Balance << endl;
                break;
            }
        }
    }
}

void ShowWithdrawScreen(vector<sClient>& vClients)
{
    string AccountNumber;
    sClient Client;
    double WithdrawAmount = 0;
    char WithdrawAnswer = 'Y';
    
    cout << "_______________________________________" << endl;
    cout << " Withdraw Screen" << endl;
    cout << "_______________________________________" << endl;
    
    do
    {
        AccountNumber = EnterAccountNumber();
        if (!FindClientByAccountNumber(vClients, AccountNumber, Client))
        {
            cout << "Client with Account Number (" << AccountNumber << ") not found!" << endl;
        }
    } while (!FindClientByAccountNumber(vClients, AccountNumber, Client));
    
    PrintClientData(vClients, AccountNumber);

    do
    {  
        cout << "Please, enter withdraw amount: ";
        cin >> WithdrawAmount;
        
        if (WithdrawAmount <= 0) {
            cout << "Amount must be positive. Please try again." << endl;
        }
        else if (Client.Balance < WithdrawAmount) {
            cout << "Amount exceeds the balance, you can withdraw up to: " << Client.Balance << endl;
        }

    } while (WithdrawAmount <= 0 || Client.Balance < WithdrawAmount);
    
    cout << "Are you sure you want to perform this transaction Y/N: ";
    cin >> WithdrawAnswer;

    if (toupper(WithdrawAnswer) == 'Y')
    {
        for (sClient& Client : vClients)
        {
            if (Client.AccountNumber == AccountNumber)
            {
                Client.Balance -= WithdrawAmount;
                SaveClientsToFile(vClients, FileName);
                cout << "Withdrawal Successful! New Balance: " << Client.Balance << endl;
                break;
            }
        }
    }
}

void ShowTotalBalancesScreen(vector<sClient>& vClients)
{
    double TotalBalances = 0;
    cout << endl;
    cout << "Client List (" << vClients.size() << ") Client(s)" << endl;
    ShowClientsList(vClients);
    for (sClient Client : vClients)
    {
       TotalBalances += Client.Balance;
    }
    
    cout << "Total Balances = " << TotalBalances << endl;
}

void ClientTransactions(vector<sClient>& vClients)  
{
    bool ContinueClientTransactionsRunning = true;
    
    do
    {
        system("cls");
        PrintTransactionsMenuScreen();
        int TransactionsChoice = ChooseChoiceFromTransactionsMenu();

        switch(TransactionsChoice)
        {
            case 1:
                ShowDepositScreen(vClients);  
                system("pause");  
                break;
                
            case 2:
                ShowWithdrawScreen(vClients);  
                system("pause");
                break;
                
            case 3:
                ShowTotalBalancesScreen(vClients);
                system("pause");
                break;
                
            case 4:
                ContinueClientTransactionsRunning = false;
                break;
        }        
    } while (ContinueClientTransactionsRunning);
}

// User Management Functions
string EnterUserName()
{
    string UserName;
    cout << "Please, Enter User Name: ";
    cin >> UserName; 
    return UserName;
}

string ConvertRecordToLineUser(sUser User, string Seperator = "#//#")
{
    string sDataRecord = "";
    sDataRecord += User.UserName + Seperator;
    sDataRecord += User.Password + Seperator;
    sDataRecord += to_string(User.Permissions);
    return sDataRecord;
}

sUser ConvertLineToRecordUser(string Line, string Seperator = "#//#")
{
    sUser User;
    vector<string> vDataUsers = SplitString(Line, Seperator);
   
    if (vDataUsers.size() >= 3)
    {
        User.UserName = vDataUsers[0];
        User.Password = vDataUsers[1];
        User.Permissions = stoi(vDataUsers[2]);
    }
    
    return User;
}

vector<sUser> loadDataToUsersFile(string FileName)
{
    vector<sUser> vManageUsers;
    fstream MyFile;
    MyFile.open(FileName, ios::in);
    
    if (MyFile.is_open())
    {
        string Line;
        sUser User;
        
        while (getline(MyFile, Line))
        {
            if (!Line.empty())
            {
                User = ConvertLineToRecordUser(Line);
                vManageUsers.push_back(User);
            }
        }  
        MyFile.close();
    }
    return vManageUsers;
}

void SaveUsersToFile(vector<sUser>& vManageUsers, string FileName1)
{
    fstream MyFile;
    MyFile.open(FileName1, ios::out);
    
    if (MyFile.is_open())
    {
        for (sUser& User : vManageUsers)
        {
            if (!User.MarkForDelete)
            {
                string Line = ConvertRecordToLineUser(User);
                MyFile << Line << endl;
            }
        }  
        MyFile.close();
    }
}

int ReadPermissionsSet()
{
    char Answer = 'Y';
    int Permissions = 0;
    
    cout << "Do you want to give full Access? Y/N: ";
    cin >> Answer;

    if (toupper(Answer) == 'Y')
    {
        return -1;
    }
    else
    {
        cout << "Show Client List? Y/N: ";
        cin >> Answer;
        if (toupper(Answer) == 'Y') Permissions += pListClients;

        cout << "Add New Client? Y/N: ";
        cin >> Answer;
        if (toupper(Answer) == 'Y') Permissions += pAddNewClient;

        cout << "Delete Client? Y/N: ";
        cin >> Answer;
        if (toupper(Answer) == 'Y') Permissions += pDeleteClient;

        cout << "Update Client? Y/N: ";
        cin >> Answer;
        if (toupper(Answer) == 'Y') Permissions += pUpdateClient;

        cout << "Find Client? Y/N: ";
        cin >> Answer;
        if (toupper(Answer) == 'Y') Permissions += pFindClient;

        cout << "Transactions? Y/N: ";
        cin >> Answer;
        if (toupper(Answer) == 'Y') Permissions += pTransactions;

        cout << "Manage Users? Y/N: ";
        cin >> Answer;
        if (toupper(Answer) == 'Y') Permissions += pManageUsers;
        
        return Permissions;
    }
}

void PrintManageUsersMenuScreen()
{
    if (!CheckAccessPermissions(pManageUsers))
    {
        ShowAccessDeniedMessage();
        return;
    }

    cout << "====================================================" << endl;  
    cout << "\t\tManage Users Menu Screen" << endl;
    cout << "====================================================" << endl;  
    cout << "\t1** List Users" << endl;
    cout << "\t2** Add New User" << endl;
    cout << "\t3** Delete User" << endl;
    cout << "\t4** Update User" << endl;
    cout << "\t5** Find User" << endl;
    cout << "\t6** Main Menu" << endl;
    cout << "=====================================================" << endl;  
}

int ChooseChoiceFromManageUsersMenuScreen()
{
    int ManageUsersChoice = 1;
    do
    {
       cout << "Please, choose what do you want to do (1 to 6): ";
       cin >> ManageUsersChoice;
    } while (ManageUsersChoice < 1 || ManageUsersChoice > 6);
    
    return ManageUsersChoice;
}

void PrintEachUserData(vector<sUser>& vManageUsers) 
{
    for (sUser User : vManageUsers)
    {
        cout << "|" << setw(40) << left << User.UserName;
        cout << "|" << setw(12) << left << User.Password;
        cout << "|" << setw(10) << left << User.Permissions << "|" << endl;
    }
}

void ShowListUsers(vector<sUser>& vManageUsers)
{
    printf("\t\t\t\t\t Users List (%d) User(s)\n", vManageUsers.size());
    cout << "_____________________________________________________________________________________________" << endl;
    cout << "|" << left << setw(40) << "User Name";
    cout << "|" << left << setw(12) << "Password";
    cout << "|" << left << setw(10) << "Permissions" << "|" << endl;
    cout << "_____________________________________________________________________________________________" << endl;
   
    PrintEachUserData(vManageUsers);
    cout << "_____________________________________________________________________________________________" << endl; 
}

bool IsUserExistByUserName(vector<sUser>& vManageUsers, string UserName) 
{
    for (sUser& User : vManageUsers)
    {
        if (User.UserName == UserName)
        {
            return true;
        }
    }
    return false;
}

vector<sUser> AddNewUser(vector<sUser>& vManageUsers)
{
    sUser User;
    char Answer = 'Y';
    string UserName, Password;

    cout << "_______________________________________" << endl;
    cout << " ADD New Users Screen" << endl;
    cout << "_______________________________________" << endl;
    
    do
    {
        cout << "Adding New User:" << endl;
       
        UserName = EnterUserName();

        cout << "Enter Password: ";
        cin >> Password;

        while (IsUserExistByUserName(vManageUsers, UserName))
        {
            cout << "User with [" << UserName << "] already Exists, Enter another User Name: ";
            cin >> UserName;
        } 
        
        User.UserName = UserName;
        User.Password = Password;
        User.Permissions = ReadPermissionsSet();

        vManageUsers.push_back(User);
        SaveUsersToFile(vManageUsers, FileName1);
        
        cout << "User Added Successfully!" << endl;
        cout << "Do you want to add more Users Y/N: ";
        cin >> Answer;
        
    } while (toupper(Answer) == 'Y');
    
    return vManageUsers;
}

bool FindUserByUserName(vector<sUser> vManageUsers, string UserName, sUser& FoundUser)
{
    for (sUser User : vManageUsers)
    {
        if (User.UserName == UserName)
        {
            FoundUser = User;
            return true;
        }
    }
    return false;
}

void PrintUserData(vector<sUser> vManageUsers, string UserName)
{
    cout << "The following are the User details: " << endl;
    cout << "-----------------------------------------------------" << endl;
    for (sUser User : vManageUsers)
    {
       if (User.UserName == UserName)
       {
           cout << "User Name: " << User.UserName << endl; 
           cout << "Password: " << User.Password << endl;
           cout << "Permissions: " << User.Permissions << endl;
       } 
    }
    cout << "-----------------------------------------------------" << endl;
}

bool MarkUserForDeleteByUserName(vector<sUser>& vManageUsers, string UserName) 
{
    for (sUser& User : vManageUsers) 
    {
        if (User.UserName == UserName)
        {
            User.MarkForDelete = true;
            return true;
        }
    }
    return false;
}

vector<sUser> DeleteUserByUserName(vector<sUser>& vManageUsers, string FileName1)
{
    sUser User;
    char Answer = 'Y';
    
    cout << "_______________________________________" << endl;
    cout << " Delete User Screen" << endl;
    cout << "_______________________________________" << endl;
    
    string UserName;

    do
    {
        UserName = EnterUserName();
        if (!FindUserByUserName(vManageUsers, UserName, User))
        {
            cout << "User with User Name (" << UserName << ") does not Exist!" << endl;
        }
    } while (!FindUserByUserName(vManageUsers, UserName, User));

    PrintUserData(vManageUsers, UserName);
    
    cout << "Are you sure you want to Delete this User Y/N: ";
    cin >> Answer;
    cin.ignore();

    if (toupper(Answer) == 'Y')
    {
        MarkUserForDeleteByUserName(vManageUsers, UserName);
        SaveUsersToFile(vManageUsers, FileName1);
        vManageUsers = loadDataToUsersFile(FileName1);
        cout << "User Deleted Successfully!" << endl;
    }
    
    return vManageUsers;
}

sUser ChangeUserData(sUser User) 
{
    cout << "Enter new data for " << User.UserName << ":" << endl;
    cout << "Enter Password: ";
    cin.ignore();
    getline(cin, User.Password);
    
    User.Permissions = ReadPermissionsSet();
    return User;
}

vector<sUser> UpdateUserData(vector<sUser>& vManageUsers, string FileName1)
{
    sUser User;
    char Answer = 'Y';
    
    cout << "_______________________________________" << endl;
    cout << " Update User Info Screen" << endl;
    cout << "_______________________________________" << endl;

    string UserName;
        
    do
    {
        UserName = EnterUserName();
        if (!IsUserExistByUserName(vManageUsers, UserName))
        {
            cout << "User with User name (" << UserName << ") Does Not Exist." << endl;
        }
    } while (!IsUserExistByUserName(vManageUsers, UserName));
    
    PrintUserData(vManageUsers, UserName);

    cout << "Do you want to Update User Y/N: ";
    cin >> Answer;

    if (toupper(Answer) == 'Y')
    {
        for (sUser& User : vManageUsers)
        {
            if (User.UserName == UserName)
            {
                User = ChangeUserData(User);
                break;
            }   
        }
        SaveUsersToFile(vManageUsers, FileName1);
        cout << "User Updated Successfully!" << endl;
    }
         
    return vManageUsers;
}

void FindUser(vector<sUser>& vManageUsers)
{
    string UserName;
    sUser FoundUser;

    cout << "_______________________________________" << endl;
    cout << " Find User Screen                      " << endl;
    cout << "_______________________________________" << endl;

    UserName = EnterUserName();

    if (FindUserByUserName(vManageUsers, UserName, FoundUser))
    {
        PrintUserData(vManageUsers, UserName);
    }
    else
    {
        cout << "User with User Name (" << UserName << ") not found!" << endl;
    }
}

// Permission checking function
bool CheckAccessPermissions(int permission)
{
    if (CurrentUser.Permissions == -1) // Full access
        return true;    
    if ((CurrentUser.Permissions & permission) == permission)
       return true;
    else
       return false;
}

void ShowAccessDeniedMessage()
{
    cout << "---------------------------------" << endl;
    cout << "Access Denied" << endl;
    cout << "You Don't Have Permission To Do this," << endl;
    cout << "Please Contact Your Admin." << endl;
    cout << "---------------------------------" << endl;
}

bool LoginScreen(vector<sUser>& vManageUsers)
{
    string UserName, Password;
    
    cout << "__________________________" << endl;
    cout << " Login Screen             " << endl;
    cout << "__________________________" << endl;

    UserName = EnterUserName();
    cout << "Enter Password: ";
    cin >> Password;

    for (sUser& User : vManageUsers)
    {
        if (User.UserName == UserName && User.Password == Password)
        {
            CurrentUser = User;
            cout << "Login Successful! Welcome " << User.UserName << endl;
            system("pause");
            return true;
        }
    }
    
    cout << "Invalid User Name / Password!" << endl;
    system("pause");
    return false;
}

void ManageUsers(vector<sUser>& vManageUsers)
{
    bool ContinueManageUsersRunning = true;
    
    do
    {
        system("cls");
        PrintManageUsersMenuScreen();
        int ManageUsersChoice = ChooseChoiceFromManageUsersMenuScreen();
        
        switch(ManageUsersChoice)
        {
            case 1:
                ShowListUsers(vManageUsers);
                system("pause");
                break;
                
            case 2:
                vManageUsers = AddNewUser(vManageUsers);
                system("pause");
                break;
                
            case 3:
                vManageUsers = DeleteUserByUserName(vManageUsers, FileName1);
                system("pause");
                break;
                
            case 4:
                vManageUsers = UpdateUserData(vManageUsers, FileName1);
                system("pause");
                break;
                
            case 5:
                FindUser(vManageUsers);
                system("pause");
                break;
                
            case 6:
                ContinueManageUsersRunning = false;
                break;
        }
        
    } while (ContinueManageUsersRunning);
}

void MainMenu()
{
    vector<sClient> vClients = loadDataToFile(FileName);
    vector<sUser> vManageUsers = loadDataToUsersFile(FileName1);
    bool ContinueRunning = true;

    do
    {
        system("cls");
        PrintMenuScreen();
        int choice = ChooseChoiceFromMenu();
    
        switch(choice)
        {
            case 1:
                cout << endl;
                cout << "Client List (" << vClients.size() << ") Client(s)" << endl;
                ShowClientsList(vClients);
                system("pause");
                break;
                
            case 2:
                vClients = AddNewClient(vClients);
                system("pause");
                break;
                
            case 3:
                vClients = DeleteClientByAccountNumber(vClients, FileName);
                system("pause");
                break;
                
            case 4:
                vClients = UpdateClientData(vClients, FileName);
                system("pause");
                break;
                
            case 5:
                FindClient(vClients);
                system("pause");
                break;
            
            case 6:
                ClientTransactions(vClients);
                system("pause");
                break;
                
            case 7:
                ManageUsers(vManageUsers);
                system("pause");
                break;
                
            case 8:
                ContinueRunning = false;
                cout << "Logging out..." << endl;
                system("pause");
                break;
        }
        
    } while (ContinueRunning);
}

void Login()
{
    vector<sUser> vManageUsers = loadDataToUsersFile(FileName1);
    
    while (true)
    {
        system("cls");
        if (LoginScreen(vManageUsers))
        {
            MainMenu();
        }
    }
}

// Main function
int main()
{
    Login();
    return 0;
}