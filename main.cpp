/*
 * Project: Smart Parking Management System
 * Course: CS-210: Programming Methodologies (2026-2027, First Semester)
 * Description: Console-based C++ application to manage parking spaces, vehicles,
 *              and parking sessions with automatic fee calculation and file persistence.
 * Concepts Used: Variables, Expressions, Selection (if/else, switch), Loops (for, while, do-while),
 *                Functions (pass by value & reference), Arrays, Structures (struct), Strings, and File I/O (fstream).
 */

#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;

// Global Constants
const int MAX_RECORDS = 100;
const double REGULAR_RATE_PER_HOUR = 5.0;   // 5 SAR per hour
const double VIP_RATE_PER_HOUR = 10.0;      // 10 SAR per hour
const double ELECTRIC_RATE_PER_HOUR = 8.0;  // 8 SAR per hour

const string SPACES_FILE = "parking_spaces.txt";
const string VEHICLES_FILE = "vehicles.txt";
const string SESSIONS_FILE = "parking_sessions.txt";

// Data Structures
struct ParkingSpace {
    int spaceNumber;
    int floor;
    string type;    // "Regular", "VIP", "Electric"
    string status;  // "Available", "Occupied"
};

struct Vehicle {
    string plateNumber;
    string type;    // "Sedan", "SUV", "Motorcycle", "Truck"
    string ownerName;
};

struct ParkingSession {
    int sessionID;
    string plateNumber;
    int spaceNumber;
    int entryHour;  // 0 to 23 (24-hour format)
    int exitHour;   // -1 if still parked, 0 to 23 if exited
    double fee;
    string status;  // "Active", "Completed"
};

// Function Prototypes
void loadAllData(ParkingSpace spaces[], int &spaceCount,
                 Vehicle vehicles[], int &vehicleCount,
                 ParkingSession sessions[], int &sessionCount);
void saveAllData(const ParkingSpace spaces[], int spaceCount,
                 const Vehicle vehicles[], int vehicleCount,
                 const ParkingSession sessions[], int sessionCount);

void displayMainMenu();
int getValidatedInt(string prompt, int minVal, int maxVal);
string getValidatedNonEmptyString(string prompt);

// Search Helper Functions
int findSpaceIndex(const ParkingSpace spaces[], int spaceCount, int spaceNumber);
int findVehicleIndex(const Vehicle vehicles[], int vehicleCount, string plateNumber);
int findActiveSessionByPlate(const ParkingSession sessions[], int sessionCount, string plateNumber);
int findSessionIndexByID(const ParkingSession sessions[], int sessionCount, int sessionID);

// Core Functional Modules
void addParkingSpace(ParkingSpace spaces[], int &spaceCount);
void addVehicle(Vehicle vehicles[], int &vehicleCount);
void assignVehicleAndEntry(ParkingSpace spaces[], int spaceCount,
                           Vehicle vehicles[], int &vehicleCount,
                           ParkingSession sessions[], int &sessionCount);
double calculateParkingFee(int entryHour, int exitHour, string spaceType);
void recordVehicleExitAndRelease(ParkingSpace spaces[], int spaceCount,
                                 ParkingSession sessions[], int sessionCount);
void updateRecords(ParkingSpace spaces[], int spaceCount,
                   Vehicle vehicles[], int vehicleCount);
void deleteRecords(ParkingSpace spaces[], int &spaceCount,
                   Vehicle vehicles[], int &vehicleCount,
                   ParkingSession sessions[], int &sessionCount);
void showAvailableParkingSpaces(const ParkingSpace spaces[], int spaceCount);
void searchVehiclesOrSessions(const Vehicle vehicles[], int vehicleCount,
                              const ParkingSession sessions[], int sessionCount);
void displayAllReports(const ParkingSpace spaces[], int spaceCount,
                       const Vehicle vehicles[], int vehicleCount,
                       const ParkingSession sessions[], int sessionCount);

