#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>
using namespace std;

/* ================= COLOR CODES ================= */
const string RESET = "\033[0m";
const string RED = "\033[31m";
const string GREEN = "\033[32m";
const string YELLOW = "\033[33m";
const string BLUE = "\033[34m";
const string MAGENTA = "\033[35m";
const string CYAN = "\033[36m";
const string WHITE = "\033[37m";
const string BOLD = "\033[1m";
const string BG_BLUE = "\033[44m";
const string BG_GREEN = "\033[42m";
const string BG_CYAN = "\033[46m";
const string BG_MAGENTA = "\033[45m";

/* ================= CONSTANTS ================= */
const int MAX_EQUIPMENT = 20;
const int MAX_BOOKINGS = 100;

// Global flag to suppress destructor messages during normal operation
bool SUPPRESS_DESTRUCTOR_MESSAGES = true;

/* ================= BOX DRAWING FUNCTIONS ================= */
void printLine(int width, char style = '=')
{
    cout << CYAN;
    for (int i = 0; i < width; i++)
        cout << style;
    cout << RESET << "\n";
}

void printBoxTop(int width)
{
    cout << CYAN << "+";
    for (int i = 0; i < width - 2; i++)
        cout << "=";
    cout << "+" << RESET << "\n";
}

void printBoxBottom(int width)
{
    cout << CYAN << "+";
    for (int i = 0; i < width - 2; i++)
        cout << "=";
    cout << "+" << RESET << "\n";
}

void printBoxLine(string content, int width, string color = "")
{
    int padding = (width - 2 - content.length()) / 2;
    cout << CYAN << "|" << RESET;
    for (int i = 0; i < padding; i++)
        cout << " ";
    if (!color.empty())
        cout << color;
    cout << content;
    if (!color.empty())
        cout << RESET;
    for (int i = 0; i < width - 2 - padding - content.length(); i++)
        cout << " ";
    cout << CYAN << "|" << RESET << "\n";
}

void printTableHeader(string headers[], int cols, int colWidths[])
{
    cout << CYAN << "+";
    for (int i = 0; i < cols; i++)
    {
        for (int j = 0; j < colWidths[i]; j++)
            cout << "-";
        if (i < cols - 1)
            cout << "+";
    }
    cout << "+" << RESET << "\n";

    cout << CYAN << "|" << RESET;
    for (int i = 0; i < cols; i++)
    {
        cout << BOLD << YELLOW << " " << left << setw(colWidths[i] - 1) << headers[i] << RESET;
        cout << CYAN << "|" << RESET;
    }
    cout << "\n";

    cout << CYAN << "+";
    for (int i = 0; i < cols; i++)
    {
        for (int j = 0; j < colWidths[i]; j++)
            cout << "-";
        if (i < cols - 1)
            cout << "+";
    }
    cout << "+" << RESET << "\n";
}

void printTableFooter(int cols, int colWidths[])
{
    cout << CYAN << "+";
    for (int i = 0; i < cols; i++)
    {
        for (int j = 0; j < colWidths[i]; j++)
            cout << "-";
        if (i < cols - 1)
            cout << "+";
    }
    cout << "+" << RESET << "\n";
}

/* ================= HELPER FUNCTIONS ================= */
string getCurrentDate()
{
    time_t now = time(0);
    tm *ltm = localtime(&now);
    char buffer[11];
    sprintf(buffer, "%04d-%02d-%02d", 1900 + ltm->tm_year, 1 + ltm->tm_mon, ltm->tm_mday);
    return string(buffer);
}

string getCurrentTime()
{
    time_t now = time(0);
    tm *ltm = localtime(&now);
    char buffer[6];
    sprintf(buffer, "%02d:%02d", ltm->tm_hour, ltm->tm_min);
    return string(buffer);
}

void clearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

/* ================= LAB 9: DATE CLASS (BASE FOR DOB) ================= */
class Date
{
protected:
    int day;
    int month;
    int year;

public:
    // Constructor
    Date(int d = 1, int m = 1, int y = 2000)
    {
        day = d;
        month = m;
        year = y;
    }

    // LAB 3: Destructor
    virtual ~Date()
    {
        if (!SUPPRESS_DESTRUCTOR_MESSAGES)
            cout << "Date destructor called\n";
    }

    // LAB 12: Virtual function
    virtual void display() const
    {
        cout << setfill('0') << setw(2) << day << "/"
             << setw(2) << month << "/" << year;
    }

    // Getters
    int getDay() const { return day; }
    int getMonth() const { return month; }
    int getYear() const { return year; }
};

/* ================= LAB 9: DOB CLASS (INHERITS FROM DATE) ================= */
class DOB : public Date
{
public:
    // Constructor
    DOB(int d = 1, int m = 1, int y = 2000) : Date(d, m, y) {}

    // LAB 3: Destructor
    ~DOB()
    {
        if (!SUPPRESS_DESTRUCTOR_MESSAGES)
            cout << "DOB destructor called\n";
    }

