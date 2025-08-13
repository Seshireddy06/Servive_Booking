#pragma once

#include <string>
#include <vector>

struct Booking {
	int id{};
	std::string ownerName;
	std::string phone;
	std::string email;
	std::string vehicleNumber;
	std::string engineNumber;
	std::string serviceDate;   // YYYY-MM-DD
	std::string serviceType;   // menu-based (e.g., General Service, Tyre Replacement, etc.)
	std::string timeSlot;      // e.g., "09:00-10:00"
	std::string status;        // Pending, In Service, Completed, Cancelled
	double cost{};
};

extern std::vector<Booking> bookings;
extern int bookingCounter;

