## VehicleServiceBooking

A simple C++ console application for managing vehicle service slot bookings with persistence to a text file.

### Features

- Add, modify, cancel, and search bookings
- Sort bookings by date
- View all bookings
- Update booking status
- View upcoming services (next 7 days)
- Filter bookings by status or by cost (above/below)
- Revenue report from completed services

### Project Structure

```
  

### Build (Windows using g++)

```powershell
# From repo root
g++ -std=c++17 -O2 -Isrc src/main.cpp src/Utilities.cpp src/Persistence.cpp src/CoreFeatures.cpp -o VehicleServiceBooking.exe


```

Run:

```powershell
./VehicleServiceBooking.exe
```

### Run unit tests (no framework)

```powershell
g++ -std=c++17 -O2 -Isrc tests/main_tests.cpp src/Utilities.cpp src/Persistence.cpp -o tests.exe
./tests.exe
```

### Notes

- Data is stored in `bookings.txt` at the project root.
- Date format expected: `YYYY-MM-DD`.
- This project uses only the C++ standard library.

