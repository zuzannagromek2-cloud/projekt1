// projekt1.cpp : Ten plik zawiera funkcję „main”. W nim rozpoczyna się i kończy wykonywanie programu.
//

#include <iostream>
#include <cmath>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;
//wyswietla populacje w pierwszym dniu
const int GROUPS = 3;
const int MAX_HISTORY_RECORDS = 100;
bool toInt(const string& text, int& result) {
	try {
		size_t pos;
		int number = stoi(text, &pos);
		if (pos != text.length()) {
			return false;
		}
		result = number;
		return true;
	}
	catch (...) {
		return false;
	}
}
bool toDouble(const string& text, double& result) {
	try {
		size_t pos;
		double number = stod(text, &pos);
		if (pos != text.length()) {
			return false;
		}
		if (!isfinite(number)) {
			return false;
		}
		result = number;
		return true;
	}
	catch (...) {
		return false;
	}
}
int readInt(const string& prompt) {
	string text;
	int result;
	while (true) {
		cout << prompt << endl;
		getline(cin, text);
		if (toInt(text, result)) {
			return result;
		} cout << "It is not a valid number. Try again." << endl;
	}
}
double readDouble(const string& prompt) {
	string text;
	double result;
	while (true) {
		cout << prompt << endl;
		getline(cin, text);
		if (toDouble(text, result)) {
			return result;
		} cout << "It is not a valid number. Try again>" << endl;
	}
}
void showPopulation(int day, int susceptible, int infected, int recovered, int total) {
	cout << "Day: " << day << endl;
	cout << "Susceptible: " << susceptible << endl;
	cout << "Infected: " << infected << endl;
	cout << "Recovered: " << recovered << endl;
	cout << "Total: " << total << endl;
}
//symuluje kolejny dzien epidemii
void simulateDay(int& day, int& susceptible, int& infected, int& recovered, int& total, double infectionRate, double recoveryRate, int& newInfections, int& newRecoveries) {
	int newInfected = floor(infected * infectionRate);
	int newRecovered = floor(infected * recoveryRate);

	newInfections = min(newInfected, susceptible);
    newRecoveries = min(newRecovered, infected);
	susceptible = susceptible - newInfections;
	infected = infected + newInfections - newRecoveries;
	recovered = recovered + newRecoveries;
	day++;
	cout << endl;
}
//sprawdzenie poprawnosci danych
bool checkPopulation(int susceptible, int infected, int recovered) {
	if (susceptible >= 0 && infected >= 0 && recovered >= 0 && susceptible + infected + recovered == 100) {
		return true;
	}
	else {
		cout << "Abnormal population status!" << endl;
		return false;
	}
}
//zamiana danych przez uzytkownika
bool changeParameters(double& infectionRate, double& recoveryRate){
	infectionRate = readDouble("Change parameters - infectionRate in the interval [0,1]; ");
	recoveryRate = readDouble("Change parameters - recoveryRate in the interval [0,1]; ");
	if (infectionRate > 1 || recoveryRate > 1 || infectionRate < 0 || recoveryRate < 0) {
		cout << "Your parameters are incorrect!" << endl;
		return false;
	}
	cout << "Parameters changed" << endl;
	return true;
}
int main() {
	srand(static_cast<unsigned int>(time(0)));
	int susceptible = 80;
	int infected = 10;
	int recovered = 10;
	int day = 0;
	int historyCount = 0;
	double infectionRate = 0.20;
	double recoveryRate = 0.10;
	int choice;
	int population_History[MAX_HISTORY_RECORDS + 1][GROUPS] = {};  //[dzien][3]
	population_History[0][0] = 80;
	population_History[0][1] = 10;
	population_History[0][2] = 10;
	int dailyNewInfections[MAX_HISTORY_RECORDS] = {};
	int dailyNewRecoveries[MAX_HISTORY_RECORDS] = {};
	int populationBeforeHistory[MAX_HISTORY_RECORDS][GROUPS] = {};
	int historyDay[MAX_HISTORY_RECORDS] = {};
	double infectionRateHistory[MAX_HISTORY_RECORDS] = {};
	double recoveryRateHistory[MAX_HISTORY_RECORDS] = {};


	do {
		int total = susceptible + infected + recovered;
		showPopulation(day, susceptible, infected, recovered, total);
		cout << endl;
		cout << "=== Epidemic Symulator ===" << endl;
		cout << "1. Simulate next day" << endl;
		cout << "2. Change model parameters" << endl;
		cout << "3. Show simulation history." << endl;
		cout << "4. Delete a history record." << endl;
		cout << "5. Modify a history record." << endl;
		cout << "6. Randomly simulate days." << endl;
		cout << "-1. Exit. " << endl;
		choice = readInt("Your choice: ");
		cout << endl;


		switch (choice) {
		case 1:
		{
			int newInfections;
			int newRecoveries;
			cout << "Simulating next day.." << endl;
			if (historyCount < MAX_HISTORY_RECORDS) {
				populationBeforeHistory[historyCount][0] = susceptible;
				populationBeforeHistory[historyCount][1] = infected;
				populationBeforeHistory[historyCount][2] = recovered;
			}
			simulateDay(day, susceptible, infected, recovered, total, infectionRate, recoveryRate, newInfections, newRecoveries);
			if (!checkPopulation(susceptible, infected, recovered)) {
				break;
			}
			if (historyCount < MAX_HISTORY_RECORDS) {
				population_History[historyCount + 1][0] = susceptible;
				population_History[historyCount + 1][1] = infected;
				population_History[historyCount + 1][2] = recovered;
				dailyNewInfections[historyCount] = newInfections;
				dailyNewRecoveries[historyCount] = newRecoveries;
				historyDay[historyCount] = day;
				infectionRateHistory[historyCount] = infectionRate;
				recoveryRateHistory[historyCount] = recoveryRate;
				historyCount++;
			}
			else {
				cout << "WARNING! The day was simulated, but it was NOT added to history." << endl;
				cout << "The history is full. Delete a record to make a room." << endl;
			}
			break;
		}

		case 2:
			changeParameters(infectionRate, recoveryRate);
			break;
		case 3: {
			int choice2;
			cout << "=== History filter ===" << endl;
			cout << "1. Days with new infections." << endl;
			cout << "2. Days with recoveries." << endl;
			cout << "3. Days withoun any changes." << endl;
			cout << "4. Show all history." << endl;
			choice2 = readInt("Your choice:");
			if (choice2 < 1 || choice2>4) {
				cout << "Incorrect choice!" << endl;
				break;
			}

			bool found = false;   //sprawdza czy znaleziono pasujacy do filtra dzien
			cout << "No.\tDay\tS\tI\tR\tNew infections\tRecoveries\tInf. rate\tRec. rate" << endl;
			if (choice2 == 4) {
				cout << "-\t0\t"
					<< population_History[0][0] << "\t"
					<< population_History[0][1] << "\t"
					<< population_History[0][2] << "\t-\t-\t-\t-" << endl;
				found = true;
			}
			for (int i = 0; i <= historyCount; i++) {
				bool show = false;   //zalozenie ze na poczatku jest falsz
				if (choice2 == 1 && i > 0) {
					if (dailyNewInfections[i - 1] > 0) {
						show = true;
					}
				}
				else if (choice2 == 2) {
					if (dailyNewRecoveries[i] > 0) {
						show = true;
					}
				}
				else if (choice2 == 3) {
					if (dailyNewInfections[i] == 0 && dailyNewRecoveries[i] == 0) {
						show = true;
					}
				}
				else if (choice2 == 4) {
					show = true;
				}
				if (show) {
					found = true;
					cout << i + 1 << "\t"
						<< historyDay[i] << "\t"
						<< population_History[historyDay[i]][0] << "\t"
						<< population_History[historyDay[i]][1] << "\t"
						<< population_History[historyDay[i]][2] << "\t"
						<< dailyNewInfections[i] << "\t\t"
						<< dailyNewRecoveries[i] << "\t\t"
						<< infectionRateHistory[i] << "\t\t"
						<< recoveryRateHistory[i] << "\t\t" << endl;
				}
			}
			if (!found) {
				cout << "No data for the selected filter" << endl;
			} break;
		}
		case 4: {
			if (historyCount == 0) {
				cout << "There is nothing to delete!" << endl;
				break;
			}
			cout << "=== Simulation history ===" << endl;
			cout << "No.\tDay\tS\tI\tR\tNew infections\tRecoveries\tInf. rate\tRec. rate" << endl;
			cout << "-\t0\t"
				<< population_History[0][0] << "\t"
				<< population_History[0][1] << "\t"
				<< population_History[0][2] << "\t-\t-\t-\t-" << endl;
			for (int i = 0; i < historyCount; i++) {
				cout << i + 1 << "\t"
					<< historyDay[i] << "\t"
					<< population_History[historyDay[i]][0] << "\t"
					<< population_History[historyDay[i]][1] << "\t"
					<< population_History[historyDay[i]][2] << "\t"
					<< dailyNewInfections[i] << "\t\t"
					<< dailyNewRecoveries[i] << "\t\t"
					<< infectionRateHistory[i] << "\t\t"
					<< recoveryRateHistory[i] << "\t\t" << endl;
			}
			int a;
			a = readInt("What record you want to delete?");
			if (a<1 || a>historyCount) {
				cout << "Incorrect record!" << endl;
				break;
			}
			int deleteRec = a - 1;
			for (int i = deleteRec; i < historyCount - 1; i++) {
				populationBeforeHistory[i][0] = populationBeforeHistory[i + 1][0];
				populationBeforeHistory[i][1] = populationBeforeHistory[i + 1][1];
				populationBeforeHistory[i][2] = populationBeforeHistory[i + 1][2];
				population_History[i + 1][0] = population_History[i + 2][0];
				population_History[i + 1][1] = population_History[i + 2][1];
				population_History[i + 1][2] = population_History[i + 2][2];
				historyDay[i] = historyDay[i + 1];
				dailyNewInfections[i] = dailyNewInfections[i + 1];
				dailyNewRecoveries[i] = dailyNewRecoveries[i + 1];
				infectionRateHistory[i] = infectionRateHistory[i + 1];
				recoveryRateHistory[i] = recoveryRateHistory[i + 1];
			} historyCount--;
			cout << "Record deleted!" << endl;
			break;
		}
		case 5: {
			if (historyCount == 0) {
				cout << "There are no records to modify." << endl;
				break;
			}
			cout << "=== Simulation history ===" << endl;
			cout << "No.\tDay\tS\tI\tR\tNew infections\tRecoveries\tInf. rate\tRec. rate" << endl;
			cout << "-\t0\t"
				<< population_History[0][0] << "\t"
				<< population_History[0][1] << "\t"
				<< population_History[0][2] << "\t-\t-\t-\t-" << endl;
			for (int i = 0; i < historyCount; i++) {
				cout << i + 1 << "\t"
					<< historyDay[i] << "\t"
					<< population_History[i + 1][0] << "\t"
					<< population_History[i + 1][1] << "\t"
					<< population_History[i + 1][2] << "\t"
					<< dailyNewInfections[i] << "\t\t"
					<< dailyNewRecoveries[i] << "\t\t"
					<< infectionRateHistory[i] << "\t\t"
					<< recoveryRateHistory[i] << "\t\t" << endl;
			} cout << endl;
			int b;
			b = readInt("Which record you want to modify?");
			if (b<1 || b>historyCount) {
				cout << "Incorrect record number." << endl;
				break;
			}
			double c;
			double d;
			if (b >= 1 && b <= historyCount) {
				cout << "Provide new values for infection rate and recovery rate in the interval [0,1]" << endl;
				c = readDouble("Provide new values for infection rate in the interval [0,1]");
				d = readDouble("Provide new values for recovery rate in the interval [0,1]");
			}
			if (c < 0 || d < 0 || c>1 || d>1) {
				cout << "Incorrect values!" << endl;
				break;
			}
			int mod = b - 1;
			int susceptible_2 = populationBeforeHistory[mod][0];
			int infected_2 = populationBeforeHistory[mod][1];
			int recovered_2 = populationBeforeHistory[mod][2];
			int day_2 = historyDay[mod] - 1;
			int total_2 = total;
			int newInfections;
			int newRecoveries;
			simulateDay(day_2, susceptible_2, infected_2, recovered_2, total_2, c, d, newInfections, newRecoveries);
			population_History[mod + 1][0] = susceptible_2;//zmiana danych
			population_History[mod + 1][1] = infected_2;
			population_History[mod + 1][2] = recovered_2;
			dailyNewInfections[mod] = newInfections;
			dailyNewRecoveries[mod] = newRecoveries;
			infectionRateHistory[mod] = c;
			recoveryRateHistory[mod] = d;
			cout << "Record modified!" << endl;
			break;
		}
		case 6:{
			int e;
			e = readInt("How many random days you want to simulate?");
			if (e <= 0) {
				cout << "Incorrect number of days!" << endl;
				break;
			}
			int freeSlots = MAX_HISTORY_RECORDS - historyCount;
			if (freeSlots == 0) {
				cout << "There is no free space." << endl;
				break;
			}
			char option;
			if (e > freeSlots) {
				cout << "There is not enough space in history." << endl;
				cout << "Generete only the available number of days? (y/n)" << endl;
				cin >> option;
				if (option == 'n' || option == 'N') {
					cout << "Symulation cancelled" << endl;
					break;
				}
				else if (option == 'y' || option == 'Y') {
					e = freeSlots;
				}
				else {
					cout << "Incorrect option!" << endl;
					break;
				}
			}
			double oldInfectionRate = infectionRate;
			double oldRecoveryRate = recoveryRate;
			for (int i = 0; i < e; i++) {
				cout << "Simulatyng random day.."<<i+1 << endl;
				int infectionRandomPercent = rand() % 101;   //generowanie
				int recoveryRandomPercent = rand() % 101;
				infectionRate = static_cast<double>(infectionRandomPercent) / 100.0;
				recoveryRate = static_cast<double>(recoveryRandomPercent) / 100.0;
				int newInfections;
				int newRecoveries;
				populationBeforeHistory[historyCount][0] = susceptible;
				populationBeforeHistory[historyCount][1] = infected;
				populationBeforeHistory[historyCount][2] = recovered;
				simulateDay(day, susceptible, infected, recovered, total, infectionRate, recoveryRate, newInfections, newRecoveries);
				if (!checkPopulation(susceptible, infected, recovered)) {
					break;
				}
				population_History[historyCount + 1][0] = susceptible;
				population_History[historyCount + 1][1] = infected;
				population_History[historyCount + 1][2] = recovered;
				historyDay[historyCount] = day;
				dailyNewInfections[historyCount] = newInfections;
				dailyNewRecoveries[historyCount] = newRecoveries;
				infectionRateHistory[historyCount] = infectionRate;
				recoveryRateHistory[historyCount] = recoveryRate;
				historyCount++;
			} 
			cout << endl;
			infectionRate = oldInfectionRate;
			recoveryRate = oldRecoveryRate;
			cout << "Random simulation ended!" << endl;
			break;
		}
	  case -1:
			cout << "Exiting epidemic simulator..." << endl;
			break;
	default:
			cout << "Incorrect choice!" << endl;
			break;
		}
		}

		while (choice != -1);


		return 0;
	}




// Uruchomienie programu: Ctrl + F5 lub menu Debugowanie > Uruchom bez debugowania
// Debugowanie programu: F5 lub menu Debugowanie > Rozpocznij debugowanie

// Porady dotyczące rozpoczynania pracy:
//   1. Użyj okna Eksploratora rozwiązań, aby dodać pliki i zarządzać nimi
//   2. Użyj okna programu Team Explorer, aby nawiązać połączenie z kontrolą źródła
//   3. Użyj okna Dane wyjściowe, aby sprawdzić dane wyjściowe kompilacji i inne komunikaty
//   4. Użyj okna Lista błędów, aby zobaczyć błędy
//   5. Wybierz pozycję Projekt > Dodaj nowy element, aby utworzyć nowe pliki kodu, lub wybierz pozycję Projekt > Dodaj istniejący element, aby dodać istniejące pliku kodu do projektu
//   6. Aby w przyszłości ponownie otworzyć ten projekt, przejdź do pozycji Plik > Otwórz > Projekt i wybierz plik sln