    // LAB 12: Override virtual function
    void display() const override
    {
        cout << "DOB: ";
        Date::display();
    }

    // Calculate age
    int calculateAge() const
    {
        time_t now = time(0);
        tm *ltm = localtime(&now);
        int currentYear = 1900 + ltm->tm_year;
        return currentYear - year;
    }
};

/* ================= LAB 8: PERSON BASE CLASS ================= */
class Person
{
protected:
    int personID;
    string name;
    DOB dateOfBirth; // LAB 11: Aggregated inheritance

    // LAB 14: Static member
    static int totalPersons;

public:
    // Constructor
    Person(int id = 0, string n = "", int day = 1, int month = 1, int year = 2000)
        : personID(id), name(n), dateOfBirth(day, month, year)
    {
        totalPersons++;
    }

    // LAB 3: Destructor
    virtual ~Person()
    {
        if (!SUPPRESS_DESTRUCTOR_MESSAGES)
            cout << "Person destructor called for " << name << "\n";
        totalPersons--;
    }

    // LAB 12: Virtual function
    virtual void display() const
    {
        cout << "ID: " << personID << ", Name: " << name;
    }

    // LAB 14: Static function
    static int getTotalPersons()
    {
        return totalPersons;
    }

    // Getters
    int getPersonID() const { return personID; }
    string getName() const { return name; }
    DOB getDOB() const { return dateOfBirth; }
};

// Initialize static member
int Person::totalPersons = 0;

/* ================= LAB 10: USER CLASS (MULTIPLE INHERITANCE) ================= */
// User inherits from Person (which has DOB - aggregated inheritance)
class User : public Person
{
private:
    string role;
    string department;

public:
    // Default constructor
    User()
    {
        role = "";
        department = "";
    }

    // Parameterized constructor
    User(int id, string n, string r, string dept = "General")
        : Person(id, n, 1, 1, 2000)
    {
        role = r;
        department = dept;
    }

    // LAB 3: Destructor
    ~User()
    {
        if (!SUPPRESS_DESTRUCTOR_MESSAGES)
            cout << "User destructor called\n";
    }

    // LAB 12: Override virtual function
    void display() const override
    {
        Person::display();
        cout << ", Role: " << role << ", Dept: " << department;
    }

    string getRole() const { return role; }
    int getUserID() const { return personID; }
    string getDepartment() const { return department; }
};

/* ================= EQUIPMENT CLASS ================= */
class Equipment
{
private:
    int equipmentID;
    string equipmentName;
    string category;
    bool isAvailable;
    string maintenanceStatus;
    int totalUsageHours;
    string location;

    // LAB 14: Static member
    static int totalEquipmentCount;

public:
    // Default constructor
    Equipment()
    {
        equipmentID = 0;
        equipmentName = "";
        category = "";
        isAvailable = true;
        maintenanceStatus = "Good";
        totalUsageHours = 0;
        location = "";
        totalEquipmentCount++;
    }

    // Parameterized constructor
    Equipment(int id, string name, string cat, string loc)
    {
        equipmentID = id;
        equipmentName = name;
        category = cat;
        isAvailable = true;
        maintenanceStatus = "Good";
        totalUsageHours = 0;
        location = loc;
        totalEquipmentCount++;
    }

    // LAB 3: Destructor
    ~Equipment()
    {
        if (!SUPPRESS_DESTRUCTOR_MESSAGES)
            cout << "Equipment " << equipmentName << " destroyed\n";
        totalEquipmentCount--;
    }

    // LAB 6: Unary operator overloading (++ for incrementing usage hours)
    Equipment &operator++()
    {
        totalUsageHours++;
        return *this;
    }

    // LAB 6: Unary operator overloading (postfix)
    Equipment operator++(int)
    {
        Equipment temp = *this;
        totalUsageHours++;
        return temp;
    }

    // LAB 7: Binary operator overloading (== for comparing equipment)
    bool operator==(const Equipment &other) const
    {
        return equipmentID == other.equipmentID;
    }

    // LAB 13: Friend function declaration
    friend void compareEquipmentUsage(const Equipment &e1, const Equipment &e2);

    // LAB 14: Static function
    static int getTotalEquipmentCount()
    {
        return totalEquipmentCount;
    }

    void displayInTable() const
    {
        cout << CYAN << "|" << RESET;
        cout << " " << YELLOW << right << setw(3) << equipmentID << RESET << " ";
        cout << CYAN << "|" << RESET;
        cout << " " << WHITE << left << setw(18) << equipmentName << RESET << " ";
        cout << CYAN << "|" << RESET;
        cout << " " << MAGENTA << left << setw(12) << category << RESET << " ";
        cout << CYAN << "|" << RESET;
        cout << " " << BLUE << left << setw(10) << location << RESET << " ";
        cout << CYAN << "|" << RESET;

        if (isAvailable && maintenanceStatus == "Good")
            cout << " " << GREEN << "[Available]  " << RESET << " ";
        else if (!isAvailable)
            cout << " " << RED << "[In Use]     " << RESET << " ";
        else
            cout << " " << YELLOW << "[Maintenance]" << RESET << " ";

        cout << CYAN << "|" << RESET << "\n";
    }

