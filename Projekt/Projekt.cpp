#include <iostream>
#include <cstdlib>
#include <string>
#include <stdexcept>
#include <cmath>
#include <limits>

using namespace std;

int susceptible = 80;
int infected = 10;
int recovered = 10;
int day = 0;
int historyCount = 0;
bool loop = 1;

const int GROUPS = 3;
const int MAX_HISTORY_RECORDS = 3;

int populationHistory[MAX_HISTORY_RECORDS + 1][GROUPS];
int dailyNewInfections[MAX_HISTORY_RECORDS];
int DailyRecoveries[MAX_HISTORY_RECORDS];

int populationBeforeHistory[MAX_HISTORY_RECORDS][GROUPS];
int historyDay[MAX_HISTORY_RECORDS];
double infectionRateHistory[MAX_HISTORY_RECORDS];
double recoveryRateHistory[MAX_HISTORY_RECORDS];

double infectionRate = .20;
double recoveryRate = .10;

void ShowPopulation(int day, int susceptible, int infected, int recovered);
void Clear();
void Menu();
void TryParseInt(string a, int &b);
void TryParseRate(string c, double &d, bool &a);
void SimulateDay();
bool CheckPopulation(int susceptible, int infected, int recovered);
void ChangeRates(double &x, double &y);
void ShowHistory();
void HistoryFilterMenu();
void ShowFilteredHistory(int filter);

int main()
{
    populationHistory[0][0] = 80;
    populationHistory[0][1] = 10;
    populationHistory[0][2] = 10;

    while (loop == true) {
        Clear();
        if (day > MAX_HISTORY_RECORDS) {
            cout << "\nWARNING: The day was simulated, but it was NOT added to history. The history is full. Delete a record to make room.\n" << endl;
        }
        ShowPopulation(day, susceptible, infected, recovered);
        Menu();
    }
   
}

void ShowPopulation(int day, int susceptible, int infected, int recovered) {
    cout << "Day: " << day << endl;
    cout << "Susceptible: " << susceptible << endl;
    cout << "Infected: " << infected << endl;
    cout << "Recovered: " << recovered << endl;
    cout << "Total: " << susceptible + infected + recovered << endl;
}

void Clear() {
    system("cls");
}

void TryParseInt(string a, int &b) {
    try {
        b = stoi(a);
    }
    catch (const invalid_argument& e) {
        cout << "Invalid input\n";
    }
    catch (const out_of_range& e) {
        cout << "The number is too large or too small for an int.\n";
    }
}

void TryParseRate(string c, double &d, bool &a) {
    try {
        d = stod(c);
        a = true;
    }
    catch (const invalid_argument& e) {
        cout << "Invalid input\n";
    }
    catch (const out_of_range& e) {
        cout << "The number is too large or too small for a double.\n";
    }
}

void Menu() {
    string input;
    int choice = 0;

    cout << "\n=== Epidemic simulator ===" << endl;
    cout << "1. Simulate next day" << endl;
    cout << "2. Change model parameters" << endl;
    cout << "3. Show simulation history" << endl;
    cout << "4. Delete history record" << endl;
    cout << "5. Modify history record" << endl;
    cout << "6. Randomly simulate days" << endl;
    cout << "-1. Exit" << endl;
    cout << "Your choice: ", cin >> input;
    
    TryParseInt(input, choice);

    switch (choice) {
    case 1: 
        Clear();
        SimulateDay();
        break;
    case 2:
        Clear();
        ChangeRates(infectionRate, recoveryRate);
        break;
    case 3:
        Clear();
        HistoryFilterMenu();
        break;
    case 4:
        Clear();
        //
        break;
    case 5:
        Clear();
        //
        break;
    case 6:
        Clear();
        //
        break;
    case -1:
        Clear();
        loop = 0;
        break;
    default:
        cout << "Option couldn't be found! \n";
        break;
    }
}

void SimulateDay() {
    bool verify = 1;
    int temp = infected;
    int newInfections = floor(temp * infectionRate);
    if (newInfections > susceptible) {
        newInfections = susceptible;
    }

    int newRecoveries = floor(temp * recoveryRate);
    if (newRecoveries == 0 && recoveryRate != 0) {
        newRecoveries = 1;
    }
    if (newRecoveries > infected) {
        newRecoveries = infected;
    }
    verify = CheckPopulation((susceptible - newInfections), (infected + newInfections - newRecoveries), (recovered + newRecoveries));
    if (verify) {
        day++;

        susceptible -= newInfections;
        infected = infected + newInfections - newRecoveries;
        recovered += newRecoveries;

        if (historyCount < MAX_HISTORY_RECORDS) {
            historyCount++;

            populationHistory[historyCount][0] = susceptible;
            populationHistory[historyCount][1] = infected;
            populationHistory[historyCount][2] = recovered;

            dailyNewInfections[historyCount - 1] = newInfections;
            DailyRecoveries[historyCount - 1] = newRecoveries;

            infectionRateHistory[historyCount - 1] = infectionRate;
            recoveryRateHistory[historyCount - 1] = recoveryRate;
        }
        
    }
    else {
        cout << "Incorrect population state!";
    }
}

