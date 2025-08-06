#include <iostream>
#include <string>
#include <vector>
#include <cctype>
#include <iomanip>
#include <fstream>
#include "MyLibrary.h"
#include <chrono>
#include <thread>
using namespace std;
void ShowLoadingBar(int seconds)
{
    cout << "Loading: ";
    for (int i = 0; i < seconds; ++i)
    {
        cout << ".";
        cout.flush(); // تحديث فوري للشاشة
        this_thread::sleep_for(chrono::seconds(1));
    }
    cout << " Done!\n";
}
struct stPermission
{
    bool ShowListClients = false;
    bool AddNewClient = false;
    bool DeletClient = false;
    bool UpdateClients = false;
    bool FindClient = false;
    bool Transactions = false;
    bool ManageUsers = false;
};
struct stUser
{
    string UserName;
    string Password;
    stPermission Permission;
};
enum enPermissions
{
    ShowClients,
    AddClients,
    DeleteClients,
    FindClients,
    UpdateClients,
    Transactions,
    enmManageUsers
};
void ManageUsers(stUser &User);
void LoginSystemBankScreen();
void PrintAccessDenied()
{
    cout << "\n=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-\n";
    cout << " Access Denied !_!";
    cout << "\n You dont have permission to do this , Please \n contact the Admin. ";
    cout << "\n=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-\n\a";
    system("pause");
}
bool CheckUserPermissions(stUser &User, enPermissions Type)
{
    switch (Type)
    {
    case enPermissions::ShowClients:
        return (User.Permission.ShowListClients);
    case enPermissions::AddClients:
        return (User.Permission.AddNewClient);
    case enPermissions::DeleteClients:
        return (User.Permission.DeletClient);
    case enPermissions::FindClients:
        return (User.Permission.FindClient);
    case enPermissions::UpdateClients:
        return (User.Permission.UpdateClients);
    case enPermissions::Transactions:
        return (User.Permission.Transactions);
    case enPermissions::enmManageUsers:
        return (User.Permission.ManageUsers);
    default:
        return false;
    }
}
struct stClintData
{
    string AccountNumber;
    int PinCode;
    string Name;
    string Phone;
    double AcountBalance;
};
stClintData SplitFromLineToClintStructure(string RecordLine, string delim = "#//#")
{
    stClintData Clint;
    vector<string> vline;
    int pos = 0;
    string Data = "";
    while ((pos = RecordLine.find(delim)) != std::string::npos)
    {
        Data = RecordLine.substr(0, pos);
        vline.push_back(Data);
        RecordLine.erase(0, pos + delim.length());
    }
    vline.push_back(RecordLine);
    if (vline.size() == 5)
    {
        Clint.AccountNumber = vline[0];
        Clint.PinCode = stoi(vline[1]);
        Clint.Name = vline[2];
        Clint.Phone = vline[3];
        Clint.AcountBalance = stod(vline[4]);
    }

    return Clint;
}
stClintData CurrentClient;
bool CheckIfThisAccountNumberFoundOrNot(stClintData ClientForCheck, bool CheckPinCode = false)
{
    // This function check about account number or account number and pincode if you made it's value=true,
    // then return the current data for this client .
    stClintData Client;
    vector<string> vEachClient;
    MyLib::LoadDataFromFileToVector("MyNewFile.txt", vEachClient);
    for (string &n : vEachClient)
    {
        Client = SplitFromLineToClintStructure(n);
        if (CheckPinCode)
        {
            if (Client.AccountNumber == ClientForCheck.AccountNumber && Client.PinCode == ClientForCheck.PinCode)
            {
                CurrentClient = Client;
                return true;
            }
        }
        else
        {
            if (Client.AccountNumber == ClientForCheck.AccountNumber)
            {
                return true;
            }
        }
    }
    return false;
}
stClintData ReadClintData()
{
    stClintData Clint1;
    cout << "\n Pleas enter clint data here : \n";
    Clint1.AccountNumber = MyLib_String::ReadWord("\nPleas enter the Acount number here : ");
    while (CheckIfThisAccountNumberFoundOrNot(Clint1))
    {
        cout << "\n ( pos! ) This account number is found alright ! \n ";
        Clint1.AccountNumber = MyLib_String::ReadWord("\nPleas enter the Acount number here : ");
    }
    Clint1.PinCode = MyLib_Number::ReadNumber("\n Pleas enter the Acount Pin code here : ");
    Clint1.Name = MyLib_String::ReadText("\n Pleas enter the Acount Name here : ");
    Clint1.Phone = MyLib_String::ReadWord("\n Pleas enter the Acount phone here : ");
    Clint1.AcountBalance = MyLib_Number::ReadNumber("\n Pleas enter the acount balance here : ");
    return Clint1;
}
string ConvertClintDataToOneLine(stClintData Clint, string delim = "#//#")
{
    string line = "";
    line = Clint.AccountNumber + delim + to_string(Clint.PinCode) + delim + Clint.Name + delim + Clint.Phone + delim + to_string(Clint.AcountBalance);
    return line;
}
string ConvertUserDataToOneLine(stUser User, string delim = "#//#")
{
    string line = "";
    line = User.UserName + delim + User.Password + delim + to_string(User.Permission.ShowListClients) + delim +
           to_string(User.Permission.AddNewClient) + delim + to_string(User.Permission.DeletClient) + delim +
           to_string(User.Permission.UpdateClients) + delim + to_string(User.Permission.FindClient) + delim +
           to_string(User.Permission.Transactions) + delim + to_string(User.Permission.ManageUsers);
    return line;
}
void PressEnterToExit()
{
    cout << "\nPress (Enter) to exits ....!";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    cin.ignore();
}
void SaveDataFromLineToFile(string &line, string NameFile)
{
    fstream my_file;
    my_file.open(NameFile, ios::app | ios::out); // write mode
    if (my_file.is_open())
    {
        if (line != "")
        {
            my_file << line << endl;
        }
        my_file.close();
    }
    cout << "\n (: The client data is added sucessfuly :)\n";
}
void AddOneClint()
{
    stClintData Clint1 = ReadClintData();
    string line = ConvertClintDataToOneLine(Clint1);
    SaveDataFromLineToFile(line, "MyNewFile.txt");
}
void AddClints()
{
    char AddMore = 'y';
    do
    {
        system("cls");
        cout << "\n\t===============================================\n";
        cout << "\t\t   Adding clients screen ";
        cout << "\n\t===============================================\n";
        cout << "Adding New Client:\n\n";
        AddOneClint();
        cout << "\n Do you want to add more clients' data ?!(y/n) : ";
        cin >> AddMore;

    } while (tolower(AddMore) == 'y');
}
void PrintTitelOfTable(int NumberOfClients)
{
    printf("\n\t\t\t\t Clients list have (%d) Client/s \t\t\t\t\n", NumberOfClients);
    cout << "-----------------------------------------------------------------------------------------------" << endl;
    cout << " | " << left << setw(14) << "Account number";
    cout << "|" << left << setw(7) << "Pin code";
    cout << "|" << left << setw(28) << "Client Name" << setw(4);
    cout << "|" << left << setw(15) << "Phone Number";
    cout << "|" << "Balance" << left << setw(10);
    cout << "\n-----------------------------------------------------------------------------------------------\n";
}
void PrintClintData(stClintData client)
{
    cout << " |" << left << setw(15) << client.AccountNumber;
    cout << "|" << left << setw(8) << client.PinCode;
    cout << "|" << left << setw(28) << client.Name;
    cout << "|" << left << setw(18) << client.Phone;
    cout << "|" << left << setw(16) << client.AcountBalance << endl;
}
void ShowClientsData()
{
    system("cls");
    stClintData client;
    vector<string> vEachLineOfClient;
    MyLib::LoadDataFromFileToVector("MyNewFile.txt", vEachLineOfClient);
    int NumberOfClients = vEachLineOfClient.size();
    PrintTitelOfTable(NumberOfClients);
    for (string &PersonData : vEachLineOfClient)
    {
        client = SplitFromLineToClintStructure(PersonData);
        PrintClintData(client);
    }
}
void PrintCardClient(stClintData client, bool find)
{
    if (find == false)
    {
        cout << "\n Sorry but this client not found here !\n";
    }
    else
    {
        cout << "\n||||||||||||||||||||||||||||||||||||||||||||||||||\n";
        cout << "The account number  : " << client.AccountNumber;
        cout << "\nThe Pin Code        : " << client.PinCode;
        cout << "\nThe account Name    : " << client.Name;
        cout << "\nThe phone number    : " << client.Phone;
        cout << "\nThe account balance : " << client.AcountBalance << "$";
        cout << "\n||||||||||||||||||||||||||||||||||||||||||||||||||\n";
    }
}
bool SearchAboutClientByAccountNumber(stClintData &Client)
{
    string SearchAccountNumber = MyLib_String::ReadWord("Pleas enter the account number you want here : ");
    vector<string> vEachClient;
    MyLib::LoadDataFromFileToVector("MyNewFile.txt", vEachClient);
    for (string &n : vEachClient)
    {
        Client = SplitFromLineToClintStructure(n);
        if (Client.AccountNumber == SearchAccountNumber)
        {
            return true;
        }
    }
    return false;
}
void DeletOneSpecificLineFromFile(string &line, string NameFile)
{
    vector<string> VFileContent;
    vector<string> VFileContentUpDated;
    MyLib::LoadDataFromFileToVector(NameFile, VFileContent);
    for (string &n : VFileContent)
    {
        if (line != n)
        {
            VFileContentUpDated.push_back(n);
        }
    }
    MyLib::SaveDataFromVectorToFile(NameFile, VFileContentUpDated);
    cout << "\n The line has been delet succesfully from file \n";
}
void DeletOneClient()
{
    system("cls");
    cout << "\n\t===============================================\n";
    cout << "\t\t   Delet client screen ";
    cout << "\n\t===============================================\n";
    stClintData client;
    char ans = 'n';
    bool find = SearchAboutClientByAccountNumber(client);
    PrintCardClient(client, find);
    if (find)
    {
        cout << "\n Are you sure to delet this client ?! ,(y/n) : ";
        cin >> ans;
        if (tolower(ans) == 'y')
        {
            string lineClient = ConvertClintDataToOneLine(client);
            DeletOneSpecificLineFromFile(lineClient, "MyNewFile.txt");
            cout << "\n\a So the client deleted successfully \n";
        }
    }
    PressEnterToExit();
}
void UpdateClientInformationByAccountNumber()
{
    system("cls");
    cout << "\n\t===============================================\n";
    cout << "\t\t   Updating data screen  ";
    cout << "\n\t===============================================\n";
    stClintData client;
    char ans = 'n';
    bool found = SearchAboutClientByAccountNumber(client);
    PrintCardClient(client, found);
    if (found)
    {
        cout << "\n Are you sure to update the information of this client ? (y/n) : ";
        cin.ignore();
        cin >> ans;
    }
    if (tolower(ans) == 'y')
    {
        client.PinCode = MyLib_Number::ReadNumber("Pleas enter the new pin code here : ");
        client.Name = MyLib_String::ReadText("Pleas enter the new name here : ");
        client.Phone = MyLib_String::ReadText("Pleas enter the new phone number here : ");
        client.AcountBalance = MyLib_Number::ReadNumber("pleas enter the new account balance here : ");
        string updateline = ConvertClintDataToOneLine(client);
        vector<string> vEachClient;
        MyLib::LoadDataFromFileToVector("MyNewFile.txt", vEachClient);
        for (string &n : vEachClient)
        {
            if (n.substr(0, client.AccountNumber.length()) == updateline.substr(0, client.AccountNumber.length()))
            {
                n = updateline;
                break;
            }
        }
        MyLib::SaveDataFromVectorToFile("MyNewFile.txt", vEachClient);
        cout << "\n Update has been succesfully \n ";
    }
    PressEnterToExit();
}
void PrintMainScreenTable()
{
    cout << "\n\t\t===============================================\n";
    cout << "\t\t\t The main list of Bank Aplication ";
    cout << "\n\t\t===============================================\n";
    cout << "\t\t\t [1] Show the list of clients ";
    cout << "\n\t\t\t [2] Add client  ";
    cout << "\n\t\t\t [3] Delet client   ";
    cout << "\n\t\t\t [4] Update client information   ";
    cout << "\n\t\t\t [5] Find client  ";
    cout << "\n\t\t\t [6] Transactions  ";
    cout << "\n\t\t\t [7] Manage Users  ";
    cout << "\n\t\t\t [8] LogOut  ";
    cout << "\n\t\t===============================================\n";
}
void FindClient()
{
    system("cls");
    cout << "\n\t===============================================\n";
    cout << "\t\t   Find client screen ";
    cout << "\n\t===============================================\n";
    stClintData client;
    bool find = SearchAboutClientByAccountNumber(client);
    PrintCardClient(client, find);
    PressEnterToExit();
}
void PrintTheMainScreenOfTransactions()
{
    cout << "\n\t===============================================\n";
    cout << "\t\t   Transactions screen  ";
    cout << "\n\t===============================================\n";
    cout << "\t [1] Deposite ";
    cout << "\n\t [2] WithDraw  ";
    cout << "\n\t [3] Total Balances   ";
    cout << "\n\t [4] Main Manue   ";
    cout << "\n\t===============================================\n";
}
void Deposit()
{
    system("cls");
    cout << "\n\t===============================================\n";
    cout << "\t\t   Desposite screen  ";
    cout << "\n\t===============================================\n";
    stClintData client;
    char ans = 'n';
    bool found = SearchAboutClientByAccountNumber(client);
    PrintCardClient(client, found);
    if (found)
    {
        client.AcountBalance += MyLib_Number::ReadNumber("pleas enter the amount of deposite here : ");
        cout << "\n Are you sure to update the information of this client ? ( y or n) : ";
        cin.ignore();
        cin >> ans;
        if (ans == 'y' || ans == 'Y')
        {
            string updateline = ConvertClintDataToOneLine(client);
            vector<string> vEachClient;
            MyLib::LoadDataFromFileToVector("MyNewFile.txt", vEachClient);
            for (string &n : vEachClient)
            {
                if (n.substr(0, client.AccountNumber.length()) == updateline.substr(0, client.AccountNumber.length()))
                {
                    n = updateline;
                    break;
                }
            }
            MyLib::SaveDataFromVectorToFile("MyNewFile.txt", vEachClient);
            cout << "\n The Deposite has been succesfully \n ";
        }
    }
    PressEnterToExit();
}
void WithDraw1()
{
    system("cls");
    cout << "\n\t===============================================\n";
    cout << "\t\t   With Draw screen  ";
    cout << "\n\t===============================================\n";
    stClintData client;
    char ans = 'n';
    bool found = SearchAboutClientByAccountNumber(client);
    PrintCardClient(client, found);
    if (found)
    {
        int withdraw = MyLib_Number::ReadNumber("pleas enter the amount of with draw here : ");
        while (withdraw > client.AcountBalance)
        {
            cout << "\n Sorry but this with draw is greater than your account balance ! \n";
            withdraw = MyLib_Number::ReadNumber("pleas enter the amount of with draw agin here : ");
        }
        client.AcountBalance -= withdraw;
    }
    cout << "\n Are you sure to update the information of this client ? ( y or n) : ";
    cin.ignore();
    cin >> ans;
    if (ans == 'y' || ans == 'Y')
    {
        string updateline = ConvertClintDataToOneLine(client);
        vector<string> vEachClient;
        MyLib::LoadDataFromFileToVector("MyNewFile.txt", vEachClient);
        for (string &n : vEachClient)
        {
            if (n.substr(0, client.AccountNumber.length()) == updateline.substr(0, client.AccountNumber.length()))
            {
                n = updateline;
                break;
            }
        }
        MyLib::SaveDataFromVectorToFile("MyNewFile.txt", vEachClient);
        cout << "\n The Deposite has been succesfully \n ";
    }
    PressEnterToExit();
}
void TotalBalances1()
{
    system("cls");
    stClintData client;
    vector<string> vEachLineOfClient;
    long double sum = 0;
    MyLib::LoadDataFromFileToVector("MyNewFile.txt", vEachLineOfClient);
    int NumberOfClients = vEachLineOfClient.size();
    PrintTitelOfTable(NumberOfClients);
    for (string &PersonData : vEachLineOfClient)
    {
        client = SplitFromLineToClintStructure(PersonData);
        sum += client.AcountBalance;
        PrintClintData(client);
    }
    cout << "\n\t\t The total balance ====>  (" << sum << ") $ \n";
    PressEnterToExit();
}
void ShowTransactionsMenu()
{
    enum enmTransactions
    {
        Deposite = 1,
        WithDraw,
        TotalBalances,
        MainManue
    };
    short ans = 0;
    while (ans != 4)
    {
        system("cls");
        PrintTheMainScreenOfTransactions();
        cout << "\n Please enter your choice here [1:4] : ";
        cin >> ans;
        switch (ans)
        {
        case enmTransactions::Deposite:
            Deposit();
            break;
        case enmTransactions::WithDraw:
            WithDraw1();
            break;
        case enmTransactions::TotalBalances:
            TotalBalances1();
            break;
        case enmTransactions::MainManue:
            PressEnterToExit();
            break;
        default:
            break;
        }
    }
}
void MainScreenOfBankApp(stUser &User)
{
    enum enChoices
    {
        ShowTheClientsData = 1,
        AddClient,
        Delet,
        Update,
        Find,
        enTransactions,
        enManageUsers,
        LogOut
    };
    short ans = 0;
    while (ans != 8)
    {
        system("cls");
        PrintMainScreenTable();
        cout << "\n Pleas enter your choise here [1:8] : ";
        cin >> ans;
        switch (ans)
        {
        case enChoices::AddClient:
            if (CheckUserPermissions(User, enPermissions::AddClients))
            {
                AddClints();
            }
            else
            {
                PrintAccessDenied();
            }
            break;
        case enChoices::ShowTheClientsData:
            if (CheckUserPermissions(User, enPermissions::ShowClients))
            {
                ShowClientsData();
                system("pause");
            }
            else
            {
                PrintAccessDenied();
            }
            break;
        case enChoices::Delet:
            if (CheckUserPermissions(User, enPermissions::DeleteClients))
            {
                DeletOneClient();
            }
            else
            {
                PrintAccessDenied();
            }
            break;
        case enChoices::Update:
            if (CheckUserPermissions(User, enPermissions::UpdateClients))
            {
                UpdateClientInformationByAccountNumber();
            }
            else
            {
                PrintAccessDenied();
            }
            break;
        case enChoices::Find:
            if (CheckUserPermissions(User, enPermissions::FindClients))
            {
                FindClient();
            }
            else
            {
                PrintAccessDenied();
            }
            break;
        case enChoices::enTransactions:
            if (CheckUserPermissions(User, enPermissions::Transactions))
            {
                ShowTransactionsMenu();
            }
            else
            {
                PrintAccessDenied();
            }
            break;
        case enChoices::enManageUsers:
            if (CheckUserPermissions(User, enPermissions::enmManageUsers))
            {
                ManageUsers(User);
            }
            else
            {
                PrintAccessDenied();
            }
            break;
        case enChoices::LogOut:
            LoginSystemBankScreen();
            break;
        default:
            break;
        }
    }
}
void PrintTitelOfLoginScreen()
{
    cout << "\n===============================================\n";
    cout << "\t Login Bank System Screen  ";
    cout << "\n===============================================\n";
}
stUser ReadUser(bool ReadUsernameOnly = false)
{
    stUser User;
    if (ReadUsernameOnly == true)
    {
        User.UserName = MyLib_String::ReadText("Please enter the Username here : ");
        return User;
    }
    User.UserName = MyLib_String::ReadText("Please enter the Username here : ");
    User.Password = MyLib_String::ReadText("Please enter the Password here : ");
    return User;
}
stUser ConvertLineToUserStructure(string RecordLine, string delim = "#//#")
{
    stUser User;
    vector<string> vline;
    int pos = 0;
    string Data = "";
    while ((pos = RecordLine.find(delim)) != std::string::npos)
    {
        Data = RecordLine.substr(0, pos);
        vline.push_back(Data);
        RecordLine.erase(0, pos + delim.length());
    }
    vline.push_back(RecordLine);
    if (vline.size() == 9)
    {
        User.UserName = vline[0];
        User.Password = vline[1];
        User.Permission.ShowListClients = stoi(vline[2]);
        User.Permission.AddNewClient = stoi(vline[3]);
        User.Permission.DeletClient = stoi(vline[4]);
        User.Permission.UpdateClients = stoi(vline[5]);
        User.Permission.FindClient = stoi(vline[6]);
        User.Permission.Transactions = stoi(vline[7]);
        User.Permission.ManageUsers = stoi(vline[8]);
    }
    return User;
}
bool CheckUserByPasswordAndUsername(stUser &User, bool CheckPassword = false, bool CheckUsername = true)
{
    stUser Users;
    vector<string> vEachUser;
    MyLib::LoadDataFromFileToVector("Users.txt", vEachUser);
    for (string &n : vEachUser)
    {
        Users = ConvertLineToUserStructure(n);
        if (CheckPassword && CheckUsername)
        {
            if (Users.UserName == User.UserName && Users.Password == User.Password)
            {
                User = Users;
                return true;
            }
        }
        else if (CheckUsername && !CheckPassword)
        {
            if (Users.UserName == User.UserName)
            {
                return true;
            }
        }
    }
    return false;
}
void LoginSystemBankScreen()
{
    stUser User;
    system("cls");
    PrintTitelOfLoginScreen();
    User = ReadUser();
    while (!CheckUserByPasswordAndUsername(User, true, true))
    {
        system("cls");
        PrintTitelOfLoginScreen();
        cout << "\n Invalid Password/Username ! , please try again .\n";
        User = ReadUser();
    }
    MainScreenOfBankApp(User);
}
void PrintTitelOfUsers(int NumberOfUsers)
{
    printf("\n\t\t\t\t Users list have (%d) User/s \t\t\t\t", NumberOfUsers);
    cout << "\n--------------------------------------------------------------------------------------------------------------\n";
    cout << "| " << left << setw(25) << "Username" << left << setw(14) << " | " << left << setw(14) << "Password"
         << left << setw(14) << " | " << left << setw(40) << "Permission" << left << setw(27) << "|" << endl;
    cout << "========================================================" << "|" << "Show|Add|Delet|Update|Find|Transactions|Manage Users|";
    cout << "\n--------------------------------------------------------------------------------------------------------------\n";
}
void PrintUsersData(stUser User)
{
    cout << "|" << left << setw(27) << User.UserName;
    cout << "|" << left << setw(27) << User.Password;
    cout << "|" << left << setw(4) << User.Permission.ShowListClients;
    cout << "|" << left << setw(3) << User.Permission.AddNewClient;
    cout << "|" << left << setw(5) << User.Permission.DeletClient;
    cout << "|" << left << setw(6) << User.Permission.UpdateClients;
    cout << "|" << left << setw(4) << User.Permission.FindClient;
    cout << "|" << left << setw(12) << User.Permission.Transactions;
    cout << "|" << left << setw(12) << User.Permission.ManageUsers << "|" << endl;
}
void ListUsersData()
{
    vector<string> vEachUser;
    stUser Users;
    system("cls");
    MyLib::LoadDataFromFileToVector("Users.txt", vEachUser);
    PrintTitelOfUsers(vEachUser.size());
    for (string &n : vEachUser)
    {
        Users = ConvertLineToUserStructure(n);
        PrintUsersData(Users);
    }
    cout << "--------------------------------------------------------------------------------------------------------------" << endl;
}
void PrintTitelOfAddNewUsers()
{
    cout << "\n\t\t===============================================\n";
    cout << "\t\t\t Adding New User Screen ";
    cout << "\n\t\t===============================================\n";
}
void AddNewUsers()
{
    stUser NewUser;
    system("cls");
    PrintTitelOfAddNewUsers();
    NewUser = ReadUser();
    while (CheckUserByPasswordAndUsername(NewUser, false, true))
    {
        system("cls");
        PrintTitelOfAddNewUsers();
        cout << "\n Invalid ! , this Username is used already , Please enter another Username : \n";
        NewUser = ReadUser();
    }
    string ans = MyLib_String::ReadWord("\nDo you want to give full access ? (yes/no) : ");
    if (MyLib_String::ConvertAllLatterToLower(ans) == "yes")
    {
        NewUser.Permission.AddNewClient = true;
        NewUser.Permission.DeletClient = true;
        NewUser.Permission.FindClient = true;
        NewUser.Permission.ShowListClients = true;
        NewUser.Permission.UpdateClients = true;
        NewUser.Permission.Transactions = true;
        NewUser.Permission.ManageUsers = true;
    }
    else
    {
        cout << "\nDo you want to give access to : \n";
        ans = MyLib_String::ReadText("Show Clients list ? (yes/no) : ");
        if (MyLib_String::ConvertAllLatterToLower(ans) == "yes")
        {
            NewUser.Permission.ShowListClients = true;
        }
        ans = MyLib_String::ReadText("Add new Clients ? (yes/no) : ");
        if (MyLib_String::ConvertAllLatterToLower(ans) == "yes")
        {
            NewUser.Permission.AddNewClient = true;
        }
        ans = MyLib_String::ReadText("Delet Clients ? (yes/no) : ");
        if (MyLib_String::ConvertAllLatterToLower(ans) == "yes")
        {
            NewUser.Permission.DeletClient = true;
        }
        ans = MyLib_String::ReadText("Update Clients ? (yes/no) : ");
        if (MyLib_String::ConvertAllLatterToLower(ans) == "yes")
        {
            NewUser.Permission.UpdateClients = true;
        }
        ans = MyLib_String::ReadText("Find Clients ? (yes/no) : ");
        if (MyLib_String::ConvertAllLatterToLower(ans) == "yes")
        {
            NewUser.Permission.FindClient = true;
        }
        ans = MyLib_String::ReadText("Transactions ? (yes/no) : ");
        if (MyLib_String::ConvertAllLatterToLower(ans) == "yes")
        {
            NewUser.Permission.Transactions = true;
        }
        ans = MyLib_String::ReadText("Manage Users ? (yes/no) : ");
        if (MyLib_String::ConvertAllLatterToLower(ans) == "yes")
        {
            NewUser.Permission.ManageUsers = true;
        }
    }
    vector<string> vUserData;
    MyLib::LoadDataFromFileToVector("Users.txt", vUserData);
    vUserData.push_back(ConvertUserDataToOneLine(NewUser));
    MyLib::SaveDataFromVectorToFile("Users.txt", vUserData);
    cout << "\n The New User added successfully !(:\n\a";
    ans = MyLib_String::ReadText("Do you want to add more users ? (yes / no) : ");
    if (MyLib_String::ConvertAllLatterToLower(ans) == "yes")
    {
        AddNewUsers();
    }
    else
    {
        PressEnterToExit();
    }
}
void PrintTitelOfDeletUsers()
{
    cout << "\n\t\t===============================================\n";
    cout << "\t\t\t Removing User Screen ";
    cout << "\n\t\t===============================================\n";
}
void PrintUserCardInformation(stUser User)
{
    cout << "\n|||||||||||||||||||||||||||||||||||||||||||||||||||||||\n";
    cout << "Username                         : " << User.UserName;
    cout << "\nPassword                         : " << User.Password;
    cout << "\nPermission (Add new client)      : " << User.Permission.AddNewClient;
    cout << "\nPermission (Delet Client)        : " << User.Permission.DeletClient;
    cout << "\nPermission (Find Client)         : " << User.Permission.FindClient;
    cout << "\nPermission (Show list of client) : " << User.Permission.ShowListClients;
    cout << "\nPermission (Update Client)       : " << User.Permission.UpdateClients;
    cout << "\nPermission (Transactions)        : " << User.Permission.Transactions;
    cout << "\nPermission (Manage Users)        : " << User.Permission.ManageUsers;
    cout << "\n|||||||||||||||||||||||||||||||||||||||||||||||||||||||\n";
}
void DeletOneUser(stUser UserToDelet)
{
    string LineToDelet = ConvertUserDataToOneLine(UserToDelet);
    DeletOneSpecificLineFromFile(LineToDelet, "Users.txt");
}
void DeletUsers()
{
    system("cls");
    PrintTitelOfDeletUsers();
    stUser UserToDelet;
    UserToDelet = ReadUser(true);
    while (UserToDelet.UserName == "Admin")
    {
        system("cls");
        PrintTitelOfDeletUsers();
        cout << "\n Invalid ! ,You can not delete the Admin user , Please enter another Username : \n";
        UserToDelet = ReadUser(true);
    }
    while (!CheckUserByPasswordAndUsername(UserToDelet, false, true))
    {
        system("cls");
        PrintTitelOfDeletUsers();
        cout << "\n Invalid ! , this Username is not found , Please enter the right Username : \n";
        UserToDelet = ReadUser(true);
    }
    vector<string> vUsers;
    MyLib::LoadDataFromFileToVector("Users.txt", vUsers);
    for (string &n : vUsers)
    {
        if (ConvertLineToUserStructure(n).UserName == UserToDelet.UserName)
        {
            UserToDelet = ConvertLineToUserStructure(n);
            break;
        }
    }
    PrintUserCardInformation(UserToDelet);
    string ans = MyLib_String::ReadWord("\nAre you sure to delet this user ? (yes/no) : ");
    if (MyLib_String::ConvertAllLatterToLower(ans) == "yes")
    {
        DeletOneUser(UserToDelet);
        cout << "\n The User is deleted successfully !(: \n\a";
    }
    ans = MyLib_String::ReadWord("\n Do you want to delete another Users ? (yes/no) : ");
    if (MyLib_String::ConvertAllLatterToLower(ans) == "yes")
    {
        DeletUsers();
    }
    else
    {
        PressEnterToExit();
    }
}
void PrintTitelOfFindUser()
{
    cout << "\n\t\t===============================================\n";
    cout << "\t\t\t Find User Screen ";
    cout << "\n\t\t===============================================\n";
}
void FindUsersFunction()
{
    stUser FindUser;
    system("cls");
    PrintTitelOfFindUser();
    FindUser = ReadUser(true);
    string ans;
    if (!CheckUserByPasswordAndUsername(FindUser, false, true))
    {
        cout << "\n Sorry this user is not found ! \n";
    }
    else
    {
        vector<string> vUsers;
        MyLib::LoadDataFromFileToVector("Users.txt", vUsers);
        for (string &n : vUsers)
        {
            if (ConvertLineToUserStructure(n).UserName == FindUser.UserName)
            {
                FindUser = ConvertLineToUserStructure(n);
                break;
            }
        }
        PrintUserCardInformation(FindUser);
    }
    ans = MyLib_String::ReadText("Do you want to find more user ? (yes/no) : ");
    if (MyLib_String::ConvertAllLatterToLower(ans) == "yes")
    {
        FindUsersFunction();
    }
    else
    {
        PressEnterToExit();
    }
}
void PrintTitelOfUpdateUser()
{

    cout << "\n\t\t===============================================\n";
    cout << "\t\t\t Updating User Screen ";
    cout << "\n\t\t===============================================\n";
}
void UpdateOneUser(stUser UserToUpdate)
{
    UserToUpdate.Permission = {false, false, false, false, false, false, false};
    UserToUpdate.Password = MyLib_String::ReadText("Enter the new password");
    string ans = MyLib_String::ReadWord("\nDo you want to give full access ? (yes/no) : ");
    if (MyLib_String::ConvertAllLatterToLower(ans) == "yes")
    {
        UserToUpdate.Permission.AddNewClient = true;
        UserToUpdate.Permission.DeletClient = true;
        UserToUpdate.Permission.FindClient = true;
        UserToUpdate.Permission.ShowListClients = true;
        UserToUpdate.Permission.UpdateClients = true;
        UserToUpdate.Permission.Transactions = true;
        UserToUpdate.Permission.ManageUsers = true;
    }
    else
    {
        cout << "\nDo you want to give access to : \n";
        ans = MyLib_String::ReadText("Show Clients list ? (yes/no) : ");
        if (MyLib_String::ConvertAllLatterToLower(ans) == "yes")
        {
            UserToUpdate.Permission.ShowListClients = true;
        }
        ans = MyLib_String::ReadText("Add new Clients ? (yes/no) : ");
        if (MyLib_String::ConvertAllLatterToLower(ans) == "yes")
        {
            UserToUpdate.Permission.AddNewClient = true;
        }
        ans = MyLib_String::ReadText("Delet Clients ? (yes/no) : ");
        if (MyLib_String::ConvertAllLatterToLower(ans) == "yes")
        {
            UserToUpdate.Permission.DeletClient = true;
        }
        ans = MyLib_String::ReadText("Update Clients ? (yes/no) : ");
        if (MyLib_String::ConvertAllLatterToLower(ans) == "yes")
        {
            UserToUpdate.Permission.UpdateClients = true;
        }
        ans = MyLib_String::ReadText("Find Clients ? (yes/no) : ");
        if (MyLib_String::ConvertAllLatterToLower(ans) == "yes")
        {
            UserToUpdate.Permission.FindClient = true;
        }
        ans = MyLib_String::ReadText("Transactions ? (yes/no) : ");
        if (MyLib_String::ConvertAllLatterToLower(ans) == "yes")
        {
            UserToUpdate.Permission.Transactions = true;
        }
        ans = MyLib_String::ReadText("Manage Users ? (yes/no) : ");
        if (MyLib_String::ConvertAllLatterToLower(ans) == "yes")
        {
            UserToUpdate.Permission.ManageUsers = true;
        }
    }
    vector<string> vUserData;
    MyLib::LoadDataFromFileToVector("Users.txt", vUserData);
    for (string &n : vUserData)
    {
        if (ConvertLineToUserStructure(n).UserName == UserToUpdate.UserName)
        {
            n = ConvertUserDataToOneLine(UserToUpdate);
            break;
        }
    }
    MyLib::SaveDataFromVectorToFile("Users.txt", vUserData);
    cout << "\n The User Updated successfully !(:\n\a";
}
void UpdateUsersFunction()
{
    stUser UserToUpdate;
    system("cls");
    PrintTitelOfUpdateUser();
    UserToUpdate = ReadUser(true);
    string ans;
    while (UserToUpdate.UserName == "Admin")
    {
        system("cls");
        PrintTitelOfUpdateUser();
        cout << "\n Invalid ! ,You can not Update the Admin user , Please enter another Username : \n";
        UserToUpdate = ReadUser(true);
    }
    while (!CheckUserByPasswordAndUsername(UserToUpdate, false, true))
    {
        cout << "\n Sorry this user is not found , Please enter the right user ! \n";
        UserToUpdate = ReadUser(true);
    }
    vector<string> vUsers;
    MyLib::LoadDataFromFileToVector("Users.txt", vUsers);
    for (string &n : vUsers)
    {
        if (ConvertLineToUserStructure(n).UserName == UserToUpdate.UserName)
        {
            UserToUpdate = ConvertLineToUserStructure(n);
            break;
        }
    }
    PrintUserCardInformation(UserToUpdate);
    ans = MyLib_String::ReadText("Are you sure to update this user ? (yes/no) : ");
    if (MyLib_String::ConvertAllLatterToLower(ans) == "yes")
    {
        UpdateOneUser(UserToUpdate);
    }
    ans = MyLib_String::ReadText("Do you want to Update more users ? (yes / no) : ");
    if (MyLib_String::ConvertAllLatterToLower(ans) == "yes")
    {
        UpdateUsersFunction();
    }
    else
    {
        PressEnterToExit();
    }
}
void PrintManageScreen()
{
    cout << "\n\t\t===============================================\n";
    cout << "\t\t\t The main list of Manage Screen ";
    cout << "\n\t\t===============================================\n";
    cout << "\t\t\t [1] Show the list of Users ";
    cout << "\n\t\t\t [2] Add Users  ";
    cout << "\n\t\t\t [3] Delet Users   ";
    cout << "\n\t\t\t [4] Update Users information   ";
    cout << "\n\t\t\t [5] Find Users  ";
    cout << "\n\t\t\t [6] Back to main menu  ";
    cout << "\n\t\t===============================================\n";
}
void ManageUsers(stUser &User)
{
    enum enChoices
    {
        ShowUsers = 1,
        AddUsers,
        DeleteUsers,
        UpdateUsers,
        FindUsers,
        MainMenu
    };
    short ans = 0;
    while (ans != 6)
    {
        system("cls");
        PrintManageScreen();
        cout << "\n Pleas enter your choise here [1:6] : ";
        cin >> ans;
        switch (ans)
        {
        case enChoices::AddUsers:
            AddNewUsers();
            break;
        case enChoices::ShowUsers:
            ListUsersData();
            system("pause");
            break;
        case enChoices::DeleteUsers:
            DeletUsers();
            break;
        case enChoices::UpdateUsers:
            UpdateUsersFunction();
            break;
        case enChoices::FindUsers:
            FindUsersFunction();
            break;
        case enChoices::MainMenu:
            MainScreenOfBankApp(User);
            break;
        default:
            break;
        }
    }
}
void ShowATMSystem();
void PrintLoginATMScreen()
{
    cout << "\n===============================================\n";
    cout << "\t Login ATM System Screen  ";
    cout << "\n===============================================\n";
}
void ReadClientAndCheck()
{
    stClintData Client;
    Client.AccountNumber = MyLib_String::ReadWord("\nPlease enter the Acount number here : ");
    Client.PinCode = MyLib_Number::ReadNumber("\n Please enter the Acount Pin code here : ");
    while (!CheckIfThisAccountNumberFoundOrNot(Client, true))
    {
        system("cls");
        PrintLoginATMScreen();
        cout << "\n ( Sorry! ) This account number is not found  ! \n ";
        Client.AccountNumber = MyLib_String::ReadWord("\nPlease enter the Acount number here : ");
        Client.PinCode = MyLib_Number::ReadNumber("\n Please enter the Acount Pin code here : ");
    }
}
void PrintATMMenuScreen(stClintData &CurrentClient)
{
    cout << "\n\t==================Wellcome=====================\n";
    cout << "\tName : " << CurrentClient.Name;
    cout << "\n\t===============================================\n";
    cout << "\t\t   ATM Menu screen  ";
    cout << "\n\t===============================================\n";
    cout << "\t [1] Queic WithDraw ";
    cout << "\n\t [2] Normal WithDraw  ";
    cout << "\n\t [3] Deposit   ";
    cout << "\n\t [4] Total Balances   ";
    cout << "\n\t [5] Take out the card   ";
    cout << "\n\t===============================================\n";
}
void PrintQuiqWithDrawScreen()
{
    cout << "\n\t===============================================\n";
    cout << "\t\t   Quiq With Draw screen  ";
    cout << "\n\t===============================================\n";
    cout << "\t [1] 50                [5] 500 ";
    cout << "\n\t [2] 100               [6] 1000";
    cout << "\n\t [3] 200               [7] 2000";
    cout << "\n\t [4] 300               [8] Exit";
    cout << "\n\t===============================================\n";
}
void WithDraw(int WithDrawAmount)
{
    if (CurrentClient.AcountBalance >= WithDrawAmount)
    {
        CurrentClient.AcountBalance -= WithDrawAmount;
    }
    else
    {
        printf("\n\a Sorry, but your account is not enough to withdraw this amount.!\n");
    }
    cout << "\n Your Balance is : " << CurrentClient.AcountBalance << "EGP \n";
    system("pause");
}
void QuiqWithDraw()
{
    enum enQuiqWithDraw
    {
        Fifty = 1,
        OneHundred,
        TwoHundred,
        ThreeHundred,
        FiveHundred,
        OneThousand,
        TwoThaousand,
        Exit
    };
    short ans = 0;
    while (ans != 8)
    {
        system("cls");
        PrintQuiqWithDrawScreen();
        cout << "\n Please enter your choice here [1:8] : ";
        cin >> ans;
        switch (ans)
        {
        case enQuiqWithDraw::Fifty:
            WithDraw(50);
            break;
        case enQuiqWithDraw::OneHundred:
            WithDraw(100);
            break;
        case enQuiqWithDraw::TwoHundred:
            WithDraw(200);
            break;
        case enQuiqWithDraw::ThreeHundred:
            WithDraw(300);
            break;
        case enQuiqWithDraw::FiveHundred:
            WithDraw(500);
            break;
        case enQuiqWithDraw::OneThousand:
            WithDraw(1000);
            break;
        case enQuiqWithDraw::TwoThaousand:
            WithDraw(2000);
            break;
        case enQuiqWithDraw::Exit:
            ShowATMSystem();
        default:
            break;
        }
    }
}
void PrintNormalWithDrawScreen()
{
    cout << "\n\t===============================================\n";
    cout << "\t\t   Quiq With Draw screen  ";
    cout << "\n\t===============================================\n";
}
void NormalWithDraw()
{
    system("cls");
    PrintNormalWithDrawScreen();
    int WDAmount = MyLib_Number::ReadNumber("\nPlease enter a number that is a multiple of five : ");
    while (WDAmount % 5 != 0)
    {
        cout << "\n\a Sorry this number is not a multiple of five !!";
        WDAmount = MyLib_Number::ReadNumber("\nPlease enter a number that is a multiple of five : ");
    }
    WithDraw(WDAmount);
    string ans = MyLib_String::ReadText("\n Do you want to withdraw another amount ? (yes/no) : ");
    if (MyLib_String::ConvertAllLatterToLower(ans) == "yes")
    {
        NormalWithDraw();
    }
    system("pause");
}
void PrintDepositeScreen()
{
    cout << "\n\t===============================================\n";
    cout << "\t\t   Deposit screen  ";
    cout << "\n\t===============================================\n";
}
void ATMDeposite()
{
    system("cls");
    PrintDepositeScreen();
    int DepAmount = MyLib_Number::ReadNumber("\nPlease enter a number that is a multiple of five : ");
    while ((DepAmount % 5 != 0) || (DepAmount < 0))
    {
        cout << "\n\a Sorry this number is not a multiple of five !!";
        DepAmount = MyLib_Number::ReadNumber("\nPlease enter a number that is a multiple of five : ");
    }
    WithDraw(-DepAmount);
    string ans = MyLib_String::ReadText("\n Do you want to deposit another amount ? (yes/no) : ");
    if (MyLib_String::ConvertAllLatterToLower(ans) == "yes")
    {
        ATMDeposite();
    }
    system("pause");
}
void PrintShowBalanceScreen()
{
    cout << "\n\t===============================================\n";
    cout << "\t\t   Show Balance screen  ";
    cout << "\n\t===============================================\n";
}
void ShowBalance()
{
    system("cls");
    PrintShowBalanceScreen();
    cout << "\nYour Total Balance is : " << CurrentClient.AcountBalance << " EGP\n";
    system("pause");
}
void LoginATM();
void SavingClientDataBeforeLogOut()
{
    string updateline = ConvertClintDataToOneLine(CurrentClient);
    vector<string> vEachClient;
    MyLib::LoadDataFromFileToVector("MyNewFile.txt", vEachClient);
    for (string &n : vEachClient)
    {
        if (n.find(CurrentClient.AccountNumber + "#//#") == 0)
        {
            n = updateline;
            break;
        }
    }
    MyLib::SaveDataFromVectorToFile("MyNewFile.txt", vEachClient);
}
void ShowATMSystem()
{
    enum enTransactions
    {
        quiqWithDraw = 1,
        normalWithDraw,
        Deposit,
        TotalBalances,
        TakeOutCard
    };
    short ans = 0;
    while (ans != 5)
    {
        system("cls");
        PrintATMMenuScreen(CurrentClient);
        cout << "\n Please enter your choice here [1:5] : ";
        cin >> ans;
        switch (ans)
        {
        case enTransactions::quiqWithDraw:
            QuiqWithDraw();
            break;
        case enTransactions::normalWithDraw:
            NormalWithDraw();
            break;
        case enTransactions::Deposit:
            ATMDeposite();
            break;
        case enTransactions::TotalBalances:
            ShowBalance();
            break;
        case enTransactions::TakeOutCard:
            cout << "\nThanx for using our ATM , Please take your card !\n\a";
            ShowLoadingBar(7);
            SavingClientDataBeforeLogOut();
            LoginATM();
        default:
            break;
        }
    }
}
void LoginATM()
{
    system("cls");
    PrintLoginATMScreen();
    ReadClientAndCheck();
    ShowLoadingBar(5);
    PrintATMMenuScreen(CurrentClient);
    ShowATMSystem();
}
int main()
{
    // LoginSystemBankScreen();
    // LoginATM();
    return 0;
}