    int getID() const { return equipmentID; }
    string getName() const { return equipmentName; }
    string getCategory() const { return category; }
    bool getAvailability() const { return isAvailable && maintenanceStatus == "Good"; }
    void setAvailability(bool status) { isAvailable = status; }
    string getMaintenanceStatus() const { return maintenanceStatus; }
    void setMaintenanceStatus(string status) { maintenanceStatus = status; }
    void addUsageHours(int hours) { totalUsageHours += hours; }
    int getTotalUsage() const { return totalUsageHours; }
    string getLocation() const { return location; }
};

// Initialize static member
int Equipment::totalEquipmentCount = 0;

// LAB 13: Friend function definition
void compareEquipmentUsage(const Equipment &e1, const Equipment &e2)
{
    if (!SUPPRESS_DESTRUCTOR_MESSAGES)
    {
        cout << "\nComparing equipment usage:\n";
        cout << e1.equipmentName << ": " << e1.totalUsageHours << " hours\n";
        cout << e2.equipmentName << ": " << e2.totalUsageHours << " hours\n";
        if (e1.totalUsageHours > e2.totalUsageHours)
            cout << e1.equipmentName << " has more usage.\n";
        else if (e1.totalUsageHours < e2.totalUsageHours)
            cout << e2.equipmentName << " has more usage.\n";
        else
            cout << "Both have equal usage.\n";
    }
}

/* ================= BOOKING CLASS ================= */
class Booking
{
private:
    int bookingID;
    int userID;
    int equipmentID;
    string userName;
    string equipmentName;
    string status;
    string bookingDate;
    string startTime;
    string endTime;
    int duration;

public:
    // Default constructor
    Booking()
    {
        bookingID = 0;
        userID = 0;
        equipmentID = 0;
        userName = "";
        equipmentName = "";
        status = "";
        bookingDate = "";
        startTime = "";
        endTime = "";
        duration = 0;
    }

    // Parameterized constructor
    Booking(int bID, int uID, int eID, string uName, string eName,
            string bDate, string sTime, string eTime, int dur)
    {
        bookingID = bID;
        userID = uID;
        equipmentID = eID;
        userName = uName;
        equipmentName = eName;
        status = "Pending";
        bookingDate = bDate;
        startTime = sTime;
        endTime = eTime;
        duration = dur;
    }

    // LAB 3: Destructor
    ~Booking()
    {
        if (!SUPPRESS_DESTRUCTOR_MESSAGES)
            cout << "Booking " << bookingID << " destroyed\n";
    }

    // LAB 6: Unary operator overloading (-- for decrementing duration)
    Booking &operator--()
    {
        if (duration > 0)
            duration--;
        return *this;
    }

    // LAB 7: Binary operator overloading (+ for combining durations)
    int operator+(const Booking &other) const
    {
        return duration + other.duration;
    }

    // LAB 13: Friend function declaration
    friend bool compareBookingDates(const Booking &b1, const Booking &b2);

    void displayInTable() const
    {
        cout << CYAN << "|" << RESET;
        cout << " " << YELLOW << right << setw(3) << bookingID << RESET << " ";
        cout << CYAN << "|" << RESET;
        cout << " " << right << setw(4) << userID << " ";
        cout << CYAN << "|" << RESET;
        cout << " " << MAGENTA << left << setw(14) << userName.substr(0, 14) << RESET << " ";
        cout << CYAN << "|" << RESET;
        cout << " " << right << setw(4) << equipmentID << " ";
        cout << CYAN << "|" << RESET;
        cout << " " << GREEN << left << setw(10) << bookingDate << RESET << " ";
        cout << CYAN << "|" << RESET;
        cout << " " << left << setw(11) << (startTime + "-" + endTime) << " ";
        cout << CYAN << "|" << RESET;

        if (status == "Approved")
            cout << " " << GREEN << "[Approved] " << RESET << " ";
        else if (status == "Rejected")
            cout << " " << RED << "[Rejected] " << RESET << " ";
        else if (status == "Returned")
            cout << " " << BLUE << "[Returned] " << RESET << " ";
        else
            cout << " " << YELLOW << "[Pending]  " << RESET << " ";

        cout << CYAN << "|" << RESET << "\n";
    }

    int getBookingID() const { return bookingID; }
    int getUserID() const { return userID; }
    int getEquipmentID() const { return equipmentID; }
    string getStatus() const { return status; }
    void setStatus(string s) { status = s; }
    string getBookingDate() const { return bookingDate; }
    string getStartTime() const { return startTime; }
    string getEndTime() const { return endTime; }
    int getDuration() const { return duration; }
};