int main() {
    ParkingSpace spaces[MAX_RECORDS];
    Vehicle vehicles[MAX_RECORDS];
    ParkingSession sessions[MAX_RECORDS];

    int spaceCount = 0;
    int vehicleCount = 0;
    int sessionCount = 0;

    // Load existing records from files at startup
    loadAllData(spaces, spaceCount, vehicles, vehicleCount, sessions, sessionCount);

    int choice;
    do {
        displayMainMenu();
        choice = getValidatedInt("Enter your choice (1-10): ", 1, 10);

        switch (choice) {
            case 1:
                addParkingSpace(spaces, spaceCount);
                saveAllData(spaces, spaceCount, vehicles, vehicleCount, sessions, sessionCount);
                break;
            case 2:
                addVehicle(vehicles, vehicleCount);
                saveAllData(spaces, spaceCount, vehicles, vehicleCount, sessions, sessionCount);
                break;
            case 3:
                assignVehicleAndEntry(spaces, spaceCount, vehicles, vehicleCount, sessions, sessionCount);
                saveAllData(spaces, spaceCount, vehicles, vehicleCount, sessions, sessionCount);
                break;
            case 4:
                recordVehicleExitAndRelease(spaces, spaceCount, sessions, sessionCount);
                saveAllData(spaces, spaceCount, vehicles, vehicleCount, sessions, sessionCount);
                break;
            case 5:
                updateRecords(spaces, spaceCount, vehicles, vehicleCount);
                saveAllData(spaces, spaceCount, vehicles, vehicleCount, sessions, sessionCount);
                break;
            case 6:
                deleteRecords(spaces, spaceCount, vehicles, vehicleCount, sessions, sessionCount);
                saveAllData(spaces, spaceCount, vehicles, vehicleCount, sessions, sessionCount);
                break;
            case 7:
                showAvailableParkingSpaces(spaces, spaceCount);
                break;
            case 8:
                searchVehiclesOrSessions(vehicles, vehicleCount, sessions, sessionCount);
                break;
            case 9:
                displayAllReports(spaces, spaceCount, vehicles, vehicleCount, sessions, sessionCount);
                break;
            case 10:
                saveAllData(spaces, spaceCount, vehicles, vehicleCount, sessions, sessionCount);
                cout << "\nAll records saved successfully. Exiting Smart Parking System. Goodbye!\n";
                break;
        }
    } while (choice != 10);

    return 0;
}

// ==================== MENU & INPUT VALIDATION ====================

void displayMainMenu() {
    cout << "\n======================================================\n";
    cout << "          SMART PARKING MANAGEMENT SYSTEM             \n";
    cout << "======================================================\n";
    cout << " 1. Add New Parking Space\n";
    cout << " 2. Add New Vehicle\n";
    cout << " 3. Assign Vehicle to Space (Record Entry)\n";
    cout << " 4. Record Vehicle Exit & Release Space (Calculate Fee)\n";
    cout << " 5. Update Space or Vehicle Records\n";
    cout << " 6. Delete Records (Space / Vehicle / Session)\n";
    cout << " 7. Show Available Parking Spaces\n";
    cout << " 8. Search for Vehicles or Parking Sessions\n";
    cout << " 9. Display Full System Summary & Reports\n";
    cout << "10. Save & Exit\n";
    cout << "======================================================\n";
}

int getValidatedInt(string prompt, int minVal, int maxVal) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minVal && value <= maxVal) {
            cin.ignore(10000, '\n');
            return value;
        }
        cout << "Invalid input! Please enter a valid number between "
             << minVal << " and " << maxVal << ".\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

string getValidatedNonEmptyString(string prompt) {
    string input;
    while (true) {
        cout << prompt;
        getline(cin, input);
        if (!input.empty()) {
            return input;
        }
        cout << "Input cannot be empty. Please try again.\n";
    }
}

// ==================== SEARCH HELPER FUNCTIONS ====================

int findSpaceIndex(const ParkingSpace spaces[], int spaceCount, int spaceNumber) {
    for (int i = 0; i < spaceCount; i++) {
        if (spaces[i].spaceNumber == spaceNumber) {
            return i;
        }
    }
    return -1;
}

int findVehicleIndex(const Vehicle vehicles[], int vehicleCount, string plateNumber) {
    for (int i = 0; i < vehicleCount; i++) {
        if (vehicles[i].plateNumber == plateNumber) {
            return i;
        }
    }
    return -1;
}

int findActiveSessionByPlate(const ParkingSession sessions[], int sessionCount, string plateNumber) {
    for (int i = 0; i < sessionCount; i++) {
        if (sessions[i].plateNumber == plateNumber && sessions[i].status == "Active") {
            return i;
        }
    }
    return -1;
}

