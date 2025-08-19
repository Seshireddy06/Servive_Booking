#pragma once

#include <string>
#include <utility>
#include <ctime>

using namespace std;

/**
 * @brief Clears the input buffer after numeric input to prevent mixing with getline
 * 
 * This function is essential when mixing cin >> with getline() to avoid
 * input synchronization issues. It discards any remaining characters
 * in the input buffer including the newline character.
 */
void flushLine();

/**
 * @brief Parses a date string in YYYY-MM-DD format to a tm structure
 * 
 * @param dateStr The date string to parse (e.g., "2025-01-31")
 * @return tm structure with parsed date components
 * 
 * @note Uses both get_time and sscanf fallback for compatibility
 * @note Returns empty tm structure if parsing fails
 */
std::tm stringToDate(const std::string &dateStr);

/**
 * @brief Converts a date string to time_t for date comparisons
 * 
 * @param dateStr Date string in YYYY-MM-DD format
 * @return time_t representing midnight of the given date
 * 
 * @note Returns -1 if date parsing fails
 * @note Useful for date arithmetic and comparisons
 */
std::time_t toTimeT(const std::string &dateStr);

/**
 * @brief Compares two date strings to determine if first is earlier than second
 * 
 * @param a First date string in YYYY-MM-DD format
 * @param b Second date string in YYYY-MM-DD format
 * @return true if a is earlier than b, false otherwise
 * 
 * @note Both dates must be in valid YYYY-MM-DD format
 */
bool dateLess(const std::string &a, const std::string &b);

/**
 * @brief Calculates the number of days between two dates
 * 
 * @param fromDate Starting date in YYYY-MM-DD format
 * @param toDate Ending date in YYYY-MM-DD format
 * @return Number of days between dates (can be negative if fromDate > toDate)
 * 
 * @note Uses difftime for accurate day calculation
 */
int daysBetween(const std::string &fromDate, const std::string &toDate);

/**
 * @brief Gets today's date in YYYY-MM-DD format
 * 
 * @return Current date as a string in ISO format
 * 
 * @note Uses local time zone
 */
std::string todayISO();

/**
 * @brief Interactive menu for selecting vehicle type
 * 
 * Presents a simple menu to choose between 2-wheeler and 4-wheeler
 * vehicle types and returns the selected type as a string.
 * 
 * @return Selected vehicle type string ("2-Wheeler" or "4-Wheeler")
 * 
 * @note Defaults to "2-Wheeler" for invalid choices
 */
std::string chooseVehicleType();

/**
 * @brief Interactive menu for selecting service type and cost
 * 
 * Presents a menu of predefined service types with their costs
 * and allows custom service type entry. Returns both the service
 * type name and its associated cost.
 * 
 * @return Pair containing service type string and cost in Rupees
 * 
 * @note Available services: General Service (2000), Tyre Replacement (5000),
 *       Engine Check (3500), Body Dent Work (8000), Oil Change (1500),
 *       Brake Check (1200), or custom service
 */
std::pair<std::string,double> chooseServiceType();

/**
 * @brief Interactive menu for selecting time slot
 * 
 * Presents available time slots and returns the selected slot
 * in canonical format (e.g., "09:00-10:00").
 * 
 * @return Selected time slot string
 * 
 * @note Available slots: 09:00-10:00, 10:00-11:00, 11:00-12:00,
 *       14:00-15:00, 15:00-16:00
 */
std::string chooseTimeSlot();

// Validation & text helpers (exposed for unit tests)

/**
 * @brief Removes leading and trailing whitespace from a string
 * 
 * @param input The string to trim
 * @return Trimmed string with whitespace removed from both ends
 * 
 * @note Handles all types of whitespace: space, tab, newline, carriage return, form feed, vertical tab
 */
std::string trimWhitespace(const std::string &input);

/**
 * @brief Converts a string to lowercase
 * 
 * @param s The string to convert
 * @return Lowercase version of the input string
 * 
 * @note Uses std::transform with tolower for locale-aware conversion
 */
std::string toLowercase(std::string s);

/**
 * @brief Normalizes a status string for case-insensitive comparison
 * 
 * @param s The status string to normalize
 * @return Normalized status string (trimmed and lowercase)
 * 
 * @note Used for robust status matching regardless of user input format
 */
std::string normalizeStatus(const std::string &s);

/**
 * @brief Validates if a string represents a valid calendar date
 * 
 * @param dateStr Date string to validate in YYYY-MM-DD format
 * @return true if the date is valid and exists in calendar, false otherwise
 * 
 * @note Checks format, parses date, and verifies it's a real calendar date
 * @note Rejects invalid dates like 2025-02-30 (February 30th doesn't exist)
 */
bool isValidDate(const std::string &dateStr);

