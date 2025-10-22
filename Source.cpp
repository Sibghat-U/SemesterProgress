#include <iostream>
#include <string>
#include <fstream>
using namespace std;

template<typename T>
void  inputValidation(T& value) {
    while (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid Input! Please enter a correct input: ";
        cin >> value;
    }
}

class Players {
private:
    string name;
    int amount;
    int id;
public:
    Players() {
        name = "x";
        amount = 1500;
        id = 0;
    }

    void setName(string nam) {
        name = nam;
    }
    void setStartingAmount(int Amount) {
        amount = Amount;
    }
    void setId(int Id) {
        id = Id;
    }
    int getAmount() const { return amount; }
    string getName() const { return name; }
    int getId() const { return id; }

    void addAmount(int n) { amount += n; }
    void minusAmount(int n) { amount -= n; }
    void displayAmount() const {
        cout << " Remaining Amount-----> " << amount << endl;
    }
    
    void giveRent(Players players[], int n,int currentPlayer) {
        int player, Amount;
        cout << "Enter the amount of rent to give: "; cin >> Amount;
        inputValidation(Amount);
        minusAmount(Amount);
        cout << "Choose player -->  "; 
        for (int i = 0; i < n; i++)
        {
            if (i==currentPlayer) { continue; }
            else cout<< players[i].getId() << ") " << players[i].getName()<<" ";
        }
        cout << " : "; cin >> player;
        inputValidation(player);
        players[player - 1].addAmount(Amount);

    }

    void move(Players players[], int n,int currentPlayer) {
        for (int j = 1; j < 3; j++)
        {
            cout << "1) Press A to Add amount or Press M to Minus amount!" << endl;
            cout << "2) Press R to Give Rent!" << endl;
            cout << "3) Press N to do nothing!" << endl;

            char choice;
            cout << "Choice: ";
            cin >> choice;
            inputValidation(choice);

            int Amount;
            bool mistake = false;
            do {
                if (choice == 'a') {
                    cout << "Enter Amount: "; cin >> Amount;
                    addAmount(Amount);
                    inputValidation(Amount);

                    displayAmount();
                    mistake = false;
                }
                else if (choice == 'm') {
                    cout << "Enter Amount: "; cin >> Amount;
                    inputValidation(Amount);
                    minusAmount(Amount);
                    displayAmount();
                    mistake = false;
                }
                else if (choice == 'r') {
                    giveRent(players,n,currentPlayer);
                    displayAmount();
                    mistake = false;
                }
                else if (choice == 'n') {
                    displayAmount();
                    mistake = false;
                }
                else {
                    cout << "Invalid Choice! Choose A, M, R or N: "; cin >> choice;
                    mistake = true;
                }

            } while (mistake);
        }
    }


};

void displayTable(const Players player[], int n) {
    cout << "\n+----------+----------+" << endl;
    cout << "| Player   | Balance  |" << endl;
    cout << "+----------+----------+" << endl;
    for (int i = 0; i < n; i++)
    {
        cout << "| " << player[i].getId() << ") " << player[i].getName() << "\t | " << player[i].getAmount() << "\t   |" << endl;
    }
    cout << "+----------+----------+" << endl;
}
int LastIndex() {
    ifstream read("Monopoly Data.txt");
    if (!read.is_open()) {
        cerr << "Error: Could not open file.\n";
        return -1;
    }

    string fileLine;
    int lastIndex = 0;
    while (getline(read, fileLine)) {
        size_t pos = fileLine.find(")");
        if (pos != string::npos) {
            string numberPart = fileLine.substr(0, pos);
             
                int index = stoi(numberPart);
                if (index > lastIndex) {
                    lastIndex = index;
                }
            
        }
    }

    return lastIndex;
}
void gameHistory(string winner,int Round, int Amount) {
    char choice;
     int index;  
    ofstream write("Monopoly Data.txt", ios::app);

    if (!write) {
        cout << "File not found!" << endl;
        return;
    }
    index = LastIndex();
    write << ++index << ") "<< winner << " has won with " << Amount << " at round " << Round << endl;
    write.close();
    cout << "Do you want to check game history? (y/n): ";
    cin >> choice;

    if (choice == 'y' || choice == 'Y') {
        ifstream read("Monopoly Data.txt");
        if (!read) {
            cout << "Failed to open history file!" << endl;
            return;
        }

        string fileLine;
        cout << "\nPrevious Games:\n";
        while (getline(read, fileLine)) {
            cout << fileLine << endl;
        }
        read.close();
    }
    
}


int main() {
    system("color e3");
    cout << "\n========================================== Welcome to Monopoly Bank ================================" << endl;

    int playerCount, startingAmount;
    string playerName;

    cout << "Enter the number of Players: "; cin >> playerCount;
    inputValidation(playerCount);
    Players* players = new Players[playerCount];
    startingAmount = 1500;

    for (int i = 0; i < playerCount; i++) {
        players[i].setStartingAmount(startingAmount);
    }
    for (int i = 0; i < playerCount; i++) {
        players[i].setId(i + 1);
    }
    cin.ignore();
    for (int i = 0; i < playerCount; i++) {
        cout << "Enter the name of player " << i + 1 << ": "; getline(cin, playerName);
        players[i].setName(playerName);
    }
    bool state = true;
    int gameRound = 1;
    // main loop
    while (state) {
        cout << "\n======================== Round " << gameRound << " ========================" << endl;
        displayTable(players, playerCount);

        for (int i = 0; i < playerCount; i++)
        {
            if (players[i].getAmount() <= 0) { continue; }
            else
            {
                cout << "\n---------------------------------------------------------" << endl;
                cout << "Player " << players[i].getId() << "): " << players[i].getName() << "'s turn.\n" << endl;
                players[i].move(players, playerCount,i);
            }
        }

        int bankruptCount = 0;
        for (int i = 0; i < playerCount; i++)
        {
            if (players[i].getAmount() <= 0) {
                bankruptCount++;
            }

        }
        if (bankruptCount >= playerCount - 1) { //, player names in rent, random card
            state = false;
        }
        gameRound++;
    }
    string winner; int wRound, wAmount;
    for (int i = 0; i < playerCount; i++)
    {
        if (players[i].getAmount() > 0) {
            cout << players[i].getName() << " has won with " << players[i].getAmount() << " at round " << gameRound - 1 << endl;
             winner = players[i].getName();
             wRound = gameRound - 1;
             wAmount = players[i].getAmount();
            break;
        }
    }
    gameHistory(winner, wRound, wAmount);
    cout << "Game Has Ended!\n";
    delete[] players;
    return 0;
}