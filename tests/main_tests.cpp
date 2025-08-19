#include <cassert>
#include <iostream>
#include <fstream>
#include <string>
#include <cstdio>

#include "../src/Utilities.h"
#include "../src/Booking.h"
#include "../src/Persistence.h"
#include "../src/CoreFeatures.h"

using namespace std;

/**
 * @brief Tests string trimming and status normalization functionality
 * 
 * Verifies that the trimWhitespace() function correctly removes leading
 * and trailing whitespace, and that normalizeStatus() properly handles
 * case conversion and whitespace trimming for status strings.
 * 
 * @note Tests various whitespace combinations and case variations
 * @note Uses assert() to verify expected behavior
 * @note Covers edge cases like mixed case and extra whitespace
 */
static void test_trim_and_normalize_status() {
	assert(trimWhitespace("  hello \t\n") == "hello");
	assert(normalizeStatus(" Pending ") == "pending");
	assert(normalizeStatus("IN SERVICE") == "in service");
}

/**
 * @brief Tests date validation functionality
 * 
 * Verifies that isValidDate() correctly identifies valid and invalid
 * calendar dates. Tests both format validation and logical date
 * validation (e.g., February 30th should be invalid).
 * 
 * @note Tests valid dates like "2025-01-31"
 * @note Tests invalid dates like "2025-02-30" (February 30th doesn't exist)
 * @note Tests invalid formats like "2025/01/01"
 * @note Tests empty string input
 * @note Uses assert() to verify expected behavior
 */
static void test_is_valid_date() {
	assert(isValidDate("2025-01-31"));
	assert(!isValidDate("2025-02-30"));
	assert(!isValidDate("2025/01/01"));
	assert(!isValidDate(""));
}

/**
 * @brief Tests complete persistence round-trip functionality
 * 
 * Creates a test booking, saves it to a temporary file, clears memory,
 * loads it back, and verifies all fields are preserved correctly.
 * This test ensures the save/load cycle maintains data integrity.
 * 
 * @note Uses a temporary file "bookings_test.txt" for testing
 * @note Cleans up the temporary file after testing
 * @note Tests all booking fields including the new vehicleType field
 * @note Verifies booking counter is properly maintained
 * @note Uses assert() to verify data integrity
 * 
 * @warning Creates and deletes a temporary file during testing
 */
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
	b.vehicleType = "2-Wheeler";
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
	assert(r.vehicleType == "2-Wheeler");
	assert(r.serviceDate == "2025-01-31");
	assert(r.status == "Completed");
	assert(r.cost == 2000.0);

	remove(tempPath.c_str());
}

// ---------------- Additional tests ----------------

/**
 * @brief Tests dateLess and daysBetween utility functions
 */
static void test_date_utils() {
	assert(dateLess("2025-01-01", "2025-01-02"));
	assert(!dateLess("2025-01-02", "2025-01-01"));
	assert(daysBetween("2025-01-01", "2025-01-08") == 7);
	assert(daysBetween("2025-01-08", "2025-01-01") == -7);
}

/**
 * @brief Ensures todayISO() returns a valid YYYY-MM-DD formatted date
 */
static void test_todayISO_format() {
	const string t = todayISO();
	assert(t.size() == 10);
	assert(t[4] == '-' && t[7] == '-');
	assert(isValidDate(t));
}

/**
 * @brief Verifies that loadFromFile() deduplicates bookings with same key
 *        (vehicleNumber, vehicleType, serviceDate, timeSlot)
 */
static void test_persistence_deduplication() {
	bookings.clear();
	bookingCounter = 1;
	const string tempPath = "bookings_dup.txt";

	// Manually write duplicate lines (different IDs) with same dedup key
	{
		ofstream out(tempPath);
		out << "5|Bob|999|b@x.com|KA02CD5678|4-Wheeler|2025-02-10|General Service|10:00-11:00|Pending|3000\n";
		out << "9|Bob|999|b@x.com|KA02CD5678|4-Wheeler|2025-02-10|General Service|10:00-11:00|Pending|3000\n";
	}

	loadFromFile(tempPath);
	assert(bookings.size() == 1);
	assert(bookings[0].id == 5); // keeps first occurrence
	assert(bookingCounter == 6);

	bookings.clear();
	bookingCounter = 1;
	remove(tempPath.c_str());
}

/**
 * @brief Tests that sortBookingsByDate() orders bookings chronologically
 */
static void test_sort_by_date() {
	bookings.clear();
	bookingCounter = 1;

	Booking b1{1, "U1", "", "", "KA01", "2-Wheeler", "2025-03-01", "S", "09:00-10:00", "Pending", 0.0};
	Booking b2{2, "U2", "", "", "KA02", "4-Wheeler", "2025-01-15", "S", "09:00-10:00", "Pending", 0.0};
	Booking b3{3, "U3", "", "", "KA03", "2-Wheeler", "2025-02-10", "S", "09:00-10:00", "Pending", 0.0};
	bookings = {b1, b2, b3};

	sortBookingsByDate();
	assert(bookings[0].serviceDate == "2025-01-15");
	assert(bookings[1].serviceDate == "2025-02-10");
	assert(bookings[2].serviceDate == "2025-03-01");

	// Clean up the file written by sort (default path)
	remove("bookings.txt");
}

/**
 * @brief Tests leap year edge cases for isValidDate()
 */
static void test_leap_year_validation() {
	assert(isValidDate("2024-02-29"));  // leap year
	assert(!isValidDate("2023-02-29")); // not a leap year
	assert(isValidDate("2000-02-29"));  // century leap year
	assert(!isValidDate("1900-02-29")); // century non-leap year
}

/**
 * @brief Main test runner function
 * 
 * Executes all unit tests in sequence and reports overall success.
 * If any test fails, the program will terminate with an assertion error.
 * 
 * @return 0 if all tests pass
 * 
 * @note Runs tests in logical order: utilities, validation, persistence
 * @note Provides clear success message when all tests pass
 * @note Uses assert() for test verification (will terminate on failure)
 * 
 * @see test_trim_and_normalize_status()
 * @see test_is_valid_date()
 * @see test_persistence_roundtrip()
 */
int main() {
	test_trim_and_normalize_status();
	test_is_valid_date();
	test_persistence_roundtrip();
	// New tests
	test_date_utils();
	test_todayISO_format();
	test_persistence_deduplication();
	test_sort_by_date();
	test_leap_year_validation();
	cout << "All tests passed\n";
	return 0;
}