#pragma once

#include <string>
#include <vector>

/**
 * @brief Represents a vehicle service booking with all customer and service details
 * 
 * This struct contains all information needed for a vehicle service booking,
 * including customer details, vehicle information, service specifications,
 * and booking status. All string fields are stored as UTF-8 encoded strings.
 */
struct Booking {
    /** @brief Unique identifier for the booking (auto-incremented) */
    int id{};
    
    /** @brief Full name of the vehicle owner (required, non-empty) */
    std::string ownerName;
    
    /** @brief Contact phone number for the owner */
    std::string phone;
    
    /** @brief Email address for the owner */
    std::string email;
    
    /** @brief Vehicle registration number (required, non-empty) */
    std::string vehicleNumber;
    
    /** @brief Vehicle type ("2-Wheeler" or "4-Wheeler") */
    std::string vehicleType;
    
    /** @brief Service date in YYYY-MM-DD format (required, validated) */
    std::string serviceDate;
    
    /** @brief Type of service requested (e.g., "General Service", "Tyre Replacement") */
    std::string serviceType;
    
    /** @brief Time slot for the service (e.g., "09:00-10:00") */
    std::string timeSlot;
    
    /** @brief Current status of the booking ("Pending", "In Service", "Completed", "Cancelled") */
    std::string status;
    
    /** @brief Estimated or actual cost of the service in Rupees */
    double cost{};
};

/** @brief Global vector containing all booking records in memory */
extern std::vector<Booking> bookings;

/** @brief Counter for generating unique booking IDs */
extern int bookingCounter;

