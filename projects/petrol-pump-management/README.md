# Advanced Petrol Pump Management System

A C++ console application concept for learning how fuel station records can be managed digitally.

![Project cover](../../assets/petrol-pump-cover.svg)

![System workflow](../../assets/system-workflow.svg)

## Features
- Admin login with a three-attempt limit
- Petrol and diesel stock tracking
- Fuel price updates and low-stock alerts
- Fuel sale calculations and receipt generation
- Transaction IDs and transaction search
- Daily, monthly, and total sales summaries
- Employee and customer record management
- Expense records and estimated sales-minus-expenses balance
- Persistent local text-file storage

## Technology
- C++ and standard library
- C++11 or later (C++17 recommended)
- Text files for local persistence

## Build
```bash
g++ -std=c++17 -Wall -Wextra -pedantic Advanced_Petrol_Pump_Management_System.cpp -o petrol_pump
./petrol_pump
```

## Important notes
This is an educational prototype, not production-ready fuel-station software. The dashboard artwork is illustrative; any values shown in the visual are mockup values, not live program output. Plain text files are not secure storage for sensitive business data.
