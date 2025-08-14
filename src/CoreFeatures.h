#pragma once

/**
 * @brief Adds a new vehicle service booking with full validation
 * 
 * Prompts user for all booking details including owner name, vehicle information,
 * service date, type, and time slot. Performs comprehensive validation:
 * - Owner name, vehicle number, and engine number cannot be empty
 * - Service date must be a valid calendar date in YYYY-MM-DD format
 * - Prevents duplicate bookings for same vehicle/engine/date/slot combination
 * 
 * @note Automatically assigns a unique booking ID
 * @note Sets initial status to "Pending"
 * @note Saves booking to persistent storage immediately
 * @note Displays confirmation with all booking details
 */
void addBooking();

/**
 * @brief Modifies an existing booking by ID
 * 
 * Allows selective updates to booking fields. User can choose which
 * fields to modify while keeping others unchanged. Validates all input:
 * - Date changes are validated for calendar correctness
 * - Phone and email are trimmed of whitespace
 * - Service type and time slot can be changed via menus
 * 
 * @note Prompts for booking ID to modify
 * @note Shows current values in brackets for reference
 * @note Saves changes to persistent storage immediately
 * @note Provides feedback on successful update or if booking not found
 */
void modifyBooking();

/**
 * @brief Permanently removes a booking from the system
 * 
 * Deletes a booking by its unique ID. The booking is completely
 * removed from memory and persistent storage.
 * 
 * @note Prompts for booking ID to cancel
 * @note Provides confirmation of successful deletion
 * @note Reports if booking ID is not found
 * @note Saves changes to persistent storage immediately
 */
void cancelBooking();

/**
 * @brief Searches for bookings by vehicle number or booking ID
 * 
 * Provides two search methods:
 * 1. By vehicle registration number (exact match)
 * 2. By booking ID (exact match)
 * 
 * Displays detailed information for found bookings including
 * all relevant fields in a formatted output.
 * 
 * @note Prompts user to choose search method
 * @note Shows comprehensive booking details for matches
 * @note Reports if no bookings match the search criteria
 */
void searchBooking();

/**
 * @brief Sorts all bookings chronologically by service date
 * 
 * Reorders the in-memory booking list so that bookings are
 * arranged from earliest to latest service date. The sorted
 * order is immediately saved to persistent storage.
 * 
 * @note Uses stable sorting algorithm
 * @note Saves sorted order to file automatically
 * @note Provides confirmation of successful sorting
 */
void sortBookingsByDate();

/**
 * @brief Displays all bookings in the system
 * 
 * Shows a comprehensive list of all bookings with detailed
 * information including owner, vehicle, service details, and status.
 * Each booking is displayed in a formatted, easy-to-read layout.
 * 
 * @note Shows "No bookings found" if system is empty
 * @note Displays all booking fields in organized format
 * @note Includes engine number and cost information
 */
void viewAllBookings();

/**
 * @brief Updates the status of a specific booking
 * 
 * Allows changing the booking status to any of the valid states:
 * "Pending", "In Service", "Completed", or "Cancelled".
 * 
 * @note Prompts for booking ID to update
 * @note Accepts any status string (no validation on status values)
 * @note Saves status change to persistent storage immediately
 * @note Reports success or if booking not found
 */
void updateStatus();

/**
 * @brief Shows upcoming services scheduled within the next 7 days
 * 
 * Filters and displays bookings that are scheduled to occur
 * within the next 7 days from today's date. Shows how many
 * days until each service is due.
 * 
 * @note Uses current system date as reference
 * @note Includes services scheduled for today (0 days)
 * @note Shows "No upcoming services" if none found
 * @note Displays day count until service for each booking
 */
void viewUpcomingServices();

/**
 * @brief Filters bookings by their current status
 * 
 * Shows all bookings that match a specific status. Uses
 * case-insensitive and whitespace-tolerant matching for
 * robust user experience.
 * 
 * @param status The status to filter by (e.g., "Pending", "completed", " IN SERVICE ")
 * 
 * @note Normalizes both input and stored statuses for comparison
 * @note Shows compact booking information for matches
 * @note Reports if no bookings match the specified status
 * @note Displays ID, owner, vehicle, engine, date, and cost for each match
 */
void filterByStatus();

/**
 * @brief Filters bookings by cost threshold
 * 
 * Shows bookings with costs above or below a specified amount.
 * User can choose to see expensive services (above threshold)
 * or affordable services (below threshold).
 * 
 * @note Prompts for cost limit in Rupees
 * @note Allows choice between Above (A) or Below (B) threshold
 * @note Shows compact booking information for matches
 * @note Reports if no bookings match the cost criteria
 * @note Displays ID, owner, vehicle, and cost for each match
 */
void filterByCost();

/**
 * @brief Calculates and displays revenue from completed services
 * 
 * Sums up the total revenue from all bookings with "Completed" status.
 * Uses case-insensitive status matching for accuracy.
 * 
 * @note Only counts bookings with status "Completed" (case-insensitive)
 * @note Shows both count of completed services and total revenue
 * @note Displays revenue in Rupees with 2 decimal places
 * @note Shows 0 if no completed services exist
 */
void revenueReport();

