#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <cstdlib>
using namespace std;

// Colors (ANSI escape codes)
const string RESET = "\033[0m";
const string RED = "\033[91m";
const string GREEN = "\033[92m";
const string YELLOW = "\033[93m";
const string CYAN = "\033[96m";

// Constants
const int MAX_STUDENTS = 100;
const int TOTAL_ROOMS = 20;
const int ROOM_CAPACITY = 5;
const float HOSTEL_FEE = 15000;

// Student structure
struct Student
{
    int id;
    string name;
    string fatherName;
    string department;
    string phone;
    string address;
    int roomNumber;
    float hostelFee;
    bool feePaid;
};

// Global array and counter
Student students[MAX_STUDENTS];
int totalStudents = 0;

// Function declarations
void loadData();
void saveData();

void mainMenu();
void roomMenu();
void feeMenu();

void addStudent();
void viewStudents();
void searchStudent();
void updateStudent();
void deleteStudent();

void viewAllRooms();
void availableRooms();
void transferRoom();

void payFee();
void viewFeeRecords();
void feeStatistics();
void showFeeTable(bool paid);

void displayStudent(Student* s);
int findStudent(int id);
int countInRoom(int room);
bool roomOccupied(int room);

int readInt(string message, int min, int max);
string readText(string message);

void pauseScreen();
void clearScreen();
void showHeader(string title);
void showOption(int number, string text);

// -----------------------------------------
// Clear screen
// -----------------------------------------
void clearScreen()
{
    system("cls");
}

// -----------------------------------------
// Menu design
// -----------------------------------------
void showHeader(string title)
{
    int space = (64 - (int)title.length()) / 2;

    cout << "\n" << CYAN << string(64, '=') << RESET;
    cout << "\n" << string(space, ' ') << title;
    cout << "\n" << CYAN << string(64, '=') << RESET << "\n";
}

void showOption(int number, string text)
{
    cout << "\n    " << YELLOW << "[" << number << "]" << RESET << "   " << text;
}

// -----------------------------------------
// Pause screen
// -----------------------------------------
void pauseScreen()
{
    cout << "\n\nPress Enter to continue...";
    string temp;
    getline(cin, temp);
}

// -----------------------------------------
// Input validation for integers
// -----------------------------------------
int readInt(string message, int min, int max)
{
    string input;

    while (true)
    {
        cout << message;
        getline(cin, input);

        // Input must have 1 to 9 characters
        bool valid = input.length() >= 1 && input.length() <= 9;

        // Every character must be a digit
        for (int i = 0; i < input.length() && valid; i++)
        {
            if (input[i] < '0' || input[i] > '9')
            {
                valid = false;
            }
        }

        if (valid)
        {
            int value = stoi(input);

            if (value >= min && value <= max)
            {
                return value;
            }
        }

        cout << RED << "\nInvalid input! Enter a value between "
            << min << " and " << max << ".\n\n" << RESET;
    }
}

// -----------------------------------------
// Input validation for text
// -----------------------------------------
string readText(string message)
{
    string value;

    do
    {
        cout << message;
        getline(cin, value);

        if (value.empty() || value.find_first_not_of(" \t") == string::npos)
        {
            cout << RED << "\nThis field cannot be empty!\n" << RESET;
        }
        else if (value.find('|') != string::npos)
        {
            cout << RED << "\nThe character | is not allowed!\n" << RESET;
        }
        else
        {
            return value;
        }

    } while (true);
}

// -----------------------------------------
// Find student using ID
// -----------------------------------------
int findStudent(int id)
{
    for (int i = 0; i < totalStudents; i++)
    {
        if (students[i].id == id)
        {
            return i;
        }
    }

    return -1;
}

// -----------------------------------------
// Count students living in a room
// -----------------------------------------
int countInRoom(int room)
{
    int count = 0;

    for (int i = 0; i < totalStudents; i++)
    {
        if (students[i].roomNumber == room)
        {
            count++;
        }
    }

    return count;
}

// -----------------------------------------
// A room is occupied only when it is full
// -----------------------------------------
bool roomOccupied(int room)
{
    return countInRoom(room) >= ROOM_CAPACITY;
}