// LAB 13: Friend function definition
bool compareBookingDates(const Booking &b1, const Booking &b2)
{
    return b1.bookingDate == b2.bookingDate;
}

/* ================= GLOBAL DATA ================= */
Equipment equipmentList[MAX_EQUIPMENT];
Booking allBookings[MAX_BOOKINGS];
int equipmentCount = 0;
int bookingCount = 0;
int bookingCounter = 1;

/* ================= INITIALIZE EQUIPMENT ================= */
void initializeEquipment()
{
    equipmentList[equipmentCount++] = Equipment(1, "Oscilloscope", "Electronics", "Lab-A101");
    equipmentList[equipmentCount++] = Equipment(2, "Multimeter", "Electronics", "Lab-A101");
    equipmentList[equipmentCount++] = Equipment(3, "Power Supply", "Electronics", "Lab-A102");
    equipmentList[equipmentCount++] = Equipment(4, "Function Gen.", "Electronics", "Lab-A102");
    equipmentList[equipmentCount++] = Equipment(5, "Microscope", "Biology", "Lab-B201");
    equipmentList[equipmentCount++] = Equipment(6, "Centrifuge", "Biology", "Lab-B202");
    equipmentList[equipmentCount++] = Equipment(7, "Incubator", "Biology", "Lab-B202");
    equipmentList[equipmentCount++] = Equipment(8, "Spectrometer", "Chemistry", "Lab-C301");
    equipmentList[equipmentCount++] = Equipment(9, "pH Meter", "Chemistry", "Lab-C301");
    equipmentList[equipmentCount++] = Equipment(10, "Burette Set", "Chemistry", "Lab-C302");
    equipmentList[equipmentCount++] = Equipment(11, "Laser Kit", "Physics", "Lab-P401");
    equipmentList[equipmentCount++] = Equipment(12, "Telescope", "Physics", "Lab-P402");
}

/* ================= PAUSE ================= */
void pauseScreen()
{
    cout << "\n"
         << CYAN << ">> " << RESET << BOLD << "Press ENTER to continue..." << RESET;
    cin.ignore();
    cin.get();
}

/* ================= VIEW EQUIPMENT ================= */
void viewEquipmentByCategory(string category = "All")
{
    clearScreen();

    printBoxTop(80);
    printBoxLine("EQUIPMENT CATALOG - " + category, 80, BOLD + YELLOW);
    printBoxBottom(80);

    cout << "\n";

    string headers[] = {"ID", "Equipment Name", "Category", "Location", "Status"};
    int widths[] = {6, 21, 15, 13, 16};
    printTableHeader(headers, 5, widths);

    bool found = false;
    for (int i = 0; i < equipmentCount; i++)
    {
        if (category == "All" || equipmentList[i].getCategory() == category)
        {
            equipmentList[i].displayInTable();
            found = true;
        }
    }

    printTableFooter(5, widths);

    if (!found)
    {
        cout << "\n"
             << YELLOW << "  [!] No equipment found in this category." << RESET << "\n";
    }

    pauseScreen();
}

/* ================= FIND EQUIPMENT ================= */
int findEquipmentIndex(int equipID)
{
    for (int i = 0; i < equipmentCount; i++)
    {
        if (equipmentList[i].getID() == equipID)
            return i;
    }
    return -1;
}

/* ================= CHECK CONFLICTS ================= */
bool hasConflict(int equipID, string date, string sTime, string eTime)
{
    for (int i = 0; i < bookingCount; i++)
    {
        if (allBookings[i].getEquipmentID() == equipID &&
            allBookings[i].getBookingDate() == date &&
            allBookings[i].getStatus() == "Approved")
        {
            string existingStart = allBookings[i].getStartTime();
            string existingEnd = allBookings[i].getEndTime();

            if ((sTime >= existingStart && sTime < existingEnd) ||
                (eTime > existingStart && eTime <= existingEnd) ||
                (sTime <= existingStart && eTime >= existingEnd))
            {
                return true;
            }
        }
    }
    return false;
}