int findSessionIndexByID(const ParkingSession sessions[], int sessionCount, int sessionID) {
    for (int i = 0; i < sessionCount; i++) {
        if (sessions[i].sessionID == sessionID) {
            return i;
        }
    }
    return -1;
}

// ==================== CORE FUNCTIONAL MODULES ====================

void addParkingSpace(ParkingSpace spaces[], int &spaceCount) {
    if (spaceCount >= MAX_RECORDS) {
        cout << "Error: Maximum parking space limit reached!\n";
        return;
    }

    cout << "\n--- Add New Parking Space ---\n";
    int spaceNum = getValidatedInt("Enter Space Number (1-999): ", 1, 999);

    if (findSpaceIndex(spaces, spaceCount, spaceNum) != -1) {
        cout << "Error: Parking Space #" << spaceNum << " already exists!\n";
        return;
    }

    int floorNum = getValidatedInt("Enter Floor Number (0-10): ", 0, 10);

    cout << "Select Space Type:\n";
    cout << "  1. Regular (5.00 SAR/hr)\n";
    cout << "  2. VIP (10.00 SAR/hr)\n";
    cout << "  3. Electric (8.00 SAR/hr)\n";
    int typeChoice = getValidatedInt("Choice (1-3): ", 1, 3);

    string spaceType;
    if (typeChoice == 1) spaceType = "Regular";
    else if (typeChoice == 2) spaceType = "VIP";
    else spaceType = "Electric";

    spaces[spaceCount].spaceNumber = spaceNum;
    spaces[spaceCount].floor = floorNum;
    spaces[spaceCount].type = spaceType;
    spaces[spaceCount].status = "Available";
    spaceCount++;

    cout << "Success: Parking Space #" << spaceNum << " (" << spaceType
         << ", Floor " << floorNum << ") added as Available.\n";
}

void addVehicle(Vehicle vehicles[], int &vehicleCount) {
    if (vehicleCount >= MAX_RECORDS) {
        cout << "Error: Maximum vehicle limit reached!\n";
        return;
    }

    cout << "\n--- Add New Vehicle ---\n";
    string plate = getValidatedNonEmptyString("Enter Vehicle Plate Number (e.g., ABC-1234): ");

    if (findVehicleIndex(vehicles, vehicleCount, plate) != -1) {
        cout << "Error: Vehicle with plate '" << plate << "' is already registered!\n";
        return;
    }

    cout << "Select Vehicle Type:\n";
    cout << "  1. Sedan\n  2. SUV\n  3. Motorcycle\n  4. Truck\n";
    int typeChoice = getValidatedInt("Choice (1-4): ", 1, 4);

    string vType;
    switch (typeChoice) {
        case 1: vType = "Sedan"; break;
        case 2: vType = "SUV"; break;
        case 3: vType = "Motorcycle"; break;
        case 4: vType = "Truck"; break;
    }

    string owner = getValidatedNonEmptyString("Enter Owner Name: ");

    vehicles[vehicleCount].plateNumber = plate;
    vehicles[vehicleCount].type = vType;
    vehicles[vehicleCount].ownerName = owner;
    vehicleCount++;

    cout << "Success: Vehicle [" << plate << "] registered to " << owner << ".\n";
}

