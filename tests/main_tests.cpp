#include <cassert>
#include <iostream>
#include <fstream>
#include <cstdio>
#include <string>

#include "../src/Utilities.h"
#include "../src/Booking.h"
#include "../src/Persistence.h"

using namespace std;

static void test_trim_and_normalize_status() {
	assert(trimWhitespace("  hello \t\n") == "hello");
	assert(normalizeStatus(" Pending ") == "pending");
	assert(normalizeStatus("IN SERVICE") == "in service");
}

static void test_is_valid_date() {
	assert(isValidDate("2025-01-31"));
	assert(!isValidDate("2025-02-30"));
	assert(!isValidDate("2025/01/01"));
	assert(!isValidDate(""));
}

static void test_persistence_roundtrip() {
	bookings.clear();
	bookingCounter = 1;
	const string tempPath = "bookings_test.txt";

	Booking b;
	b.id = bookingCounter++;
	b.ownerName = "Alice";
	b.phone = "123";
	b.email = "a@x.com";
	b.vehicleNumber = "KA01AB1234";
	b.engineNumber = "EN001";
	b.serviceDate = "2025-01-31";
	b.serviceType = "General Service";
	b.timeSlot = "09:00-10:00";
	b.status = "Completed";
	b.cost = 2000.0;
	bookings.push_back(b);

	saveToFile(tempPath);
	bookings.clear();
	bookingCounter = 1;
	loadFromFile(tempPath);

	assert(bookings.size() == 1);
	const Booking &r = bookings[0];
	assert(r.ownerName == "Alice");
	assert(r.vehicleNumber == "KA01AB1234");
	assert(r.engineNumber == "EN001");
	assert(r.serviceDate == "2025-01-31");
	assert(r.status == "Completed");
	assert(r.cost == 2000.0);

	remove(tempPath.c_str());
}

int main() {
	test_trim_and_normalize_status();
	test_is_valid_date();
	test_persistence_roundtrip();
	cout << "All tests passed\n";
	return 0;
}


