#include <iostream>
#include <vector>
#include<string>
#include<cctype>
#include<fstream>
#include <iomanip>

using namespace std;

// user interface Main Menue block
enum enMainMenue{showClients = 1 , AddClient = 2 , DelClient = 3 , UpdateClient = 4, FindClient = 5 , Exit = 6};

void MainMenue()
{
    
    system("cls");
    cout << "__________________________________" << endl;
    cout << "__________________________________" << endl;
    cout << "Main Menue" << endl;
    cout << "__________________________________" << endl;
    cout << "__________________________________" << endl;

    cout << "[1] Show client List." << endl;
    cout << "[2] Add New Client." << endl;
    cout << "[3] Delete Client." << endl;
    cout << "[4] Update Client Info." << endl;
    cout << "[5] Find Client." << endl;
    cout << "[6] Exit." << endl;
    cout << "__________________________________" << endl;
    cout << "__________________________________" << endl;


}

enMainMenue UserSelection()
{
    
    short userInput;
    cout << "Choose What do you Want to do ?[1 to 6] ";
    cin >> userInput;
    cout << endl;

    while (userInput > 6 || userInput < 1) 
    {
        cout << "Invaild Input please Make Sure that the number is between [1 to 6] ";
        cin >> userInput;
    }
    ;
        
    if (userInput == 1)
    {
        return enMainMenue::showClients;
    }
    else if(userInput == 2)
    {
        return enMainMenue::AddClient;
    }
    else if (userInput == 3)
    {
        return enMainMenue::DelClient;
    }
    else if(userInput == 4)
    {
        return enMainMenue::UpdateClient;
    }
    else if(userInput == 5)
    {
        return enMainMenue::FindClient;
    }
    else if(userInput == 6)
    {
        return enMainMenue::Exit;
    }
}

// Add client to file and the creation of the file 

struct StClientData
{
    string stAccountNumber;
    string stPinCode;
    string stFullName;
    string stPhoneNumber;
    string AccountBalance;
};

string ConverRecordDataToLine(StClientData client , string delim)
{
    string stClintData = "";

    stClintData += client.stFullName + delim;
    stClintData += client.stPhoneNumber + delim;
    stClintData += client.stPinCode + delim;
    stClintData += client.stAccountNumber + delim;
    stClintData += client.AccountBalance;

    return stClintData;

}
    
void StoreLineDataToFile(string ClientLineData)
{
    ofstream file("Client.txt" , ios::out | ios::app);

    if (file.is_open())
    {
        file << ClientLineData << endl;
    }

}

bool AskToAddMoreClients()
{
    
    char addClients;

    cout << " \n do you want to add more clients ? (y/n) ";
    cin >> addClients;

    while (addClients != 'y' && addClients != 'n' && addClients != 'N' && addClients != 'Y')
    {
        cout << "Invaild Input Make Sure that your answer is (y/n) : ";
        cin >> addClients;
    }

    if (addClients == 'y' || addClients == toupper('y'))
    {
        return true;
    }
    else if(addClients == 'n' || addClients == toupper('n'))
    {
        return false;
    }
}

void GetMultipleClients()
{
    StClientData client;
    string Sclient = "";
    bool Add_more ;

    do
    {
        system("cls");

        cout << "enter your name : ";
        getline(cin >> ws, client.stFullName);

        cout << "enter your account number : ";
        getline(cin, client.stAccountNumber);

        cout << "enter your pin code : ";
        getline(cin, client.stPinCode);

        cout << "enter your phone number : ";
        getline(cin, client.stPhoneNumber);

        cout << "enter your account balance : ";
        cin >> client.AccountBalance;

        Sclient = ConverRecordDataToLine(client, "#//#");
        StoreLineDataToFile(Sclient);

        Add_more = AskToAddMoreClients();
        

    } while (Add_more == true);

    cout << "\n\nPress any key to go back to Main Menue...";
    system("pause>0");
    system("cls");

}

// End Of Add client.......20s 

// show clients from file convert the Data to a vector than printing that vector 

vector <string>  SplitString(string S1, string delim)
{
    short Pos = 0;
    string token;
    vector <string> StoreWord;


    while ((Pos = S1.find(delim)) != std::string::npos)
    {
        token = S1.substr(0, Pos);
        if (token != "")
        {
            StoreWord.push_back(token);
        }

        S1.erase(0, Pos + delim.length());
    }
    if (S1 != "")
    {
        StoreWord.push_back(S1);
    }



    return StoreWord;
}

StClientData ConvertLineDataToRecord(vector <string> VclintData)
{
    StClientData client;

    client.AccountBalance = VclintData[4];
    client.stPhoneNumber = VclintData[1];
    client.stFullName = VclintData[0];
    client.stPinCode = VclintData[2];
    client.stAccountNumber = VclintData[3];

    return client;

}

void Printvector(vector<string> tokens)
{
    

    for (int i = 0; i < tokens.size(); i++)
    {
        
        cout << "| " << left << setw(20) << tokens.at(i);
        
    }
    cout << "|" << endl;
    

}

