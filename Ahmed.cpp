#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <sstream>
#include <algorithm>

using namespace std;

// Structure to store attendance data
struct AttendanceRecord {
    string employeeName;
    string date;
    string checkInTime;
    string checkOutTime;
    double workingHours;
};

// Function to parse time into hours and minutes
pair<int, int> parseTime(const string& timeStr) {
    int hours, minutes;
    char colon;
    stringstream ss(timeStr);
    ss >> hours >> colon >> minutes;
    return make_pair(hours, minutes);
}

// Function to calculate difference between two times in hours
double calculateHours(const string& checkIn, const string& checkOut) {
    auto time1 = parseTime(checkIn);
    auto time2 = parseTime(checkOut);

    int hoursDiff = time2.first - time1.first;
    int minutesDiff = time2.second - time1.second;

    return hoursDiff + (minutesDiff / 60.0);
}

// Function to record check-in
void checkIn() {
    AttendanceRecord record;

    cout << "\n--- Check-In ---\n";
    cout << "Employee Name: ";
    getline(cin >> ws, record.employeeName);
    cout << "Date (YYYY-MM-DD): ";
    cin >> record.date;
    cout << "Check-in Time (HH:MM): ";
    cin >> record.checkInTime;

    // Default values for check-out and working hours
    record.checkOutTime = "00:00";
    record.workingHours = 0.0;

    // Save data to file
    ofstream outFile("attendance.txt", ios::app);
    if (outFile.is_open()) {
        outFile << record.employeeName << ","
                << record.date << ","
                << record.checkInTime << ","
                << record.checkOutTime << ","
                << record.workingHours << endl;
        cout << "✓ Check-in recorded successfully!\n";
    } else {
        cout << "✗ Error opening file!\n";
    }
    outFile.close();
}

// Function to record check-out
void checkOut() {
    string name, date, checkOutTime;

    cout << "\n--- Check-Out ---\n";
    cout << "Employee Name: ";
    getline(cin >> ws, name);
    cout << "Date (YYYY-MM-DD): ";
    cin >> date;
    cout << "Check-out Time (HH:MM): ";
    cin >> checkOutTime;

    ifstream inFile("attendance.txt");
    ofstream tempFile("temp.txt");

    bool found = false;
    string line;

    if (inFile.is_open() && tempFile.is_open()) {
        while (getline(inFile, line)) {
            stringstream ss(line);
            string token;
            vector<string> tokens;

            // Split line into parts
            while (getline(ss, token, ',')) {
                tokens.push_back(token);
            }

            if (tokens.size() >= 5) {
                // Check if record matches employee and date
                // and check-out has not been recorded yet
                if (tokens[0] == name && tokens[1] == date && tokens[3] == "00:00") {
                    double hours = calculateHours(tokens[2], checkOutTime);

                    // Update record
                    tempFile << tokens[0] << ","
                             << tokens[1] << ","
                             << tokens[2] << ","
                             << checkOutTime << ","
                             << fixed << setprecision(2) << hours << endl;

                    found = true;
                    cout << "✓ Check-out recorded successfully!\n";
                    cout << "Working Hours: " << hours << " hours\n";
                } else {
                    tempFile << line << endl;
                }
            }
        }

        if (!found) {
            cout << "✗ No attendance record found for this employee on this date!\n";
        }
    } else {
        cout << "✗ Error opening file!\n";
    }

    inFile.close();
    tempFile.close();

    remove("attendance.txt");
    rename("temp.txt", "attendance.txt");
}

// Function to search for an employee
void searchEmployee() {
    string name;

    cout << "\n--- Employee Search ---\n";
    cout << "Employee Name: ";
    getline(cin >> ws, name);

    ifstream inFile("attendance.txt");
    string line;
    bool found = false;
    int count = 0;

    cout << "\nSearch Results:\n";
    cout << "=============================================\n";
    cout << left << setw(20) << "Date"
         << setw(15) << "Check-In"
         << setw(15) << "Check-Out"
         << setw(15) << "Hours" << endl;
    cout << "=============================================\n";

    if (inFile.is_open()) {
        while (getline(inFile, line)) {
            stringstream ss(line);
            string token;
            vector<string> tokens;

            while (getline(ss, token, ',')) {
                tokens.push_back(token);
            }

            if (tokens.size() >= 5 && tokens[0] == name) {
                cout << left << setw(20) << tokens[1]
                     << setw(15) << tokens[2]
                     << setw(15) << (tokens[3] == "00:00" ? "Not Checked Out" : tokens[3])
                     << setw(15) << tokens[4] << endl;
                found = true;
                count++;
            }
        }

        if (!found) {
            cout << "✗ No records found for employee: " << name << endl;
        } else {
            cout << "\nTotal Records: " << count << endl;
        }
    } else {
        cout << "✗ Error opening file!\n";
    }

    inFile.close();
}

// Function to display daily report
void dailyReport() {
    string date;

    cout << "\n--- Daily Report ---\n";
    cout << "Date (YYYY-MM-DD): ";
    cin >> date;

    ifstream inFile("attendance.txt");
    string line;
    bool found = false;
    int totalEmployees = 0;
    double totalHours = 0.0;

    cout << "\nAttendance Report for: " << date << "\n";
    cout << "=================================================================\n";
    cout << left << setw(25) << "Employee Name"
         << setw(15) << "Check-In"
         << setw(15) << "Check-Out"
         << setw(15) << "Hours" << endl;
    cout << "=================================================================\n";

    if (inFile.is_open()) {
        while (getline(inFile, line)) {
            stringstream ss(line);
            string token;
            vector<string> tokens;

            while (getline(ss, token, ',')) {
                tokens.push_back(token);
            }

            if (tokens.size() >= 5 && tokens[1] == date) {
                cout << left << setw(25) << tokens[0]
                     << setw(15) << tokens[2]
                     << setw(15) << (tokens[3] == "00:00" ? "Not Checked Out" : tokens[3])
                     << setw(15) << tokens[4] << endl;

                found = true;
                totalEmployees++;
                if (tokens[3] != "00:00") {
                    totalHours += stod(tokens[4]);
                }
            }
        }

        if (!found) {
            cout << "✗ No records found for this date!\n";
        } else {
            cout << "\nStatistics:\n";
            cout << "Total Employees: " << totalEmployees << endl;
            cout << "Total Working Hours: " << fixed << setprecision(2) << totalHours << " hours\n";
        }
    } else {
        cout << "✗ Error opening file!\n";
    }

    inFile.close();
}

// Function to display main menu
void displayMenu() {
    cout << "\n=========================================\n";
    cout << "     Attendance Management System\n";
    cout << "=========================================\n";
    cout << "1. Check-In\n";
    cout << "2. Check-Out\n";
    cout << "3. Search Employee\n";
    cout << "4. Daily Report\n";
    cout << "5. Exit\n";
    cout << "=========================================\n";
    cout << "Please choose an option: ";
}

int main() {
    int choice;

    do {
        displayMenu();
        cin >> choice;

        switch(choice) {
            case 1:
                checkIn();
                break;
            case 2:
                checkOut();
                break;
            case 3:
                searchEmployee();
                break;
            case 4:
                dailyReport();
                break;
            case 5:
                cout << "\nThank you for using the system. Goodbye!\n";
                break;
            default:
                cout << "\n✗ Invalid option! Please try again.\n";
        }

        if (choice != 5) {
            cout << "\nPress Enter to continue...";
            cin.ignore();
            cin.get();
        }

    } while (choice != 5);

    return 0;
}
