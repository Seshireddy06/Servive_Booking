#include "Persistence.h"
#include "Booking.h"

#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <unordered_set>
#include <sstream>
#include "Utilities.h"

using namespace std;

vector<Booking> bookings;
int bookingCounter = 1;

void saveToFile(const string &path) {
	ofstream out(path);
    // id|owner|phone|email|vehicle|engine|date|type|slot|status|cost
	for (const auto &b : bookings) {
		out << b.id << '|'
			<< b.ownerName << '|'
			<< b.phone << '|'
			<< b.email << '|'
			<< b.vehicleNumber << '|'
            << b.engineNumber << '|'
			<< b.serviceDate << '|'
			<< b.serviceType << '|'
			<< b.timeSlot << '|'
			<< b.status << '|'
			<< b.cost << '\n';
	}
}

void loadFromFile(const string &path) {
	ifstream in(path);
	if (!in) return;
	string line;
	while (getline(in, line)) {
		if (line.empty()) continue;
		vector<string> parts;
		size_t pos;
		string temp = line;
		while ((pos = temp.find('|')) != string::npos) {
			parts.push_back(temp.substr(0, pos));
			temp.erase(0, pos + 1);
		}
		parts.push_back(temp);
        if (parts.size() != 11) continue;

		Booking b;
		b.id           = stoi(parts[0]);
		b.ownerName    = parts[1];
		b.phone        = parts[2];
		b.email        = parts[3];
        b.vehicleNumber= parts[4];
        b.engineNumber = parts[5];
        b.serviceDate  = parts[6];
        b.serviceType  = parts[7];
        b.timeSlot     = parts[8];
        b.status       = parts[9];
        b.cost         = stod(parts[10]);
		bookings.push_back(b);
		bookingCounter = max(bookingCounter, b.id + 1);
	}

	// Deduplicate entries by (vehicleNumber, engineNumber, serviceDate, timeSlot)
	// Case-insensitive for vehicle/engine. Keep first occurrence (lowest id).
	auto makeKey = [](const Booking &b){
		stringstream ss;
		ss << toLowercase(b.vehicleNumber) << '|'
		   << toLowercase(b.engineNumber) << '|'
		   << b.serviceDate << '|'
		   << b.timeSlot;
		return ss.str();
	};

	unordered_set<string> seen;
	vector<Booking> unique;
	unique.reserve(bookings.size());
	for (const auto &b : bookings) {
		string key = makeKey(b);
		if (seen.insert(key).second) {
			unique.push_back(b);
		}
	}
	if (unique.size() != bookings.size()) {
		bookings.swap(unique);
		int maxId = 0;
		for (const auto &b : bookings) maxId = max(maxId, b.id);
		bookingCounter = maxId + 1;
		// Persist the cleaned list
		saveToFile(path);
	}
}