void assignVehicleAndEntry(ParkingSpace spaces[], int spaceCount,
                           Vehicle vehicles[], int &vehicleCount,
                           ParkingSession sessions[], int &sessionCount) {
    if (spaceCount == 0) {
        cout << "No parking spaces configured yet. Please add a parking space first.\n";
        return;
    }
    if (sessionCount >= MAX_RECORDS) {
        cout << "Error: Maximum session log capacity reached!\n";
        return;
    }

    cout << "\n--- Assign Vehicle to Parking Space (Entry) ---\n";
    showAvailableParkingSpaces(spaces, spaceCount);

    int spaceNum = getValidatedInt("Enter Space Number to assign: ", 1, 999);
    int sIdx = findSpaceIndex(spaces, spaceCount, spaceNum);

    if (sIdx == -1) {
        cout << "Error: Parking Space #" << spaceNum << " does not exist.\n";
        return;
    }
    if (spaces[sIdx].status != "Available") {
        cout << "Error: Parking Space #" << spaceNum << " is currently Occupied!\n";
        return;
    }

    string plate = getValidatedNonEmptyString("Enter Vehicle Plate Number: ");
    if (findActiveSessionByPlate(sessions, sessionCount, plate) != -1) {
        cout << "Error: Vehicle [" << plate << "] is already parked in an active session!\n";
        return;
    }

    // Automatically register vehicle if not found in registry
    if (findVehicleIndex(vehicles, vehicleCount, plate) == -1) {
        cout << "Vehicle not found in registry. Quick-registering vehicle...\n";
        if (vehicleCount < MAX_RECORDS) {
            string owner = getValidatedNonEmptyString("Enter Owner Name: ");
            vehicles[vehicleCount].plateNumber = plate;
            vehicles[vehicleCount].type = "Sedan";
            vehicles[vehicleCount].ownerName = owner;
            vehicleCount++;
        }
    }

    int entryHour = getValidatedInt("Enter Entry Hour (0 - 23): ", 0, 23);

    int nextID = (sessionCount == 0) ? 1001 : (sessions[sessionCount - 1].sessionID + 1);

    sessions[sessionCount].sessionID = nextID;
    sessions[sessionCount].plateNumber = plate;
    sessions[sessionCount].spaceNumber = spaceNum;
    sessions[sessionCount].entryHour = entryHour;
    sessions[sessionCount].exitHour = -1;
    sessions[sessionCount].fee = 0.0;
    sessions[sessionCount].status = "Active";
    sessionCount++;

    spaces[sIdx].status = "Occupied";

    cout << "Success: Session #" << nextID << " started. Vehicle [" << plate
         << "] parked in Space #" << spaceNum << " at " << entryHour << ":00.\n";
}

double calculateParkingFee(int entryHour, int exitHour, string spaceType) {
    int duration = exitHour - entryHour;
    if (duration <= 0) {
        // Handles overnight parking or minimum 1-hour charge
        duration = (exitHour == entryHour) ? 1 : (24 - entryHour + exitHour);
    }

    double hourlyRate = REGULAR_RATE_PER_HOUR;
    if (spaceType == "VIP") {
        hourlyRate = VIP_RATE_PER_HOUR;
    } else if (spaceType == "Electric") {
        hourlyRate = ELECTRIC_RATE_PER_HOUR;
    }

    return duration * hourlyRate;
}

void recordVehicleExitAndRelease(ParkingSpace spaces[], int spaceCount,
                                 ParkingSession sessions[], int sessionCount) {
    cout << "\n--- Record Vehicle Exit & Release Space ---\n";
    string plate = getValidatedNonEmptyString("Enter Exiting Vehicle Plate Number: ");

    int sessIdx = findActiveSessionByPlate(sessions, sessionCount, plate);
    if (sessIdx == -1) {
        cout << "Error: No active parking session found for plate [" << plate << "].\n";
        return;
    }

    int exitHour = getValidatedInt("Enter Exit Hour (0 - 23): ", 0, 23);
    int spaceNum = sessions[sessIdx].spaceNumber;
    int sIdx = findSpaceIndex(spaces, spaceCount, spaceNum);

    string spaceType = (sIdx != -1) ? spaces[sIdx].type : "Regular";
    double fee = calculateParkingFee(sessions[sessIdx].entryHour, exitHour, spaceType);

    sessions[sessIdx].exitHour = exitHour;
    sessions[sessIdx].fee = fee;
    sessions[sessIdx].status = "Completed";

    if (sIdx != -1) {
        spaces[sIdx].status = "Available";
    }

    cout << fixed << setprecision(2);
    cout << "\n================ PARKING RECEIPT ================\n";
    cout << "Session ID    : " << sessions[sessIdx].sessionID << "\n";
    cout << "Plate Number  : " << plate << "\n";
    cout << "Space Number  : #" << spaceNum << " (" << spaceType << ")\n";
    cout << "Entry Hour    : " << sessions[sessIdx].entryHour << ":00\n";
    cout << "Exit Hour     : " << exitHour << ":00\n";
    cout << "Total Fee     : " << fee << " SAR\n";
    cout << "Space Status  : Released (Available)\n";
    cout << "=================================================\n";
}