/* ================= BOOK EQUIPMENT (LAB 4 & 5: Passing objects) ================= */
void bookEquipment(const User &currentUser) // LAB 5: Pass by reference
{
    clearScreen();

    printBoxTop(80);
    printBoxLine("NEW BOOKING REQUEST", 80, BOLD + GREEN);
    printBoxBottom(80);

    cout << "\n"
         << CYAN << "  Select Category:" << RESET << "\n\n";
    cout << "    1. Electronics\n";
    cout << "    2. Biology\n";
    cout << "    3. Chemistry\n";
    cout << "    4. Physics\n";
    cout << "    5. View All\n\n";

    cout << YELLOW << "  Choice: " << RESET;
    int catChoice;
    cin >> catChoice;

    string categories[] = {"Electronics", "Biology", "Chemistry", "Physics", "All"};
    if (catChoice >= 1 && catChoice <= 5)
    {
        viewEquipmentByCategory(categories[catChoice - 1]);
    }

    clearScreen();
    printBoxTop(60);
    printBoxLine("BOOKING DETAILS", 60, BOLD + GREEN);
    printBoxBottom(60);

    int equipID;
    cout << "\n"
         << CYAN << "  >> " << RESET << "Equipment ID: ";
    cin >> equipID;

    int index = findEquipmentIndex(equipID);

    if (index == -1)
    {
        cout << "\n"
             << RED << "  [X] ERROR: " << RESET << "Equipment ID not found!\n";
        pauseScreen();
        return;
    }

    if (!equipmentList[index].getAvailability())
    {
        cout << "\n"
             << RED << "  [X] ERROR: " << RESET << "Equipment not available!\n";
        if (equipmentList[index].getMaintenanceStatus() != "Good")
        {
            cout << YELLOW << "          Reason: " << equipmentList[index].getMaintenanceStatus() << RESET << "\n";
        }
        pauseScreen();
        return;
    }

    string bookingDate, startTime, endTime;
    int duration;

    cout << CYAN << "  >> " << RESET << "Date (YYYY-MM-DD) or ENTER for today: ";
    cin.ignore();
    getline(cin, bookingDate);
    if (bookingDate.empty())
        bookingDate = getCurrentDate();

    cout << CYAN << "  >> " << RESET << "Start Time (HH:MM): ";
    cin >> startTime;

    cout << CYAN << "  >> " << RESET << "End Time (HH:MM): ";
    cin >> endTime;

    cout << CYAN << "  >> " << RESET << "Duration (hours): ";
    cin >> duration;

    if (hasConflict(equipID, bookingDate, startTime, endTime))
    {
        cout << "\n"
             << RED << "  [X] ERROR: " << RESET << "Time slot conflict!\n";
        pauseScreen();
        return;
    }

    allBookings[bookingCount] = Booking(bookingCounter, currentUser.getUserID(),
                                        equipID, currentUser.getName(),
                                        equipmentList[index].getName(),
                                        bookingDate, startTime, endTime, duration);
    bookingCount++;

    cout << "\n";
    printBoxTop(60);
    printBoxLine("BOOKING SUCCESSFUL!", 60, BOLD + GREEN);
    printBoxBottom(60);

    cout << "\n"
         << GREEN << "  [OK]    " << RESET << "Booking ID: " << YELLOW << BOLD << bookingCounter << RESET << "\n";
    cout << CYAN << "          Date:   " << RESET << bookingDate << "\n";
    cout << CYAN << "          Time:   " << RESET << startTime << " - " << endTime << "\n";
    cout << CYAN << "          Status: " << RESET << YELLOW << "Pending Approval" << RESET << "\n";

    bookingCounter++;
    pauseScreen();
}

/* ================= VIEW MY BOOKINGS ================= */
void viewMyBookings(const User &currentUser)
{
    clearScreen();

    printBoxTop(80);
    printBoxLine("MY BOOKINGS", 80, BOLD + MAGENTA);
    printBoxBottom(80);

    cout << "\n";

    int found = 0;
    for (int i = 0; i < bookingCount; i++)
    {
        if (allBookings[i].getUserID() == currentUser.getUserID())
        {
            if (found == 0)
            {
                string headers[] = {"ID", "User", "Name", "Equip", "Date", "Time", "Status"};
                int widths[] = {6, 7, 17, 7, 13, 14, 14};
                printTableHeader(headers, 7, widths);
            }
            allBookings[i].displayInTable();
            found++;
        }
    }

    if (found == 0)
    {
        cout << YELLOW << "\n  [!] No bookings found.\n"
             << RESET;
    }
    else
    {
        string headers[] = {"ID", "User", "Name", "Equip", "Date", "Time", "Status"};
        int widths[] = {6, 7, 17, 7, 13, 14, 14};
        printTableFooter(7, widths);
        cout << "\n"
             << CYAN << "  Total Bookings: " << BOLD << found << RESET << "\n";
    }

    pauseScreen();
}

/* ================= VIEW ALL BOOKINGS ================= */
void viewAllBookings()
{
    clearScreen();

    printBoxTop(80);
    printBoxLine("ALL BOOKING REQUESTS", 80, BOLD + YELLOW);
    printBoxBottom(80);

    cout << "\n";

    if (bookingCount == 0)
    {
        cout << YELLOW << "\n  [!] No booking requests found.\n"
             << RESET;
    }
    else
    {
        string headers[] = {"ID", "User", "Name", "Equip", "Date", "Time", "Status"};
        int widths[] = {6, 7, 17, 7, 13, 14, 14};
        printTableHeader(headers, 7, widths);

        for (int i = 0; i < bookingCount; i++)
        {
            allBookings[i].displayInTable();
        }

        printTableFooter(7, widths);
        cout << "\n"
             << CYAN << "  Total Bookings: " << BOLD << bookingCount << RESET << "\n";
    }

    pauseScreen();
}

