#pragma once

#include <string>

/**
 * @brief Saves all booking records to a text file
 * 
 * Writes all bookings from memory to a pipe-delimited text file.
 * Each booking is written as a single line with fields separated by '|'.
 * File format: id|owner|phone|email|vehicle|engine|date|type|slot|status|cost
 * 
 * @param path File path where bookings will be saved (default: "bookings.txt")
 * 
 * @note Creates the file if it doesn't exist, overwrites if it does
 * @note Uses UTF-8 encoding for text fields
 * @note Automatically handles file I/O errors gracefully
 */
void saveToFile(const std::string &path = "bookings.txt");

/**
 * @brief Loads booking records from a text file into memory
 * 
 * Reads booking data from a pipe-delimited text file and populates
 * the global bookings vector. Also updates the booking counter to
 * ensure new bookings get unique IDs.
 * 
 * @param path File path to load bookings from (default: "bookings.txt")
 * 
 * @note Silently skips malformed lines that don't have exactly 11 fields
 * @note Automatically deduplicates bookings based on vehicle/engine/date/slot
 * @note Updates bookingCounter to the highest ID + 1
 * @note Does nothing if file doesn't exist or can't be opened
 */
void loadFromFile(const std::string &path = "bookings.txt");

