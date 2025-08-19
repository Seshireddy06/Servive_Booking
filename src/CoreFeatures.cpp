#include "CoreFeatures.h"
#include "Booking.h"
#include "Utilities.h"
#include "Persistence.h"

#include <iostream>
#include <iomanip>
#include <algorithm>
#include <cctype>
#include <sstream>

using namespace std;

extern vector<Booking> bookings;

using ::trimWhitespace;
using ::toLowercase;
using ::normalizeStatus;

static std::string promptNonEmpty(const std::string &label) {
	while (true) {
		std::cout << label;
		std::string value;
		std::getline(std::cin, value);
		value = trimWhitespace(value);
		if (!value.empty()) return value;
		std::cout << "Value cannot be empty. Please try again.\n";
	}
}

// Validate owner name contains only letters (A-Z, a-z) and spaces
static bool isAlphabeticName(const std::string &name) {
	if (name.empty()) return false;
	for (unsigned char ch : name) {
		if (!((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') || ch == ' ')) {
			return false;
		}
	}
	return true;
}

static std::string promptAlphabeticName(const std::string &label) {
	while (true) {
		std::string value = promptNonEmpty(label);
		if (isAlphabeticName(value)) return value;
		std::cout << "Owner name must contain only letters (A-Z) and spaces. Please try again.\n";
	}
}

static std::string promptValidDate(const std::string &label) {
	while (true) {
		std::string d = promptNonEmpty(label);
		if (isValidDate(d)) return d;
		std::cout << "Invalid date. Use YYYY-MM-DD and a real calendar date.\n";
	}
}

void addBooking() {
	Booking b;
	b.id = bookingCounter++;

	// Owner name must be alphabetic (letters and spaces only)
	b.ownerName = promptAlphabeticName("Enter Owner Name: ");
	cout << "Enter Phone: "; getline(cin, b.phone);
	cout << "Enter Email: "; getline(cin, b.email);
	b.vehicleNumber = promptNonEmpty("Enter Vehicle Number: ");
	b.vehicleType = chooseVehicleType();
	b.serviceDate = promptValidDate("Enter Service Date (YYYY-MM-DD): ");

	auto [stype, price] = chooseServiceType();
	b.serviceType = stype;
	b.cost = price;

	b.timeSlot = chooseTimeSlot();
	b.status = "Pending";

	// Prevent duplicate booking for same vehicle/type/date/slot (case-insensitive vehicle)
	for (const auto &existing : bookings) {
		if (toLowercase(existing.vehicleNumber) == toLowercase(b.vehicleNumber)
			&& existing.vehicleType == b.vehicleType
			&& existing.serviceDate == b.serviceDate
			&& existing.timeSlot == b.timeSlot) {
			cout << "\xE2\x9D\x8C Duplicate booking exists for this vehicle at the same date and time slot. Not added.\n";
			return;
		}
	}

	bookings.push_back(b);
	saveToFile();

	cout << "\n\xE2\x9C\x85 Booking added successfully!\n";
	cout << "ID: " << b.id << "\nOwner Name: " << b.ownerName << "\nVehicle Number: " << b.vehicleNumber
		 << "\nVehicle Type: " << b.vehicleType
		 << "\nService Date: " << b.serviceDate << "\nTime Slot: " << b.timeSlot
		 << "\nService Type: " << b.serviceType << "\nCost: Rs " << fixed << setprecision(2) << b.cost
		 << "\nStatus: " << b.status << "\n";
}
void modifyBooking() {
	int id;
	cout << "Enter Booking ID to modify: ";
	cin >> id; flushLine();
	for (auto &b : bookings) {
		if (b.id == id) {
			cout << "Editing booking for " << b.ownerName << " (Vehicle " << b.vehicleNumber << ")\n";
			cout << "Leave blank to keep current value.\n";
            string input;
            cout << "New Service Date (YYYY-MM-DD) [" << b.serviceDate << "]: ";
            getline(cin, input); if (!input.empty()) {
                if (isValidDate(input)) {
                    b.serviceDate = input;
                } else {
                    cout << "Invalid date ignored. Keeping existing date.\n";
                }
            }
            cout << "New Phone [" << b.phone << "]: ";
            getline(cin, input); if (!input.empty()) b.phone = trimWhitespace(input);

            cout << "New Email [" << b.email << "]: ";
            getline(cin, input); if (!input.empty()) b.email = trimWhitespace(input);

            cout << "Change Vehicle Type? (y/N): ";
            getline(cin, input);
            if (!input.empty() && (input=="y" || input=="Y")) {
                b.vehicleType = chooseVehicleType();
            }
			cout << "Change Service Type/Cost? (y/N): ";
			getline(cin, input);
			if (!input.empty() && (input=="y" || input=="Y")) {
				auto [stype, price] = chooseServiceType();
				b.serviceType = stype;
				b.cost = price;
			}
			cout << "Change Time Slot? (y/N): ";
			getline(cin, input);
			if (!input.empty() && (input=="y" || input=="Y")) {
				b.timeSlot = chooseTimeSlot();
			}
			saveToFile();
			cout << "\xE2\x9C\x85 Booking updated!\n";
			return;
		}
	}
	cout << "\xE2\x9D\x8C Booking not found.\n";
}
void cancelBooking() {
	int id;
	cout << "Enter Booking ID to cancel: ";
	cin >> id; flushLine();
	auto it = remove_if(bookings.begin(), bookings.end(),
						[&](const Booking &b){ return b.id == id; });
	if (it != bookings.end()) {
		bookings.erase(it, bookings.end());
		saveToFile();
		cout << "\xE2\x9C\x85 Booking cancelled.\n";
	} else {
		cout << "\xE2\x9D\x8C Booking not found.\n";
	}
}
void searchBooking() {
	cout << "Search by (1) Vehicle Number or (2) Booking ID? ";
	int c; cin >> c; flushLine();
	bool found = false;
	if (c == 1) {
		string vnum;
		cout << "Enter Vehicle Number: ";
		getline(cin, vnum);
		for (const auto &b : bookings) {
			if (b.vehicleNumber == vnum) {
				cout << "ID: " << b.id << " | " << b.ownerName << " | " << b.vehicleNumber
					 << "\nService Date: " << b.serviceDate
					 << "\nTime Slot: " << b.timeSlot
					 << "\nService Type: " << b.serviceType
					 << "\nStatus: " << b.status
					 << "\nCost: Rs " << fixed << setprecision(2) << b.cost << "\n";
				found = true;
			}
		}
	} else if (c == 2) {
		int id;
		cout << "Enter Booking ID: ";
		cin >> id; flushLine();
		for (const auto &b : bookings) {
			if (b.id == id) {
				cout << "ID: " << b.id << " | " << b.ownerName << " | " << b.vehicleNumber
					 << "\nService Date: " << b.serviceDate
					 << "\nTime Slot: " << b.timeSlot
					 << "\nService Type: " << b.serviceType
					 << "\nStatus: " << b.status
					 << "\nCost: Rs " << fixed << setprecision(2) << b.cost << "\n";
				found = true;
			}
		}
	} else {
		cout << "Invalid choice.\n";
		return;
	}
	if (!found) cout << "\xE2\x9D\x8C Booking not found.\n";
}
void sortBookingsByDate() {
	sort(bookings.begin(), bookings.end(),
		[](const Booking &a, const Booking &b){
			return dateLess(a.serviceDate, b.serviceDate);
		});
	saveToFile();
	cout << "\xE2\x9C\x85 Bookings sorted by service date.\n";
}
void viewAllBookings() {
	if (bookings.empty()) {
		cout << "No bookings found.\n";
		return;
	}
	cout << "\n--- All Bookings ---\n";
	for (const auto &b : bookings) {
		cout << "ID: " << b.id
			 << "\nOwner Name:	 " << b.ownerName
			 << "\nVehicle Number: " << b.vehicleNumber
			 << "\nVehicle Type: " << b.vehicleType
			 << "\nService Date: " << b.serviceDate
			 << "\nTime Slot: " << b.timeSlot
			 << "\nService Type: " << b.serviceType
			 << "\nStatus: " << b.status
			 << "\nCost: Rs " << fixed << setprecision(2) << b.cost
			 << "\n";
	}
}
void updateStatus() {
	int id;
	cout << "Enter Booking ID to update status: ";
	cin >> id; flushLine();

	for (auto &b : bookings) {
		if (b.id == id) {
			cout << "Enter new status (Pending / In Service / Completed / Cancelled): ";
			string s; getline(cin, s);
			if (!s.empty()) b.status = s;
			saveToFile();
			cout << "\xE2\x9C\x85 Status updated!\n";
			return;
		}
	}
	cout << "\xE2\x9D\x8C Booking not found.\n";
}
void viewUpcomingServices() {
	string today = todayISO();
	bool any = false;
	cout << "\n\xF0\x9F\x93\x85 Upcoming Services (Next 7 Days):\n";
	for (const auto &b : bookings) {
		int diff = daysBetween(today, b.serviceDate);
		if (diff >= 0 && diff <= 7) {
			cout << "ID: " << b.id << " | " << b.ownerName
				 << " | " << b.vehicleNumber
				 << " | " << b.serviceDate << " " << b.timeSlot
				 << " | Status: " << b.status
				 << " | in " << diff << " day(s)\n";
			any = true;
		}
	}
	if (!any) cout << "No upcoming services in the next 7 days.\n";
}
void filterByStatus() {
    cout << "Enter status to filter (Pending/In Service/Completed/Cancelled): ";
    string s; getline(cin, s);
    const string wanted = normalizeStatus(s);
	bool any = false;
	for (const auto &b : bookings) {
        if (normalizeStatus(b.status) == wanted) {
			cout << "ID: " << b.id << " | " << b.ownerName
                 << " | " << b.vehicleNumber
                 << " | Vehicle Type: " << b.vehicleType
				 << " | " << b.serviceDate
				 << " | Rs " << b.cost << "\n";
			any = true;
		}
	}
	if (!any) cout << "No bookings with status: " << s << "\n";
}
void filterByCost() {
	double limit; char mode;
	cout << "Enter cost limit (Rs): ";
	cin >> limit;
	cout << "Show Above (A) / Below (B)? ";
	cin >> mode; flushLine();
	bool any = false;
	for (const auto &b : bookings) {
		if ((mode=='A' || mode=='a') && b.cost > limit) {
			cout << "ID: " << b.id << "\nOwner Name: " << b.ownerName
				 << "\nVehicle Number: " << b.vehicleNumber << "\nCost: Rs " << b.cost << "\n";
			any = true;
		} else if ((mode=='B' || mode=='b') && b.cost < limit) {
			cout << "ID: " << b.id << "\nOwner Name: " << b.ownerName
				 << "\nVehicle Number: " << b.vehicleNumber << "\nCost: Rs " << b.cost << "\n";
			any = true;
		}
	}
	if (!any) cout << "No bookings matched that filter.\n";
}
void revenueReport() {
    double total = 0;
    int countCompleted = 0;
    for (const auto &b : bookings) {
        if (normalizeStatus(b.status) == "completed") {
            total += b.cost;
            ++countCompleted;
        }
    }
    cout << "\n\xF0\x9F\x92\xB0 Completed services: " << countCompleted
         << " | Total Revenue: Rs " << fixed << setprecision(2) << total << "\n";
}