/* ================= APPROVE BOOKING ================= */
void approveBooking()
{
    clearScreen();
    printBoxTop(60);
    printBoxLine("APPROVE BOOKING", 60, BOLD + GREEN);
    printBoxBottom(60);

    int bookingID;
    cout << "\n"
         << CYAN << "  >> " << RESET << "Booking ID to approve: ";
    cin >> bookingID;

    bool found = false;
    for (int i = 0; i < bookingCount; i++)
    {
        if (allBookings[i].getBookingID() == bookingID)
        {
            found = true;
            if (allBookings[i].getStatus() == "Approved")
            {
                cout << "\n"
                     << CYAN << "  [i]     " << RESET << "INFO: Already approved!\n";
            }
            else if (allBookings[i].getStatus() == "Rejected")
            {
                cout << "\n"
                     << RED << "  [X] ERROR: " << RESET << "Cannot approve rejected booking!\n";
            }
            else
            {
                allBookings[i].setStatus("Approved");

                int equipIndex = findEquipmentIndex(allBookings[i].getEquipmentID());
                if (equipIndex != -1)
                {
                    equipmentList[equipIndex].setAvailability(false);
                }

                cout << "\n"
                     << GREEN << "  [OK]    " << RESET << "SUCCESS: Booking approved!\n";
            }
            break;
        }
    }

    if (!found)
    {
        cout << "\n"
             << RED << "  [X] ERROR: " << RESET << "Booking ID not found!\n";
    }

    pauseScreen();
}

/* ================= REJECT BOOKING ================= */
void rejectBooking()
{
    clearScreen();
    printBoxTop(60);
    printBoxLine("REJECT BOOKING", 60, BOLD + RED);
    printBoxBottom(60);

    int bookingID;
    cout << "\n"
         << CYAN << "  >> " << RESET << "Booking ID to reject: ";
    cin >> bookingID;

    bool found = false;
    for (int i = 0; i < bookingCount; i++)
    {
        if (allBookings[i].getBookingID() == bookingID)
        {
            found = true;
            if (allBookings[i].getStatus() == "Rejected")
            {
                cout << "\n"
                     << CYAN << "  [i]     " << RESET << "INFO: Already rejected!\n";
            }
            else if (allBookings[i].getStatus() == "Approved")
            {
                cout << "\n"
                     << RED << "  [X] ERROR: " << RESET << "Cannot reject approved booking!\n";
            }
            else
            {
                allBookings[i].setStatus("Rejected");
                cout << "\n"
                     << GREEN << "  [OK]    " << RESET << "SUCCESS: Booking rejected!\n";
            }
            break;
        }
    }

    if (!found)
    {
        cout << "\n"
             << RED << "  [X] ERROR: " << RESET << "Booking ID not found!\n";
    }

    pauseScreen();
}

/* ================= RETURN EQUIPMENT (STAFF) ================= */
void returnEquipmentStaff()
{
    clearScreen();
    printBoxTop(60);
    printBoxLine("RETURN EQUIPMENT", 60, BOLD + YELLOW);
    printBoxBottom(60);

    int bookingID;
    cout << "\n"
         << CYAN << "  >> " << RESET << "Booking ID to return: ";
    cin >> bookingID;

    bool found = false;
    for (int i = 0; i < bookingCount; i++)
    {
        if (allBookings[i].getBookingID() == bookingID)
        {
            found = true;
            if (allBookings[i].getStatus() != "Approved")
            {
                cout << "\n"
                     << RED << "  [X] ERROR: " << RESET << "Only approved bookings can be returned!\n";
            }
            else
            {
                int equipIndex = findEquipmentIndex(allBookings[i].getEquipmentID());
                if (equipIndex != -1)
                {
                    equipmentList[equipIndex].setAvailability(true);
                    equipmentList[equipIndex].addUsageHours(allBookings[i].getDuration());
                }

                allBookings[i].setStatus("Returned");
                cout << "\n"
                     << GREEN << "  [OK]    " << RESET << "SUCCESS: Equipment returned!\n";
            }
            break;
        }
    }

    if (!found)
    {
        cout << "\n"
             << RED << "  [X] ERROR: " << RESET << "Booking ID not found!\n";
    }

    pauseScreen();
}