void updateRecords(ParkingSpace spaces[], int spaceCount,
                   Vehicle vehicles[], int vehicleCount) {
    cout << "\n--- Update Records ---\n";
    cout << "1. Update Parking Space Details\n";
    cout << "2. Update Vehicle Details\n";
    int choice = getValidatedInt("Choose option (1-2): ", 1, 2);

    if (choice == 1) {
        int spaceNum = getValidatedInt("Enter Space Number to update: ", 1, 999);
        int idx = findSpaceIndex(spaces, spaceCount, spaceNum);
        if (idx == -1) {
            cout << "Parking Space not found.\n";
            return;
        }
        spaces[idx].floor = getValidatedInt("Enter New Floor Number (0-10): ", 0, 10);
        cout << "Select New Space Type (1. Regular, 2. VIP, 3. Electric): ";
        int tChoice = getValidatedInt("", 1, 3);
        if (tChoice == 1) spaces[idx].type = "Regular";
        else if (tChoice == 2) spaces[idx].type = "VIP";
        else spaces[idx].type = "Electric";

        cout << "Success: Parking Space #" << spaceNum << " updated.\n";
    } else {
        string plate = getValidatedNonEmptyString("Enter Vehicle Plate Number to update: ");
        int idx = findVehicleIndex(vehicles, vehicleCount, plate);
        if (idx == -1) {
            cout << "Vehicle not found.\n";
            return;
        }
        vehicles[idx].ownerName = getValidatedNonEmptyString("Enter New Owner Name: ");
        cout << "Select New Vehicle Type (1. Sedan, 2. SUV, 3. Motorcycle, 4. Truck): ";
        int tChoice = getValidatedInt("", 1, 4);
        if (tChoice == 1) vehicles[idx].type = "Sedan";
        else if (tChoice == 2) vehicles[idx].type = "SUV";
        else if (tChoice == 3) vehicles[idx].type = "Motorcycle";
        else vehicles[idx].type = "Truck";

        cout << "Success: Vehicle [" << plate << "] updated.\n";
    }
}

void deleteRecords(ParkingSpace spaces[], int &spaceCount,
                   Vehicle vehicles[], int &vehicleCount,
                   ParkingSession sessions[], int &sessionCount) {
    cout << "\n--- Delete Records ---\n";
    cout << "1. Delete Parking Space\n";
    cout << "2. Delete Vehicle\n";
    cout << "3. Delete Parking Session\n";
    int choice = getValidatedInt("Choose option (1-3): ", 1, 3);

    if (choice == 1) {
        int spaceNum = getValidatedInt("Enter Space Number to delete: ", 1, 999);
        int idx = findSpaceIndex(spaces, spaceCount, spaceNum);
        if (idx == -1) {
            cout << "Parking Space not found.\n";
            return;
        }
        if (spaces[idx].status == "Occupied") {
            cout << "Error: Cannot delete an occupied parking space! Release it first.\n";
            return;
        }
        for (int i = idx; i < spaceCount - 1; i++) {
            spaces[i] = spaces[i + 1];
        }
        spaceCount--;
        cout << "Success: Parking Space #" << spaceNum << " deleted.\n";
    } else if (choice == 2) {
        string plate = getValidatedNonEmptyString("Enter Vehicle Plate Number to delete: ");
        int idx = findVehicleIndex(vehicles, vehicleCount, plate);
        if (idx == -1) {
            cout << "Vehicle not found.\n";
            return;
        }
        if (findActiveSessionByPlate(sessions, sessionCount, plate) != -1) {
            cout << "Error: Cannot delete vehicle with an active parking session!\n";
            return;
        }
        for (int i = idx; i < vehicleCount - 1; i++) {
            vehicles[i] = vehicles[i + 1];
        }
        vehicleCount--;
        cout << "Success: Vehicle [" << plate << "] deleted.\n";
    } else {
        int sessID = getValidatedInt("Enter Session ID to delete: ", 1000, 99999);
        int idx = findSessionIndexByID(sessions, sessionCount, sessID);
        if (idx == -1) {
            cout << "Session ID not found.\n";
            return;
        }
        if (sessions[idx].status == "Active") {
            cout << "Error: Cannot delete an active session! Record vehicle exit first.\n";
            return;
        }
        for (int i = idx; i < sessionCount - 1; i++) {
            sessions[i] = sessions[i + 1];
        }
        sessionCount--;
        cout << "Success: Session #" << sessID << " deleted.\n";
    }
}

