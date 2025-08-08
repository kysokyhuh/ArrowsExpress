# Arrows Express 🚍

A **C-based embarkation management system** for Arrows Express Line that tracks shuttle trips, manages passenger information, and prioritizes boarding based on passenger priority groups.

## 📌 Features

- **Trip Management**  
  - View and select available shuttle routes  
  - Track trip numbers, embarkation points, and drop-off locations  

- **Passenger Management**  
  - Store passenger first/last name, ID number, and priority group  
  - Record embarkation date and other trip details  

- **Priority Boarding**  
  - Assign passengers to priority groups for boarding order  
  - Handle regular and special priority passengers efficiently  

- **Data Validation**  
  - Input validation for passenger and trip details  
  - Prevents invalid entries and ensures data integrity  

- **User-Friendly Menu**  
  - Easy navigation for booking, viewing, and managing trips  

## 🛠 Tech Stack

- **Language**: C (C99 standard)  
- **Build Tool**: Makefile  
- **Compilation Flags**:  
  - `-Wall -Wextra -Wpedantic -Wshadow -Wconversion -O2`  
  - Includes dependency generation with `-MMD -MP`

## 📂 File Structure

ArrowsExpress/
│── src/
│ ├── main.c # Entry point and main menu
│ ├── trips.c # Trip management functions
│ ├── passenger.c # Passenger management functions
│ ├── validate.c # Input validation
│ ├── io.c # Input/Output helpers
│── include/ # Header files
│── Makefile # Build automation


## 🚀 How to Run

```bash
# 1. Clone the repository
git clone https://github.com/kysokyhuh/ArrowsExpress.git
cd ArrowsExpress

# 2. Compile the program
make

# 3. Run the executable
./arrows_express

# 4. Clean build files
make clean