// -----------------------------------------
// Display individual student
// -----------------------------------------
void displayStudent(Student* s)
{
    cout << "\n--------------------------------";
    cout << "\nStudent ID: " << s->id;
    cout << "\nName: " << s->name;
    cout << "\nFather Name: " << s->fatherName;
    cout << "\nDepartment: " << s->department;
    cout << "\nPhone: " << s->phone;
    cout << "\nAddress: " << s->address;
    cout << "\nRoom Number: " << s->roomNumber;
    cout << "\nHostel Fee: Rs. " << s->hostelFee;
    cout << "\nFee Status: " << (s->feePaid ? "Paid" : "Unpaid");
    cout << "\n--------------------------------\n";
}

// -----------------------------------------
// Add new student
// -----------------------------------------
void addStudent()
{
    clearScreen();

    cout << CYAN << "\n========== ADD NEW STUDENT ==========\n" << RESET;

    if (totalStudents >= MAX_STUDENTS)
    {
        cout << RED << "\nHostel student limit reached!" << RESET;
        pauseScreen();
        return;
    }

    Student s;

    s.id = readInt("\nEnter Student ID: ", 1, 999999999);

    if (findStudent(s.id) != -1)
    {
        cout << RED << "\nStudent ID already exists!" << RESET;
        pauseScreen();
        return;
    }

    s.name = readText("Enter Student Name: ");
    s.fatherName = readText("Enter Father Name: ");
    s.department = readText("Enter Department: ");
    s.phone = readText("Enter Phone Number: ");
    s.address = readText("Enter Address: ");

    s.roomNumber = readInt("Enter Room Number (1-20): ", 1, TOTAL_ROOMS);

    if (roomOccupied(s.roomNumber))
    {
        cout << RED << "\nThis room is full!" << RESET;
        pauseScreen();
        return;
    }

    s.hostelFee = HOSTEL_FEE;
    s.feePaid = false;

    students[totalStudents] = s;
    totalStudents++;

    saveData();

    cout << GREEN << "\nStudent added successfully!" << RESET;

    pauseScreen();
}

// -----------------------------------------
// View all students in table
// -----------------------------------------
void viewStudents()
{
    clearScreen();

    cout << CYAN << "\n================ ALL STUDENTS ================\n" << RESET;

    if (totalStudents == 0)
    {
        cout << RED << "\nNo student records found." << RESET;
        pauseScreen();
        return;
    }

    cout << "\n";

    cout << left
        << setw(6) << "ID"
        << setw(17) << "Name"
        << setw(17) << "Father Name"
        << setw(12) << "Department"
        << setw(15) << "Phone"
        << setw(8) << "Room"
        << setw(11) << "Fee"
        << setw(10) << "Status";

    cout << "\n";

    cout << string(96, '-') << "\n";

    for (int i = 0; i < totalStudents; i++)
    {
        cout << left
            << setw(6) << students[i].id
            << setw(17) << students[i].name
            << setw(17) << students[i].fatherName
            << setw(12) << students[i].department
            << setw(15) << students[i].phone
            << setw(8) << students[i].roomNumber
            << setw(11) << students[i].hostelFee
            << (students[i].feePaid ? GREEN : RED)
            << setw(10) << (students[i].feePaid ? "Paid" : "Unpaid") << RESET;

        cout << "\n";
    }

    cout << string(96, '-') << "\n";

    cout << "\nTotal Students: " << totalStudents;

    pauseScreen();
}

// -----------------------------------------
// Search student
// -----------------------------------------
void searchStudent()
{
    clearScreen();

    cout << CYAN << "\n========== SEARCH STUDENT ==========\n" << RESET;

    int id = readInt("\nEnter Student ID: ", 1, 999999999);

    int index = findStudent(id);

    if (index != -1)
    {
        cout << GREEN << "\nStudent Found!" << RESET;
        displayStudent(&students[index]);
    }
    else
    {
        cout << RED << "\nStudent not found!" << RESET;
    }

    pauseScreen();
}