void showAvailableParkingSpaces(const ParkingSpace spaces[], int spaceCount) {
    cout << "\n--- Available Parking Spaces ---\n";
    cout << left << setw(12) << "Space #" << setw(10) << "Floor"
         << setw(15) << "Type" << setw(15) << "Status" << "\n";
    cout << "----------------------------------------------------\n";

    int availableCount = 0;
    for (int i = 0; i < spaceCount; i++) {
        if (spaces[i].status == "Available") {
            cout << left << setw(12) << spaces[i].spaceNumber
                 << setw(10) << spaces[i].floor
                 << setw(15) << spaces[i].type
                 << setw(15) << spaces[i].status << "\n";
            availableCount++;
        }
    }
    if (availableCount == 0) {
        cout << "No available parking spaces at the moment.\n";
    } else {
        cout << "Total Available Spaces: " << availableCount << "\n";
    }
}

void searchVehiclesOrSessions(const Vehicle vehicles[], int vehicleCount,
                              const ParkingSession sessions[], int sessionCount) {
    cout << "\n--- Search Vehicles or Sessions ---\n";
    string plate = getValidatedNonEmptyString("Enter Vehicle Plate Number to search: ");

    int vIdx = findVehicleIndex(vehicles, vehicleCount, plate);
    if (vIdx != -1) {
        cout << "\n[Vehicle Found]\n";
        cout << "Plate Number : " << vehicles[vIdx].plateNumber << "\n";
        cout << "Vehicle Type : " << vehicles[vIdx].type << "\n";
        cout << "Owner Name   : " << vehicles[vIdx].ownerName << "\n";
    } else {
        cout << "\nNo registered vehicle profile found for [" << plate << "].\n";
    }

    cout << "\n[Associated Parking Sessions]\n";
    bool foundSession = false;
    cout << fixed << setprecision(2);
    for (int i = 0; i < sessionCount; i++) {
        if (sessions[i].plateNumber == plate) {
            cout << "Session #" << sessions[i].sessionID
                 << " | Space #" << sessions[i].spaceNumber
                 << " | Entry: " << sessions[i].entryHour << ":00"
                 << " | Exit: " << (sessions[i].exitHour == -1 ? "N/A" : to_string(sessions[i].exitHour) + ":00")
                 << " | Fee: " << sessions[i].fee << " SAR"
                 << " | Status: " << sessions[i].status << "\n";
            foundSession = true;
        }
    }
    if (!foundSession) {
        cout << "No parking sessions recorded for this plate.\n";
    }
}

void displayAllReports(const ParkingSpace spaces[], int spaceCount,
                       const Vehicle vehicles[], int vehicleCount,
                       const ParkingSession sessions[], int sessionCount) {
    cout << "\n==================== SYSTEM REPORT ====================\n";
    cout << "1. ALL PARKING SPACES (" << spaceCount << ")\n";
    cout << left << setw(12) << "Space #" << setw(10) << "Floor"
         << setw(15) << "Type" << setw(15) << "Status" << "\n";
    for (int i = 0; i < spaceCount; i++) {
        cout << left << setw(12) << spaces[i].spaceNumber
             << setw(10) << spaces[i].floor
             << setw(15) << spaces[i].type
             << setw(15) << spaces[i].status << "\n";
    }

    cout << "\n2. REGISTERED VEHICLES (" << vehicleCount << ")\n";
    cout << left << setw(16) << "Plate #" << setw(15) << "Type" << setw(20) << "Owner" << "\n";
    for (int i = 0; i < vehicleCount; i++) {
        cout << left << setw(16) << vehicles[i].plateNumber
             << setw(15) << vehicles[i].type
             << setw(20) << vehicles[i].ownerName << "\n";
    }

    cout << "\n3. PARKING SESSIONS & REVENUE (" << sessionCount << ")\n";
    double totalRevenue = 0.0;
    cout << fixed << setprecision(2);
    cout << left << setw(10) << "ID" << setw(14) << "Plate #" << setw(10) << "Space #"
         << setw(10) << "Entry" << setw(10) << "Exit" << setw(12) << "Fee (SAR)" << "Status\n";
    for (int i = 0; i < sessionCount; i++) {
        cout << left << setw(10) << sessions[i].sessionID
             << setw(14) << sessions[i].plateNumber
             << setw(10) << sessions[i].spaceNumber
             << setw(10) << (to_string(sessions[i].entryHour) + ":00")
             << setw(10) << (sessions[i].exitHour == -1 ? "-" : to_string(sessions[i].exitHour) + ":00")
             << setw(12) << sessions[i].fee
             << sessions[i].status << "\n";
        totalRevenue += sessions[i].fee;
    }
    cout << "-------------------------------------------------------\n";
    cout << "Total Collected Revenue: " << totalRevenue << " SAR\n";
    cout << "=======================================================\n";
}