bool CheckPopulation(int susceptible, int infected, int recovered) {
    if (susceptible >= 0 && infected >= 0 && recovered >= 0) {
        if (susceptible + infected + recovered == 100) {
            return true;
        }
        else {
            return false;
        }
    }
    else {
        return false;
    }
}

void ChangeRates(double &x, double &y) {
    string input1, input2;
    double temp1, temp2;
    bool is1set = false, is2set = false;

    cout << "Enter infection rate (0-1): ", cin >> input1;
    TryParseRate(input1, temp1, is1set);
    if (is1set) {
        if (temp1 >= 0 && temp1 <= 1) {
            x = temp1;
        }
        else {
            cout << "Value out of range";
        }
    }

    cout << "\nEnter recovery rate (0-1): ", cin >> input2;
    TryParseRate(input2, temp2, is2set);
    if (is2set) {
        if (temp2 >= 0 && temp2 <= 1) {
            y = temp2;
        }
        else {
            cout << "Value out of range" << endl;
        }
    }
}

void ShowHistory() {
    for (int i = 0; i <= historyCount; i++) {
        cout << "Day: " << i << endl;
        cout << "Susceptible: " << populationHistory[i][0] << endl;
        cout << "Infected: " << populationHistory[i][1] << endl;
        cout << "Recovered: " << populationHistory[i][2] << endl;
        if (i == 0) {
            cout << "New infections: -" << endl;
            cout << "New recoveries: -" << endl;
            cout << "Infection rate: -" << endl;
            cout << "Recovery rate: -" << endl << endl;
        }
        else {
            cout << "New infections: " << dailyNewInfections[i - 1] << endl;
            cout << "New recoveries: " << DailyRecoveries[i - 1] << endl;
            cout << "Infection rate: " << infectionRateHistory[i - 1] << endl;
            cout << "Recovery rate: " << recoveryRateHistory[i - 1] << endl << endl;
        }
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Press ENTER to continue...";
    cin.get();
}

void HistoryFilterMenu() {
    string input;
    int choice = 0;

    cout << "=== History filter ===" << endl;
    cout << "1. Days with new infections" << endl;
    cout << "2. Days with recoveries" << endl;
    cout << "3. Days without any changes" << endl;
    cout << "4. Show all history" << endl;
    cout << "Your choice: ";
    cin >> input;

    TryParseInt(input, choice);

    switch (choice) {
    case 1:
        Clear();
        ShowFilteredHistory(1);
        break;
    case 2:
        Clear();
        ShowFilteredHistory(2);
        break;
    case 3:
        Clear();
        ShowFilteredHistory(3);
        break;
    case 4:
        Clear();
        ShowHistory();
        break;
    default:
        cout << "Option couldn't be found!\n";
        break;
    }
}

void ShowFilteredHistory(int filter) {
    bool found = false;

    for (int i = 1; i <= historyCount; i++) {

        if (filter == 1 && dailyNewInfections[i - 1] > 0 ||
            filter == 2 && DailyRecoveries[i - 1] > 0 ||
            filter == 3 && dailyNewInfections[i - 1] == 0 &&
            DailyRecoveries[i - 1] == 0) {

            found = true;

            cout << "Day: " << i << endl;
            cout << "Susceptible: " << populationHistory[i][0] << endl;
            cout << "Infected: " << populationHistory[i][1] << endl;
            cout << "Recovered: " << populationHistory[i][2] << endl;
            cout << "New infections: " << dailyNewInfections[i - 1] << endl;
            cout << "New recoveries: " << DailyRecoveries[i - 1] << endl;
            cout << "Infection rate: " << infectionRateHistory[i - 1] << endl;
            cout << "Recovery rate: " << recoveryRateHistory[i - 1] << endl;
            cout << endl;
        }
    }

    if (!found) {
        cout << "No data for the selected filter." << endl;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Press ENTER to continue...";
    cin.get();
}