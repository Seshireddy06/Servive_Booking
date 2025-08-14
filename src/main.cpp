#include <iostream>

#include "Utilities.h"
#include "Persistence.h"
#include "CoreFeatures.h"

using namespace std;

/**
 * @brief Main entry point for the Vehicle Service Booking System
 * 
 * Initializes the application by loading existing booking data from persistent
 * storage, then presents an interactive menu-driven interface for managing
 * vehicle service bookings. The application runs continuously until the user
 * chooses to exit.
 * 
 * @return 0 on successful completion
 * 
 * @note Loads bookings from "bookings.txt" on startup
 * @note Provides 12 menu options for different booking operations
 * @note Handles invalid menu choices gracefully
 * @note Uses flushLine() to safely mix numeric and string input
 * @note Automatically saves data changes to persistent storage
 * 
 * @see addBooking()
 * @see modifyBooking()
 * @see cancelBooking()
 * @see searchBooking()
 * @see sortBookingsByDate()
 * @see viewAllBookings()
 * @see updateStatus()
 * @see viewUpcomingServices()
 * @see filterByStatus()
 * @see filterByCost()
 * @see revenueReport()
 */
int main() {
	loadFromFile();
	int choice;
	do {
		cout << "\n=== Vehicle Service Booking System ===\n";
		cout << "1.  Add Booking\n";
		cout << "2.  Modify Booking\n";
		cout << "3.  Cancel Booking\n";
		cout << "4.  Search Booking\n";
		cout << "5.  Sort Bookings by Date\n";
		cout << "6.  View All Bookings\n";
		cout << "7.  Update Booking Status\n";
		cout << "8.  View Upcoming Services (Next 7 Days)\n";
		cout << "9.  Filter Bookings by Status\n";
		cout << "10. Filter Bookings by Cost\n";
		cout << "11. Revenue Report\n";
		cout << "12. Exit\n";
		cout << "Enter choice: ";
		if (!(cin >> choice)) return 0;
		flushLine();

		switch (choice) {
			case 1:  addBooking(); break;
			case 2:  modifyBooking(); break;
			case 3:  cancelBooking(); break;
			case 4:  searchBooking(); break;
			case 5:  sortBookingsByDate(); break;
			case 6:  viewAllBookings(); break;
			case 7:  updateStatus(); break;
			case 8:  viewUpcomingServices(); break;
			case 9:  filterByStatus(); break;
			case 10: filterByCost(); break;
			case 11: revenueReport(); break;
			case 12: cout << "Exiting...\n"; break;
			default: cout << "Invalid choice!\n";
		}
	} while (choice != 12);

	return 0;
}