/* ================= RETURN MY EQUIPMENT ================= */
void returnMyEquipment(const User &currentUser)
{
    clearScreen();
    printBoxTop(70);
    printBoxLine("RETURN MY EQUIPMENT", 70, BOLD + CYAN);
    printBoxBottom(70);

    cout << "\n"
         << BOLD << CYAN << "  Your Approved Bookings:" << RESET << "\n\n";

    int foundApproved = 0;
    for (int i = 0; i < bookingCount; i++)
    {
        if (allBookings[i].getUserID() == currentUser.getUserID() &&
            allBookings[i].getStatus() == "Approved")
        {
            cout << CYAN << "  >> " << RESET << "ID: " << YELLOW << allBookings[i].getBookingID() << RESET
                 << " | Equipment: " << allBookings[i].getEquipmentID()
                 << " | Date: " << allBookings[i].getBookingDate()
                 << " | Time: " << allBookings[i].getStartTime() << "-" << allBookings[i].getEndTime() << "\n";
            foundApproved++;
        }
    }

    if (foundApproved == 0)
    {
        cout << "\n"
             << RED << "  No approved bookings to return." << RESET << "\n";
        pauseScreen();
        return;
    }

    int bookingID;
    cout << "\n"
         << CYAN << "  >> " << RESET << "Booking ID to return: ";
    cin >> bookingID;

    bool found = false;
    for (int i = 0; i < bookingCount; i++)
    {
        if (allBookings[i].getBookingID() == bookingID &&
            allBookings[i].getUserID() == currentUser.getUserID())
        {
            found = true;
            if (allBookings[i].getStatus() != "Approved")
            {
                cout << "\n"
                     << RED << "  [X] ERROR: " << RESET << "Only approved bookings can be returned!\n";
            }
            else
            {
                int equipIndex = findEquipmentIndex(allBookings[i].getEquipmentID());
                if (equipIndex != -1)
                {
                    equipmentList[equipIndex].setAvailability(true);
                    equipmentList[equipIndex].addUsageHours(allBookings[i].getDuration());
                }

                allBookings[i].setStatus("Returned");

                cout << "\n"
                     << GREEN << "  [OK]    " << RESET << "SUCCESS: Equipment returned! Thank you.\n";
            }
            break;
        }
    }

    if (!found)
    {
        cout << "\n"
             << RED << "  [X] ERROR: " << RESET << "Invalid Booking ID!\n";
    }

    pauseScreen();
}

/* ================= STUDENT MENU ================= */
void studentMenu(const User &currentUser)
{
    int choice;

    do
    {
        clearScreen();

        printBoxTop(70);
        printBoxLine("", 70);
        printBoxLine("STUDENT DASHBOARD", 70, BOLD + WHITE + BG_BLUE);
        printBoxLine("", 70);
        printBoxBottom(70);

        cout << "\n";
        cout << "  " << YELLOW << "Welcome, " << BOLD << currentUser.getName() << RESET << YELLOW << "!" << RESET << "\n";
        cout << "  " << CYAN << "User ID: " << BOLD << currentUser.getUserID() << RESET << "\n";
        cout << "  " << CYAN << "Department: " << currentUser.getDepartment() << RESET << "\n\n";

        cout << CYAN << "  +--------------------------------+\n"
             << RESET;
        cout << CYAN << "  | " << RESET << "1. " << WHITE << "View Equipment         " << CYAN << "|\n"
             << RESET;
        cout << CYAN << "  | " << RESET << "2. " << GREEN << "Book Equipment         " << CYAN << "|\n"
             << RESET;
        cout << CYAN << "  | " << RESET << "3. " << MAGENTA << "My Bookings            " << CYAN << "|\n"
             << RESET;
        cout << CYAN << "  | " << RESET << "4. " << YELLOW << "Return Equipment       " << CYAN << "|\n"
             << RESET;
        cout << CYAN << "  | " << RESET << "5. " << RED << "Logout                 " << CYAN << "|\n"
             << RESET;
        cout << CYAN << "  +--------------------------------+\n"
             << RESET;

        cout << "\n  " << BOLD << "Choice: " << RESET;
        cin >> choice;

        if (choice == 1)
        {
            cout << "\n  Category: 1.Electronics 2.Biology 3.Chemistry 4.Physics 5.All\n  ";
            cout << YELLOW << "Select: " << RESET;
            int cat;
            cin >> cat;
            string categories[] = {"Electronics", "Biology", "Chemistry", "Physics", "All"};
            if (cat >= 1 && cat <= 5)
                viewEquipmentByCategory(categories[cat - 1]);
        }
        else if (choice == 2)
            bookEquipment(currentUser);
        else if (choice == 3)
            viewMyBookings(currentUser);
        else if (choice == 4)
            returnMyEquipment(currentUser);
        else if (choice == 5)
            cout << "\n"
                 << CYAN << "  Logging out...\n"
                 << RESET;
        else
        {
            cout << "\n"
                 << RED << "  [X] Invalid choice!\n"
                 << RESET;
            pauseScreen();
        }

    } while (choice != 5);
}