void PrintClients()
{
    system("cls");

    ifstream file("Client.txt", ios::in);

    cout << "\n\t\t\t\tClient List\n";
    cout << "=================================================================================================\n";
    cout << "| " << left << setw(20) << "Full Name"
        << "| " << left << setw(20) << "Phone Number"
        << "| " << left << setw(20) << "PIN Code"
        << "| " << left << setw(20) << "Account Number"
        << "| " << left << setw(20) << "Balance" << "|\n";
    cout << "=================================================================================================\n";

    if (file.is_open())
    {
        string S1;
        short counter = 1;
        while (getline(file, S1))
        {
            vector<string> VclientData = SplitString(S1, "#//#");
           
            Printvector(VclientData);
            counter++;
            
        }

    }
    cout << "=================================================================================================\n";

    cout << "\n\nPress any key to go back to Main Menue...";
    system("pause>0");
    system("cls");
}

// End Of Show Clients.

//find Client by account number 

StClientData FindByAccountNumber(string AccountNumber)
{
    ifstream file("Client.txt", ios::in);
    StClientData Client;

    if (file.is_open())
    {
       
        string S1 = "";
        
        while (getline(file, S1))
        {
            vector<string> VclientData = SplitString(S1, "#//#");

            if (VclientData[3] == AccountNumber)
            {
                file.close();
                return ConvertLineDataToRecord(VclientData);
            }
            
        }
        file.close();
    }

    return Client;
}

void PrintOneClient(StClientData Client)
{
    cout << "Full Name: " << Client.stFullName << endl;
    cout << "Account Number: " << Client.stAccountNumber << endl;
    cout << "Account Balance: " << Client.AccountBalance << endl;
    cout << "Phone Number: " << Client.stPhoneNumber << endl;
    cout << "Pin Code: " << Client.stPinCode << endl;

    cout << "\n\nPress any key to go back to Main Menue...";
    system("pause>0");
    system("cls");


}

//Find Client by Account number end

//Del Client By Account number 

void DelClientOfFile(string Account_Number)
{

    ifstream file("Client.txt", ios::in);

    vector<string> vFileLines;

    StClientData Client;
    Client = FindByAccountNumber(Account_Number);
    string S2 = "";
    S2  = ConverRecordDataToLine(Client, "#//#");

    if (file.is_open()) 
    {
        string S1 = "";

        while (getline(file, S1))
        {
            vector<string> VclientData = SplitString(S1, "#//#");

            if (S1 != S2)
            {
                vFileLines.push_back(S1);

            }
        }
    }
    ofstream outFile("Client.txt", ios::out);

    if (outFile.is_open())
    {
        for (int i = 0; i < vFileLines.size(); i++)
        {
            outFile << vFileLines[i] << endl;
        }

        outFile.close();
        
    }
}

//end of Client Del

//Update Client

void FAddClient(string Account_Number)
{
    StClientData client;
    string Sclient;

    cout << "enter your name : ";
    getline(cin >> ws, client.stFullName);

    client.stAccountNumber = Account_Number;

    cout << "enter your pin code : ";
    getline(cin, client.stPinCode);

    cout << "enter your phone number : ";
    getline(cin, client.stPhoneNumber);

    cout << "enter your account balance : ";
    cin >> client.AccountBalance;

    Sclient = ConverRecordDataToLine(client, "#//#");
    StoreLineDataToFile(Sclient);
}

void FUpdateClient(string Account_Number)
{
    
    DelClientOfFile(Account_Number);
    FAddClient(Account_Number);

    cout << "\n Client Updated Successfully \n";

    

}

void UserAction(enMainMenue enUserSel)
{
    StClientData Client;
    
    if (enUserSel == enMainMenue::showClients)
    {
        PrintClients();
    }
    else if (enUserSel == enMainMenue::AddClient)
    {
        GetMultipleClients();
    }
    else if (enUserSel == enMainMenue::DelClient)
    {
        system("cls");

        string S1 = "";
        cout << "enter the account number you want to Delete : ";
        cin >> S1;

        DelClientOfFile(S1);

        cout << "\nClient Deleted Successfully!\n";
        cout << "\n\nPress any key to go back to Main Menue...";
        system("pause>0");

    }
    else if (enUserSel == enMainMenue::UpdateClient)
    {
        system("cls");

        string s3 = "";
        cout << "enter the account number you want to update : ";
        cin >> s3;
        FUpdateClient(s3);

        cout << "\n\nPress any key to go back to Main Menue...";
        system("pause>0");
    }
    else if (enUserSel == enMainMenue::FindClient)
    {
        system("cls");
        string S1 = "";
        cout << "enter the account number your looking for : ";
        cin >> S1;

        StClientData Client = FindByAccountNumber(S1);
        
        if (Client.stAccountNumber == "")
        {
            cout << "Error: Client not found!\n";
            cout << "\n\nPress any key to go back to Main Menue...";
            system("pause>0");
        }
        else
        {
            PrintOneClient(Client);
        }   
    }
}



int main()
{
    enMainMenue UserSel;
    do
    {
        MainMenue();
        UserSel = UserSelection();
        UserAction(UserSel);

    } while (UserSel != enMainMenue::Exit);

        
    

 }
    