// -----------------------------------------
// Update student
// -----------------------------------------
void updateStudent()
{
    clearScreen();

    cout << CYAN << "\n========== UPDATE STUDENT ==========\n" << RESET;

    int id = readInt("\nEnter Student ID: ", 1, 999999999);

    int index = findStudent(id);

    if (index == -1)
    {
        cout << RED << "\nStudent not found!" << RESET;
        pauseScreen();
        return;
    }

    cout << "\nEnter new student information:\n";

    students[index].name = readText("Enter New Name: ");
    students[index].fatherName = readText("Enter New Father Name: ");
    students[index].department = readText("Enter New Department: ");
    students[index].phone = readText("Enter New Phone Number: ");
    students[index].address = readText("Enter New Address: ");

    saveData();

    cout << GREEN << "\nStudent record updated successfully!" << RESET;

    pauseScreen();
}

// -----------------------------------------
// Delete student
// -----------------------------------------
void deleteStudent()
{
    clearScreen();

    cout << CYAN << "\n========== DELETE STUDENT ==========\n" << RESET;

    int id = readInt("\nEnter Student ID: ", 1, 999999999);

    int index = findStudent(id);

    if (index == -1)
    {
        cout << RED << "\nStudent not found!" << RESET;
        pauseScreen();
        return;
    }

    cout << "\nStudent Name: " << students[index].name;

    int choice = readInt("\nAre you sure? (1 = Yes, 0 = No): ", 0, 1);

    if (choice == 0)
    {
        cout << "\nDeletion cancelled.";
        pauseScreen();
        return;
    }

    int freedRoom = students[index].roomNumber;

    for (int i = index; i < totalStudents - 1; i++)
    {
        students[i] = students[i + 1];
    }

    totalStudents--;

    saveData();

    cout << GREEN << "\nStudent deleted successfully!" << RESET;
    cout << "\nRoom " << freedRoom << " now has "
        << ROOM_CAPACITY - countInRoom(freedRoom) << " free bed(s).";

    pauseScreen();
}

// =========================================
// ROOM MANAGEMENT
// =========================================

// -----------------------------------------
// View all rooms
// -----------------------------------------
void viewAllRooms()
{
    clearScreen();

    cout << CYAN << "\n========== ALL HOSTEL ROOMS ==========\n\n" << RESET;

    string line(84, '-');
    int fullRooms = 0;

    cout << line << "\n";
    cout << left
        << setw(8) << "Room"
        << setw(11) << "Occupied"
        << setw(7) << "Free"
        << setw(19) << "Status"
        << setw(14) << "Student ID"
        << "Student Name" << "\n";
    cout << line << "\n";

    for (int room = 1; room <= TOTAL_ROOMS; room++)
    {
        int count = countInRoom(room);
        string status;

        if (count == 0)
        {
            status = "Empty";
        }
        else if (count < ROOM_CAPACITY)
        {
            status = "Partly Occupied";
        }
        else
        {
            status = "Full";
            fullRooms++;
        }

        cout << left
            << setw(8) << room
            << setw(11) << count
            << setw(7) << ROOM_CAPACITY - count
            << (count == 0 ? GREEN : count < ROOM_CAPACITY ? YELLOW : RED)
            << setw(19) << status << RESET;

        if (count == 0)
        {
            cout << setw(14) << "-" << "-" << "\n";
        }

        bool first = true;

        for (int i = 0; i < totalStudents; i++)
        {
            if (students[i].roomNumber == room)
            {
                // From the second student on, leave the room columns blank
                if (!first)
                {
                    cout << setw(45) << "";
                }

                cout << setw(14) << students[i].id << students[i].name << "\n";
                first = false;
            }
        }

        cout << line << "\n";
    }

    cout << "\nTotal Rooms: " << TOTAL_ROOMS;
    cout << "\nFull Rooms: " << fullRooms;
    cout << "\nTotal Beds: " << TOTAL_ROOMS * ROOM_CAPACITY;
    cout << "\nOccupied Beds: " << totalStudents;
    cout << "\nFree Beds: " << TOTAL_ROOMS * ROOM_CAPACITY - totalStudents;

    pauseScreen();
}

