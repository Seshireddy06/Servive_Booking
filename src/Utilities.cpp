#include "Utilities.h"

#include <iostream>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <cstdio>
#include <limits>
#include <algorithm>
#include <cctype>

using namespace std;

static inline void doFlushLine() {
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void flushLine() {
	// Provide a non-inline wrapper so headers don't include <limits>
	doFlushLine();
}

tm stringToDate(const string &dateStr) {
	// parse "YYYY-MM-DD"
	tm t{};
	istringstream ss(dateStr);
	ss >> get_time(&t, "%Y-%m-%d");
	// If parsing via get_time fails (older libstdc++ locales), fallback to sscanf
	if (ss.fail()) {
		t = {};
		int y=0, m=0, d=0;
		if (sscanf(dateStr.c_str(), "%d-%d-%d", &y, &m, &d) == 3) {
			t.tm_year = y - 1900;
			t.tm_mon  = m - 1;
			t.tm_mday = d;
		}
	}
	return t;
}

time_t toTimeT(const string &dateStr) {
	tm t = stringToDate(dateStr);
	t.tm_hour = 0; t.tm_min = 0; t.tm_sec = 0;
	t.tm_isdst = -1;
	return mktime(&t);
}

bool dateLess(const string &a, const string &b) {
	return toTimeT(a) < toTimeT(b);
}

int daysBetween(const string &fromDate, const string &toDate) {
	time_t A = toTimeT(fromDate);
	time_t B = toTimeT(toDate);
	double days = difftime(B, A) / (60 * 60 * 24);
	return static_cast<int>(days);
}

string todayISO() {
	time_t now = time(nullptr);
	tm *lt = localtime(&now);
	char buf[16];
	strftime(buf, sizeof(buf), "%Y-%m-%d", lt);
	return string(buf);
}

string chooseVehicleType() {
	cout << "\nSelect Vehicle Type:\n";
	cout << "1. 2-Wheeler (Bike/Scooter)\n";
	cout << "2. 4-Wheeler (Car/SUV)\n";
	cout << "Enter choice: ";
	int c; cin >> c; doFlushLine();
	switch (c) {
		case 1: return "2-Wheeler";
		case 2: return "4-Wheeler";
		default: cout << "Invalid choice. Defaulting to 2-Wheeler.\n";
				 return "2-Wheeler";
	}
}

pair<string,double> chooseServiceType() {
	cout << "\nSelect Service Type:\n";
	cout << "1. General Service - Rs 2000\n";
	cout << "2. Tyre Replacement - Rs 5000\n";
	cout << "3. Engine Check - Rs 3500\n";
	cout << "4. Body Dent Work - Rs 8000\n";
	cout << "5. Oil Change - Rs 1500\n";
	cout << "6. Brake Check - Rs 1200\n";
	cout << "7. Other (enter manually)\n";
	cout << "Enter choice: ";
	int c; cin >> c; doFlushLine();

	switch (c) {
		case 1: return {"General Service", 2000};
		case 2: return {"Tyre Replacement", 5000};
		case 3: return {"Engine Check", 3500};
		case 4: return {"Body Dent Work", 8000};
		case 5: return {"Oil Change", 1500};
		case 6: return {"Brake Check", 1200};
		case 7: {
			string t; double p;
			cout << "Enter Service Type: "; getline(cin, t);
			cout << "Enter Estimated Cost: Rs "; cin >> p; doFlushLine();
			return {t, p};
		}
		default: cout << "Invalid choice. Defaulting to General Service.\n";
				 return {"General Service", 2000};
	}
}

string chooseTimeSlot() {
	cout << "\nSelect Time Slot:\n";
	cout << "1. 09:00 - 10:00\n";
	cout << "2. 10:00 - 11:00\n";
	cout << "3. 11:00 - 12:00\n";
	cout << "4. 14:00 - 15:00\n";
	cout << "5. 15:00 - 16:00\n";
	cout << "Enter choice: ";
	int c; cin >> c; doFlushLine();
	switch (c) {
		case 1: return "09:00-10:00";
		case 2: return "10:00-11:00";
		case 3: return "11:00-12:00";
		case 4: return "14:00-15:00";
		case 5: return "15:00-16:00";
		default: cout << "Invalid choice. Defaulting to 09:00-10:00.\n";
				 return "09:00-10:00";
	}
}

// ---------------- Validation & text helpers (for testing) ----------------
string trimWhitespace(const string &input) {
	const char *whitespace = " \t\n\r\f\v";
	const size_t start = input.find_first_not_of(whitespace);
	if (start == string::npos) return "";
	const size_t end = input.find_last_not_of(whitespace);
	return input.substr(start, end - start + 1);
}

string toLowercase(string s) {
	transform(s.begin(), s.end(), s.begin(), [](unsigned char ch){ return static_cast<char>(tolower(ch)); });
	return s;
}

string normalizeStatus(const string &s) {
	return toLowercase(trimWhitespace(s));
}

bool isValidDate(const string &dateStr) {
	if (dateStr.size() != 10 || dateStr[4] != '-' || dateStr[7] != '-') return false;
	const time_t tt = toTimeT(dateStr);
	if (tt == static_cast<time_t>(-1)) return false;
	const tm *lt = localtime(&tt);
	char buf[16];
	strftime(buf, sizeof(buf), "%Y-%m-%d", lt);
	return dateStr == string(buf);
}

