// CPPTime.cpp : Diese Datei enthält die Funktion "main". Hier beginnt und endet die Ausführung des Programms.
#include <iostream>
using namespace std;
#include <string>
#include <vector>
#include <fstream> // für vector speichern
#include <iterator> // für vector speichern
//Zeiten-Funktionen
#include <chrono>  // Für moderne Zeit-Funktionen
using namespace std::chrono;
#include <ctime>   // Für klassische Zeit-Funktionen
#include <iomanip> // Für Formatierung
#include <sstream> // Für String-Konvertierung
#include <thread> // für countdown sleep_for

#include <windows.h>

// eigene Header-Dateien
#include "TimeUtils.h"
//#include "TimeUtilsFormelsammlung.h"

void print_menu_text() {
	cout << "\nBitte wählen Sie eine Option:\n";
	cout << "(0) Beenden\n";
	cout << "(1) Option 1: aktuelle Uhrzeit anzeigen\n";
	cout << "(2) Option 2: Stoppuhr\n";
	cout << "(3) Option 3: countdown Timer\n";
	cout << "(4) Option 4: Datum eingabe\n";
	cout << "(5) Option 5: Alter berechnen\n";
}

int selected_menu_option() {
	print_menu_text();
	int option;
	while (!(cin >> option)) {
		cout << "Ungültige Eingabe. Bitte Zahl eingeben:\n";
		cin.clear();
		cin.ignore(10000, '\n');
	}
	cin.ignore(10000, '\n');
	return option;
}

int main()
{
	SetConsoleOutputCP(CP_UTF8); // für äöüß,.. in Konsole
	SetConsoleCP(CP_UTF8);

	bool running_menu = true;
	// while (true) {
	while (running_menu) {
		int selection = selected_menu_option();
		switch (selection) {
		case 0: {
			cout << "(0) Beenden selected\n";
			cout << "(0) Beenden selected: running_menu = false\n";
			running_menu = false;

			// cout << "(5) Beenden selected: return 0\n";
			// return 0;

			// cout << "(5) Beenden selected: goto end\n";
			// goto end;
			// goto LMDDWAA;
			break;
		}

		case 1: {
			cout << "(1) aktuelle Uhrzeit anzeigen selected\n";
			timeoutput();

			break;
		}

		case 2: {
			cout << "(2) Stoppuhr selected\n";
			stopwatch();

			break;
		}

		case 3: {
			// Code
			cout << "(3) countdown Timer selected\n";
			int countdown_seconds = 3;
			countdown_timersec(countdown_seconds);
			cout << "Countdown (3) beendet.\n";

			break;
		}

		case 4: {
			cout << "(4) Datum eingabe selected\n";
			Datum savedDatum = timeinputdate();
			if (savedDatum.tag == 0) {
				std::cout << "Datumseingabe abgebrochen.\n";
			}
			else {
				std::cout << "Eingegebenes Datum: "
					<< savedDatum.tag << "." << savedDatum.monat << "." << savedDatum.jahr << "\n";
			}

			break;
		}

		case 5: {
			cout << "(5) Alter berechnen selected\n";
			cout << "Bitte geben Sie Ihr Geburtsdatum ein:\n";
			Datum bday = timeinputdate();
			if (bday.tag == 0) {
				std::cout << "Datumseingabe abgebrochen.\n";
			}
			else {
				std::cout << "Eingegebenes Geburtstagsdatum: "
					<< bday.tag << "." << bday.monat << "." << bday.jahr << "\n";
			}
			int age = calculate_age(bday);
			cout << "Alter:		" << age << " Jahre\n";

			break;
		}

		default:
			// Code wenn kein case passt
			cout << "Keine gültige Auswahl getroffen!\n";

			break;
		}

		// HIER wird die Schleife beendet
		// cout << "HIER wird die Schleife beendet sobald 0 selected\n";
		if (selection == 0)
		break;

	}
	// end:
	// LMDDWAA:
	return 0;
}