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

