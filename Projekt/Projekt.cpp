#include <iostream>
#include <cstdlib>
#include <string>
#include <stdexcept>
#include <cmath>
#include <limits>
#include <ctime>

using namespace std;

int susceptible = 80;
int infected = 10;
int recovered = 10;
int day = 0;
int historyCount = 0;
bool loop = 1;

const int GROUPS = 3;
const int MAX_HISTORY_RECORDS = 100;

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
void DeleteHistoryRecord();
void ModifyHistoryRecord();
void RandomSimulateDays();

int main()
{
    srand(static_cast<unsigned int>(time(0)));

    populationHistory[0][0] = 80;
    populationHistory[0][1] = 10;
    populationHistory[0][2] = 10;

    while (loop == true) {
        Clear();
        if (historyCount == MAX_HISTORY_RECORDS) {
            cout << "\nWARNING: The memory in history is full. In order to write new days to history you should delete record from it.\n" << endl;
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
        DeleteHistoryRecord();
        break;
    case 5:
        Clear();
        ModifyHistoryRecord();
        break;
    case 6:
        Clear();
        RandomSimulateDays();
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
    int beforeS = susceptible;
    int beforeI = infected;
    int beforeR = recovered;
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
            historyDay[historyCount - 1] = day;

            populationHistory[historyCount][0] = susceptible;
            populationHistory[historyCount][1] = infected;
            populationHistory[historyCount][2] = recovered;

            dailyNewInfections[historyCount - 1] = newInfections;
            DailyRecoveries[historyCount - 1] = newRecoveries;

            infectionRateHistory[historyCount - 1] = infectionRate;
            recoveryRateHistory[historyCount - 1] = recoveryRate;

            populationBeforeHistory[historyCount - 1][0] = beforeS;
            populationBeforeHistory[historyCount - 1][1] = beforeI;
            populationBeforeHistory[historyCount - 1][2] = beforeR;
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
        if (i == 0) {
            cout << "Day: 0" << endl;
        }
        else {
            cout << "Record: " << i << endl;
            cout << "Day: " << historyDay[i - 1] << endl;
        }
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

            cout << "Day: " << historyDay[i - 1] << endl;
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

void DeleteHistoryRecord() {
    if (historyCount == 0) {
        cout << "There are no records to delete." << endl;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Press ENTER to continue...";
        cin.get();
        return;
    }

    ShowHistory();

    string input;
    int choice = 0;

    cout << "Enter record number to delete: ";
    cin >> input;

    TryParseInt(input, choice);

    if (choice < 1 || choice > historyCount) {
        cout << "Invalid record number!" << endl;
        return;
    }

    for (int i = choice - 1; i < historyCount - 1; i++) {

        historyDay[i] = historyDay[i + 1];

        dailyNewInfections[i] = dailyNewInfections[i + 1];
        DailyRecoveries[i] = DailyRecoveries[i + 1];

        infectionRateHistory[i] = infectionRateHistory[i + 1];
        recoveryRateHistory[i] = recoveryRateHistory[i + 1];

        for (int j = 0; j < GROUPS; j++) {
            populationBeforeHistory[i][j] = populationBeforeHistory[i + 1][j];
            populationHistory[i + 1][j] = populationHistory[i + 2][j];
        }
    }

    historyCount--;

    cout << "Record deleted successfully!" << endl;
}

void ModifyHistoryRecord() {
    if (historyCount == 0) {
        cout << "History is empty." << endl;
        return;
    }

    ShowHistory();

    string input;
    int choice = 0;

    cout << "Enter record number to modify: ";
    cin >> input;

    TryParseInt(input, choice);

    if (choice < 1 || choice > historyCount) {
        cout << "Invalid record number!" << endl;
        return;
    }

    double newInfectionRate, newRecoveryRate;
    bool is1set = false, is2set = false;

    cout << "Enter new infection rate (0-1): ";
    cin >> input;
    TryParseRate(input, newInfectionRate, is1set);

    cout << "Enter new recovery rate (0-1): ";
    cin >> input;
    TryParseRate(input, newRecoveryRate, is2set);

    if (!is1set || !is2set) {
        cout << "Invalid input!" << endl;
        return;
    }

    if (newInfectionRate < 0 || newInfectionRate > 1 ||
        newRecoveryRate < 0 || newRecoveryRate > 1) {
        cout << "Value out of range!" << endl;
        return;
    }

    int index = choice - 1;

    int tempS = populationBeforeHistory[index][0];
    int tempI = populationBeforeHistory[index][1];
    int tempR = populationBeforeHistory[index][2];

    int newInfections = floor(tempI * newInfectionRate);

    if (newInfections > tempS) {
        newInfections = tempS;
    }

    int newRecoveries = floor(tempI * newRecoveryRate);

    if (newRecoveries == 0 && newRecoveryRate != 0) {
        newRecoveries = 1;
    }

    if (newRecoveries > tempI) {
        newRecoveries = tempI;
    }

    if (!CheckPopulation(
        tempS - newInfections,
        tempI + newInfections - newRecoveries,
        tempR + newRecoveries)) {

        cout << "Incorrect population state!" << endl;
        return;
    }

    dailyNewInfections[index] = newInfections;
    DailyRecoveries[index] = newRecoveries;

    infectionRateHistory[index] = newInfectionRate;
    recoveryRateHistory[index] = newRecoveryRate;

    populationHistory[index + 1][0] = tempS - newInfections;
    populationHistory[index + 1][1] = tempI + newInfections - newRecoveries;
    populationHistory[index + 1][2] = tempR + newRecoveries;

    cout << "Record modified successfully!" << endl;
}

void RandomSimulateDays() {
    string input;
    int days = 0;

    cout << "How many days should be simulated? ";
    cin >> input;

    TryParseInt(input, days);

    if (days <= 0) {
        cout << "The number of days must be positive!" << endl;
        return;
    }

    int freeSlots = MAX_HISTORY_RECORDS - historyCount;

    if (freeSlots == 0) {
        cout << "There is no space left in history." << endl;
        return;
    }

    if (days > freeSlots) {
        cout << "There is not enough space in history." << endl;
        cout << "Generate only the available number of days? (y/n) ";
        cin >> input;

        if (input != "y" && input != "Y") {
            cout << "Simulation cancelled." << endl;
            return;
        }

        days = freeSlots;
    }

    double oldInfectionRate = infectionRate;
    double oldRecoveryRate = recoveryRate;

    for (int i = 0; i < days; i++) {

        int randomPercent = rand() % 101;
        infectionRate = static_cast<double>(randomPercent) / 100.0;

        randomPercent = rand() % 101;
        recoveryRate = static_cast<double>(randomPercent) / 100.0;

        SimulateDay();
    }

    infectionRate = oldInfectionRate;
    recoveryRate = oldRecoveryRate;

    cout << "Random simulation completed!" << endl;
}