/* ================= LAB STAFF MENU ================= */
void labStaffMenu(const User &currentUser)
{
    int choice;

    do
    {
        clearScreen();

        printBoxTop(70);
        printBoxLine("", 70);
        printBoxLine("LAB STAFF DASHBOARD", 70, BOLD + WHITE + BG_GREEN);
        printBoxLine("", 70);
        printBoxBottom(70);

        cout << "\n";
        cout << "  " << YELLOW << "Welcome, " << BOLD << currentUser.getName() << RESET << YELLOW << "!" << RESET << "\n";
        cout << "  " << CYAN << "User ID: " << BOLD << currentUser.getUserID() << RESET << "\n\n";

        cout << MAGENTA << "  +-------------------------------------+\n"
             << RESET;
        cout << MAGENTA << "  | " << RESET << "1. " << WHITE << "View All Requests           " << MAGENTA << "|\n"
             << RESET;
        cout << MAGENTA << "  | " << RESET << "2. " << GREEN << "Approve Booking             " << MAGENTA << "|\n"
             << RESET;
        cout << MAGENTA << "  | " << RESET << "3. " << RED << "Reject Booking              " << MAGENTA << "|\n"
             << RESET;
        cout << MAGENTA << "  | " << RESET << "4. " << YELLOW << "Mark as Returned            " << MAGENTA << "|\n"
             << RESET;
        cout << MAGENTA << "  | " << RESET << "5. " << CYAN << "View Equipment              " << MAGENTA << "|\n"
             << RESET;
        cout << MAGENTA << "  | " << RESET << "6. " << RED << "Logout                      " << MAGENTA << "|\n"
             << RESET;
        cout << MAGENTA << "  +-------------------------------------+\n"
             << RESET;

        cout << "\n  " << BOLD << "Choice: " << RESET;
        cin >> choice;

        if (choice == 1)
            viewAllBookings();
        else if (choice == 2)
            approveBooking();
        else if (choice == 3)
            rejectBooking();
        else if (choice == 4)
            returnEquipmentStaff();
        else if (choice == 5)
        {
            cout << "\n  Category: 1.Electronics 2.Biology 3.Chemistry 4.Physics 5.All\n  ";
            cout << YELLOW << "Select: " << RESET;
            int cat;
            cin >> cat;
            string categories[] = {"Electronics", "Biology", "Chemistry", "Physics", "All"};
            if (cat >= 1 && cat <= 5)
                viewEquipmentByCategory(categories[cat - 1]);
        }
        else if (choice == 6)
            cout << "\n"
                 << CYAN << "  Logging out...\n"
                 << RESET;
        else
        {
            cout << "\n"
                 << RED << "  [X] Invalid choice!\n"
                 << RESET;
            pauseScreen();
        }

    } while (choice != 6);
}

/* ================= LOGIN ================= */
User login()
{
    clearScreen();

    printBoxTop(60);
    printBoxLine("", 60);
    printBoxLine("LOGIN", 60, BOLD + WHITE + BG_CYAN);
    printBoxLine("", 60);
    printBoxBottom(60);

    string role, name, dept;
    int userID;

    cout << "\n"
         << CYAN << "  >> " << RESET << "Role (Student/LabStaff): ";
    cin >> role;

    cout << CYAN << "  >> " << RESET << "User ID: ";
    cin >> userID;

    cin.ignore();
    cout << CYAN << "  >> " << RESET << "Name: ";
    getline(cin, name);

    if (role == "Student")
    {
        cout << CYAN << "  >> " << RESET << "Department: ";
        getline(cin, dept);
    }

    return User(userID, name, role, dept);
}

/* ================= MAIN ================= */
int main()
{
    initializeEquipment();
    int mainChoice;

    do
    {
        clearScreen();

        printBoxTop(70);
        printBoxLine("", 70);
        printBoxLine("LAB EQUIPMENT BOOKING SYSTEM", 70, BOLD + YELLOW);
        printBoxLine("Real-Time Management", 70, CYAN);
        printBoxLine("", 70);
        printBoxBottom(70);

        cout << "\n";
        cout << BLUE << "  +----------------------+\n"
             << RESET;
        cout << BLUE << "  | " << RESET << "1. " << GREEN << "Login            " << BLUE << "|\n"
             << RESET;
        cout << BLUE << "  | " << RESET << "2. " << RED << "Exit             " << BLUE << "|\n"
             << RESET;
        cout << BLUE << "  +----------------------+\n"
             << RESET;

        cout << "\n  " << BOLD << "Choice: " << RESET;
        cin >> mainChoice;

        if (mainChoice == 1)
        {
            User currentUser = login();

            if (currentUser.getRole() == "Student")
                studentMenu(currentUser);
            else if (currentUser.getRole() == "LabStaff")
                labStaffMenu(currentUser);
            else
            {
                cout << "\n"
                     << RED << "  [X] Invalid role!\n"
                     << RESET;
                pauseScreen();
            }
        }
        else if (mainChoice == 2)
        {
            clearScreen();
            printBoxTop(60);
            printBoxLine("", 60);
            printBoxLine("Thank you for using the system!", 60, BOLD + GREEN);
            printBoxLine("", 60);
            printBoxBottom(60);
            cout << "\n";
        }
        else
        {
            cout << "\n"
                 << RED << "  [X] Invalid choice!\n"
                 << RESET;
            pauseScreen();
        }

    } while (mainChoice != 2);

    return 0;
}