// ==================== FILE HANDLING FUNCTIONS ====================

void loadAllData(ParkingSpace spaces[], int &spaceCount,
                 Vehicle vehicles[], int &vehicleCount,
                 ParkingSession sessions[], int &sessionCount) {
    // 1. Load Parking Spaces
    ifstream inSpaces(SPACES_FILE);
    spaceCount = 0;
    if (inSpaces.is_open()) {
        while (spaceCount < MAX_RECORDS &&
               inSpaces >> spaces[spaceCount].spaceNumber
                        >> spaces[spaceCount].floor
                        >> spaces[spaceCount].type
                        >> spaces[spaceCount].status) {
            spaceCount++;
        }
        inSpaces.close();
    } else {
        // Initialize sample default spaces if file does not exist yet
        spaces[0] = {101, 1, "Regular", "Available"};
        spaces[1] = {102, 1, "Regular", "Available"};
        spaces[2] = {201, 2, "VIP", "Available"};
        spaces[3] = {301, 3, "Electric", "Available"};
        spaceCount = 4;
    }

    // 2. Load Vehicles
    ifstream inVehicles(VEHICLES_FILE);
    vehicleCount = 0;
    if (inVehicles.is_open()) {
        string line;
        while (vehicleCount < MAX_RECORDS && getline(inVehicles, line)) {
            if (line.empty()) continue;
            size_t p1 = line.find('|');
            size_t p2 = line.find('|', p1 + 1);
            if (p1 != string::npos && p2 != string::npos) {
                vehicles[vehicleCount].plateNumber = line.substr(0, p1);
                vehicles[vehicleCount].type = line.substr(p1 + 1, p2 - p1 - 1);
                vehicles[vehicleCount].ownerName = line.substr(p2 + 1);
                vehicleCount++;
            }
        }
        inVehicles.close();
    }

    // 3. Load Parking Sessions
    ifstream inSessions(SESSIONS_FILE);
    sessionCount = 0;
    if (inSessions.is_open()) {
        while (sessionCount < MAX_RECORDS &&
               inSessions >> sessions[sessionCount].sessionID
                          >> sessions[sessionCount].plateNumber
                          >> sessions[sessionCount].spaceNumber
                          >> sessions[sessionCount].entryHour
                          >> sessions[sessionCount].exitHour
                          >> sessions[sessionCount].fee
                          >> sessions[sessionCount].status) {
            sessionCount++;
        }
        inSessions.close();
    }
}

void saveAllData(const ParkingSpace spaces[], int spaceCount,
                 const Vehicle vehicles[], int vehicleCount,
                 const ParkingSession sessions[], int sessionCount) {
    // 1. Save Parking Spaces
    ofstream outSpaces(SPACES_FILE);
    if (outSpaces.is_open()) {
        for (int i = 0; i < spaceCount; i++) {
            outSpaces << spaces[i].spaceNumber << " "
                      << spaces[i].floor << " "
                      << spaces[i].type << " "
                      << spaces[i].status << "\n";
        }
        outSpaces.close();
    }

    // 2. Save Vehicles
    ofstream outVehicles(VEHICLES_FILE);
    if (outVehicles.is_open()) {
        for (int i = 0; i < vehicleCount; i++) {
            outVehicles << vehicles[i].plateNumber << "|"
                        << vehicles[i].type << "|"
                        << vehicles[i].ownerName << "\n";
        }
        outVehicles.close();
    }

    // 3. Save Parking Sessions
    ofstream outSessions(SESSIONS_FILE);
    if (outSessions.is_open()) {
        for (int i = 0; i < sessionCount; i++) {
            outSessions << sessions[i].sessionID << " "
                        << sessions[i].plateNumber << " "
                        << sessions[i].spaceNumber << " "
                        << sessions[i].entryHour << " "
                        << sessions[i].exitHour << " "
                        << sessions[i].fee << " "
                        << sessions[i].status << "\n";
        }
        outSessions.close();
    }
}