// -----------------------------------------
// View available rooms
// -----------------------------------------
void availableRooms()
{
    clearScreen();

    cout << CYAN << "\n========== AVAILABLE ROOMS ==========\n\n" << RESET;

    string line(46, '-');
    int available = 0;

    cout << line << "\n";
    cout << left
        << setw(10) << "Room"
        << setw(12) << "Capacity"
        << setw(12) << "Occupied"
        << "Free Beds" << "\n";
    cout << line << "\n";

    for (int room = 1; room <= TOTAL_ROOMS; room++)
    {
        if (!roomOccupied(room))
        {
            int count = countInRoom(room);

            cout << left
                << setw(10) << room
                << setw(12) << ROOM_CAPACITY
                << setw(12) << count
                << ROOM_CAPACITY - count << "\n";
            available++;
        }
    }

    if (available == 0)
    {
        cout << "No rooms available!\n";
    }

    cout << line << "\n";

    cout << "\nRooms with free beds: " << available;
    cout << "\nFull Rooms: " << TOTAL_ROOMS - available;

    pauseScreen();
}

// -----------------------------------------
// Transfer student to another room
// -----------------------------------------
void transferRoom()
{
    clearScreen();

    cout << CYAN << "\n========== ROOM TRANSFER ==========\n" << RESET;

    int id = readInt("\nEnter Student ID: ", 1, 999999999);

    int index = findStudent(id);

    if (index == -1)
    {
        cout << RED << "\nStudent not found!" << RESET;
        pauseScreen();
        return;
    }

    cout << "\nStudent Name: " << students[index].name;
    cout << "\nCurrent Room: " << students[index].roomNumber;

    int newRoom = readInt("\nEnter New Room Number (1-20): ", 1, TOTAL_ROOMS);

    if (newRoom == students[index].roomNumber)
    {
        cout << "\nStudent is already assigned to this room!";
        pauseScreen();
        return;
    }

    if (roomOccupied(newRoom))
    {
        cout << RED << "\nThis room is full!" << RESET;
        pauseScreen();
        return;
    }

    int oldRoom = students[index].roomNumber;

    students[index].roomNumber = newRoom;

    saveData();

    cout << GREEN << "\nRoom transferred successfully!" << RESET;
    cout << "\nPrevious Room: " << oldRoom;
    cout << "\nNew Room: " << newRoom;

    pauseScreen();
}

// -----------------------------------------
// Room management menu
// -----------------------------------------
void roomMenu()
{
    int choice;

    do
    {
        clearScreen();

        showHeader("ROOM MANAGEMENT");

        showOption(1, "View All Rooms");
        showOption(2, "View Available Rooms");
        showOption(3, "Transfer Student Room");
        showOption(4, "Back to Main Menu");

        choice = readInt("\n\nEnter Your Choice  " + YELLOW + "> " + RESET, 1, 4);

        switch (choice)
        {
        case 1:
            viewAllRooms();
            break;

        case 2:
            availableRooms();
            break;

        case 3:
            transferRoom();
            break;

        case 4:
            break;
        }

    } while (choice != 4);
}

// =========================================
// FEE MANAGEMENT
// =========================================

// -----------------------------------------
// Pay hostel fee
// -----------------------------------------
void payFee()
{
    clearScreen();

    cout << CYAN << "\n========== HOSTEL FEE PAYMENT ==========\n" << RESET;

    int id = readInt("\nEnter Student ID: ", 1, 999999999);

    int index = findStudent(id);

    if (index == -1)
    {
        cout << RED << "\nStudent not found!" << RESET;
        pauseScreen();
        return;
    }

    cout << "\nStudent Name: " << students[index].name;
    cout << "\nTotal Fee: Rs. " << students[index].hostelFee;

    if (students[index].feePaid)
    {
        cout << "\n\nFee has already been paid!";
    }
    else
    {
        int choice = readInt("\nConfirm Payment? (1 = Yes, 0 = No): ", 0, 1);

        if (choice == 1)
        {
            students[index].feePaid = true;

            saveData();

            cout << GREEN << "\nPayment successful!" << RESET;
        }
        else
        {
            cout << "\nPayment cancelled.";
        }
    }

    pauseScreen();
}

// -----------------------------------------
// View all fee records
// -----------------------------------------
void viewFeeRecords()
{
    clearScreen();

    cout << CYAN << "\n========== HOSTEL FEE RECORDS ==========\n" << RESET;

    if (totalStudents == 0)
    {
        cout << RED << "\nNo student records found!" << RESET;
        pauseScreen();
        return;
    }

    cout << "\n";

    cout << left
        << setw(10) << "ID"
        << setw(20) << "Student Name"
        << setw(15) << "Room"
        << setw(15) << "Fee Amount"
        << setw(15) << "Fee Status";

    cout << "\n" << string(75, '-') << "\n";

    for (int i = 0; i < totalStudents; i++)
    {
        cout << left
            << setw(10) << students[i].id
            << setw(20) << students[i].name
            << setw(15) << students[i].roomNumber
            << setw(15) << students[i].hostelFee
            << (students[i].feePaid ? GREEN : RED)
            << setw(15) << (students[i].feePaid ? "Paid" : "Unpaid") << RESET;

        cout << "\n";
    }

    cout << string(75, '-') << "\n";

    pauseScreen();
}

// -----------------------------------------
// Show table of paid or unpaid students
// paid = true  -> paid students
// paid = false -> unpaid students
// -----------------------------------------
void showFeeTable(bool paid)
{
    cout << (paid ? GREEN : RED) << "\n\n---------- " << (paid ? "PAID" : "UNPAID")
        << " STUDENTS ----------\n\n" << RESET;

    cout << left
        << setw(12) << "ID"
        << setw(20) << "Name"
        << setw(15) << "Department"
        << setw(15) << "Phone"
        << setw(8) << "Room"
        << setw(10) << "Fee" << "\n";

    cout << string(80, '-') << "\n";

    int count = 0;

    for (int i = 0; i < totalStudents; i++)
    {
        if (students[i].feePaid == paid)
        {
            cout << left
                << setw(12) << students[i].id
                << setw(20) << students[i].name
                << setw(15) << students[i].department
                << setw(15) << students[i].phone
                << setw(8) << students[i].roomNumber
                << setw(10) << students[i].hostelFee << "\n";
            count++;
        }
    }

    if (count == 0)
    {
        cout << "No " << (paid ? "paid" : "unpaid") << " students found.\n";
    }

    cout << string(80, '-') << "\n";
}

// -----------------------------------------
// Fee statistics
// -----------------------------------------
void feeStatistics()
{
    clearScreen();

    cout << CYAN << "\n========== FEE STATISTICS ==========\n" << RESET;

    int paidStudents = 0;
    int unpaidStudents = 0;

    float collectedFee = 0;
    float pendingFee = 0;

    for (int i = 0; i < totalStudents; i++)
    {
        if (students[i].feePaid)
        {
            paidStudents++;
            collectedFee += students[i].hostelFee;
        }
        else
        {
            unpaidStudents++;
            pendingFee += students[i].hostelFee;
        }
    }

    cout << "\nTotal Students: " << totalStudents;

    cout << "\nPaid Students: " << paidStudents;

    cout << "\nUnpaid Students: " << unpaidStudents;

    cout << "\n\nTotal Fee Collection: Rs. "
        << collectedFee;

    cout << "\nPending Fee Amount: Rs. "
        << pendingFee;

    cout << "\nTotal Expected Fee: Rs. "
        << collectedFee + pendingFee;

    showFeeTable(true);
    showFeeTable(false);

    pauseScreen();
}

// -----------------------------------------
// Fee management menu
// -----------------------------------------
void feeMenu()
{
    int choice;

    do
    {
        clearScreen();

        showHeader("FEE MANAGEMENT");

        showOption(1, "Pay Hostel Fee");
        showOption(2, "View Fee Records");
        showOption(3, "Fee Statistics");
        showOption(4, "Back to Main Menu");

        choice = readInt("\n\nEnter Your Choice  " + YELLOW + "> " + RESET, 1, 4);

        switch (choice)
        {
        case 1:
            payFee();
            break;

        case 2:
            viewFeeRecords();
            break;

        case 3:
            feeStatistics();
            break;

        case 4:
            break;
        }

    } while (choice != 4);
}

// =========================================
// FILE HANDLING
// =========================================

// -----------------------------------------
// Save records to file
// -----------------------------------------
void saveData()
{
    ofstream file("students.txt");

    if (!file)
    {
        cout << RED << "\nError saving file!" << RESET;
        return;
    }

    for (int i = 0; i < totalStudents; i++)
    {
        file << students[i].id << "|"
            << students[i].name << "|"
            << students[i].fatherName << "|"
            << students[i].department << "|"
            << students[i].phone << "|"
            << students[i].address << "|"
            << students[i].roomNumber << "|"
            << students[i].hostelFee << "|"
            << students[i].feePaid << endl;
    }

    file.close();
}

// -----------------------------------------
// Load records from file
// -----------------------------------------
void loadData()
{
    ifstream file("students.txt");

    if (!file)
    {
        return;
    }

    totalStudents = 0;

    string line;

    while (getline(file, line) && totalStudents < MAX_STUDENTS)
    {
        string fields[9];
        int count = 0;
        int start = 0;

        while (count < 9 && start < line.length())
        {
            int end = line.find('|', start);

            if (end == -1)
            {
                end = line.length();
            }

            fields[count] = line.substr(start, end - start);
            count++;
            start = end + 1;
        }

        if (count != 9)
        {
            continue;
        }

        try
        {
            Student s;

            s.id = stoi(fields[0]);
            s.name = fields[1];
            s.fatherName = fields[2];
            s.department = fields[3];
            s.phone = fields[4];
            s.address = fields[5];
            s.roomNumber = stoi(fields[6]);
            s.hostelFee = stof(fields[7]);
            s.feePaid = (fields[8] == "1");

            // Validate loaded records
            if (s.id <= 0 ||
                s.roomNumber < 1 ||
                s.roomNumber > TOTAL_ROOMS ||
                s.hostelFee < 0 ||
                findStudent(s.id) != -1 ||
                roomOccupied(s.roomNumber))
            {
                continue;
            }

            students[totalStudents] = s;
            totalStudents++;
        }
        catch (...)
        {
            // Skip invalid records
            continue;
        }
    }

    file.close();
}

// =========================================
// MAIN MENU
// =========================================
void mainMenu()
{
    int choice;

    do
    {
        clearScreen();

        int freeBeds = TOTAL_ROOMS * ROOM_CAPACITY - totalStudents;
        int unpaid = 0;

        for (int i = 0; i < totalStudents; i++)
        {
            if (!students[i].feePaid)
            {
                unpaid++;
            }
        }

        showHeader("HOSTEL MANAGEMENT SYSTEM");

        cout << "\n  Students: " << totalStudents
            << "      Free Beds: " << GREEN << freeBeds << RESET
            << "      Unpaid Fees: " << RED << unpaid << RESET;
        cout << "\n" << CYAN << string(64, '-') << RESET << "\n";

        showOption(1, "Add New Student");
        showOption(2, "View All Students");
        showOption(3, "Search Student");
        showOption(4, "Update Student Record");
        showOption(5, "Delete Student Record");
        showOption(6, "Room Management");
        showOption(7, "Fee Management");
        showOption(8, "Exit System");

        choice = readInt("\n\nEnter Your Choice  " + YELLOW + "> " + RESET, 1, 8);

        switch (choice)
        {
        case 1:
            addStudent();
            break;

        case 2:
            viewStudents();
            break;

        case 3:
            searchStudent();
            break;

        case 4:
            updateStudent();
            break;

        case 5:
            deleteStudent();
            break;

        case 6:
            roomMenu();
            break;

        case 7:
            feeMenu();
            break;

        case 8:
            saveData();

            cout << GREEN << "\nThank you for using our system!" << RESET;
            break;
        }

    } while (choice != 8);
}

// =========================================
// MAIN FUNCTION
// =========================================
int main()
{
    system("cls"); // turns on color support in the Windows console

    loadData();

    mainMenu();

    return 0;
}