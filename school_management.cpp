#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <limits>
#include <sys/stat.h>
#include <sys/types.h>
#ifdef _WIN32
#include <direct.h>
#endif

// Student class definition
class Student
{
public:
    std::string user;
    std::string rollno;
    std::string school_name;
    std::string teacher_name;
    std::string full_name;
    std::string date_of_birth;
    std::string parent_name;
    std::string place;
    std::string subjects;
    std::string marks_of_subjects;

    Student() {}
};

// SchoolManagementSystem class
class SchoolManagementSystem
{
private:
    // Helper methods
    void clearInputBuffer();
    void createDirectoryIfNotExists(const std::string &path);

    // File operations
    void fileCreation(const std::string &path);
    bool checkPassword(const std::string &username, const std::string &password, int op, const std::string &path);

    // User type selection
    int optionSelect();

    // Page functions
    void teacherPage();
    void studentPage(const std::string &username);
    void otherPage();

public:
    // Constructor
    SchoolManagementSystem();

    // Main menu and navigation
    void displayMainMenu();
    void signUp();
    void login();
};

// Constructor - creates necessary directories
SchoolManagementSystem::SchoolManagementSystem()
{
    createDirectoryIfNotExists("users");
    createDirectoryIfNotExists("users/teacher");
    createDirectoryIfNotExists("users/student");
    createDirectoryIfNotExists("users/other");
    createDirectoryIfNotExists("Marks");
}

// Clear input buffer
void SchoolManagementSystem::clearInputBuffer()
{
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// Create directory if it doesn't exist
void SchoolManagementSystem::createDirectoryIfNotExists(const std::string &path)
{
#ifdef _WIN32
    _mkdir(path.c_str());
#else
    mkdir(path.c_str(), 0777);
#endif
}

// Display main menu
void SchoolManagementSystem::displayMainMenu()
{
    std::cout << "\n===========================================" << std::endl;
    std::cout << "   WELCOME TO SCHOOL MANAGEMENT SYSTEM" << std::endl;
    std::cout << "===========================================" << std::endl;
    std::cout << "Choose an option:" << std::endl;
    std::cout << "  1. Login" << std::endl;
    std::cout << "  2. Sign Up" << std::endl;
    std::cout << "  3. Exit" << std::endl;
    std::cout << "===========================================" << std::endl;
    std::cout << "Enter your choice: ";

    int ops;
    if (!(std::cin >> ops))
    {
        clearInputBuffer();
        std::cout << "\nInvalid input! Please enter a number." << std::endl;
        displayMainMenu();
        return;
    }
    clearInputBuffer();

    switch (ops)
    {
    case 1:
        login();
        break;
    case 2:
        signUp();
        break;
    case 3:
        std::cout << "\n===========================================" << std::endl;
        std::cout << "Thank you for using School Management System!" << std::endl;
        std::cout << "===========================================" << std::endl;
        std::exit(0);
    default:
        std::cout << "\nInvalid option! Please try again." << std::endl;
        displayMainMenu();
    }
}

// Select user category
int SchoolManagementSystem::optionSelect()
{
    std::cout << "\nChoose required category:" << std::endl;
    std::cout << "  1. Teacher" << std::endl;
    std::cout << "  2. Student" << std::endl;
    std::cout << "  3. Other" << std::endl;
    std::cout << "Enter your choice: ";

    int op;
    if (!(std::cin >> op))
    {
        clearInputBuffer();
        return -1;
    }
    clearInputBuffer();

    return op;
}

// Sign up function
void SchoolManagementSystem::signUp()
{
    std::cout << "\n===========================================" << std::endl;
    std::cout << "              SIGN UP PAGE" << std::endl;
    std::cout << "===========================================" << std::endl;

    std::string user;
    std::cout << "Enter username: ";
    std::getline(std::cin, user);

    if (user.empty())
    {
        std::cout << "\nUsername cannot be empty!" << std::endl;
        displayMainMenu();
        return;
    }

    int ops = optionSelect();
    std::string path;

    switch (ops)
    {
    case 1:
        path = "users/teacher/" + user + ".txt";
        break;
    case 2:
        path = "users/student/" + user + ".txt";
        break;
    case 3:
        path = "users/other/" + user + ".txt";
        break;
    default:
        std::cout << "\nInvalid option! Please try again." << std::endl;
        signUp();
        return;
    }

    fileCreation(path);
}

// File creation function
void SchoolManagementSystem::fileCreation(const std::string &path)
{
    std::ifstream file_check(path.c_str());

    if (file_check.is_open())
    {
        file_check.close();
        std::cout << "\n===========================================" << std::endl;
        std::cout << "User already exists! Please try another username." << std::endl;
        std::cout << "===========================================" << std::endl;
        displayMainMenu();
        return;
    }

    std::string password;
    std::cout << "Enter password: ";
    std::getline(std::cin, password);

    if (password.empty())
    {
        std::cout << "\nPassword cannot be empty!" << std::endl;
        displayMainMenu();
        return;
    }

    std::ofstream file_out(path.c_str());
    if (!file_out.is_open())
    {
        std::cout << "\n===========================================" << std::endl;
        std::cout << "Error: Could not create user file!" << std::endl;
        std::cout << "===========================================" << std::endl;
        displayMainMenu();
        return;
    }

    file_out << password;
    file_out.close();

    std::cout << "\n===========================================" << std::endl;
    std::cout << "  YOUR ACCOUNT IS CREATED SUCCESSFULLY!" << std::endl;
    std::cout << "===========================================" << std::endl;
    displayMainMenu();
}

// Login function
void SchoolManagementSystem::login()
{
    std::cout << "\n===========================================" << std::endl;
    std::cout << "               LOGIN PAGE" << std::endl;
    std::cout << "===========================================" << std::endl;

    std::string username, password;

    std::cout << "Enter username: ";
    std::getline(std::cin, username);

    if (username.empty())
    {
        std::cout << "\nUsername cannot be empty!" << std::endl;
        displayMainMenu();
        return;
    }

    std::cout << "Enter password: ";
    std::getline(std::cin, password);

    if (password.empty())
    {
        std::cout << "\nPassword cannot be empty!" << std::endl;
        displayMainMenu();
        return;
    }

    int op = optionSelect();
    std::string path;

    switch (op)
    {
    case 1:
        path = "users/teacher/";
        break;
    case 2:
        path = "users/student/";
        break;
    case 3:
        path = "users/other/";
        break;
    default:
        std::cout << "\nInvalid option!" << std::endl;
        displayMainMenu();
        return;
    }

    if (!checkPassword(username, password, op, path))
    {
        // Password was incorrect, try again
        login();
    }
}

// Password verification function
bool SchoolManagementSystem::checkPassword(const std::string &username, const std::string &password,int op, const std::string &path)
{
    std::string full_path = path + username + ".txt";

    std::ifstream file3(full_path.c_str());

    if (!file3.is_open())
    {
        std::cout << "\n===========================================" << std::endl;
        std::cout << "Error: Username not found! Please try again." << std::endl;
        std::cout << "===========================================" << std::endl;
        return false;
    }

    std::string pass_origin;
    std::getline(file3, pass_origin);
    file3.close();

    if (password == pass_origin)
    {
        std::cout << "\n===========================================" << std::endl;
        std::cout << "         LOGIN SUCCESSFUL!" << std::endl;
        std::cout << "===========================================" << std::endl;

        switch (op)
        {
        case 1:
            teacherPage();
            break;
        case 2:
            studentPage(username);
            break;
        case 3:
            otherPage();
            break;
        }
        return true;
    }
    else
    {
        std::cout << "\n===========================================" << std::endl;
        std::cout << "Wrong password! Please try again." << std::endl;
        std::cout << "===========================================" << std::endl;
        return false;
    }
}

// Teacher function
void SchoolManagementSystem::teacherPage()
{
    std::cout << "\n===========================================" << std::endl;
    std::cout << "             TEACHER PAGE" << std::endl;
    std::cout << "===========================================" << std::endl;

    Student s1;

    std::cout << "\nEnter student details:" << std::endl;
    std::cout << "---------------------" << std::endl;

    std::cout << "Student name: ";
    std::getline(std::cin, s1.full_name);

    std::cout << "Parent name: ";
    std::getline(std::cin, s1.parent_name);

    std::cout << "Place: ";
    std::getline(std::cin, s1.place);

    std::cout << "Date of Birth (DD/MM/YYYY): ";
    std::getline(std::cin, s1.date_of_birth);

    std::cout << "School name: ";
    std::getline(std::cin, s1.school_name);

    std::cout << "Roll no: ";
    std::getline(std::cin, s1.rollno);

    std::cout << "Subject: ";
    std::getline(std::cin, s1.subjects);

    std::cout << "Marks: ";
    std::getline(std::cin, s1.marks_of_subjects);

    if (s1.full_name.empty())
    {
        std::cout << "\nStudent name cannot be empty!" << std::endl;
        displayMainMenu();
        return;
    }

    std::string path = "Marks/" + s1.full_name + ".txt";

    std::ofstream file(path.c_str(), std::ios::app);
    if (!file.is_open())
    {
        std::cout << "\n===========================================" << std::endl;
        std::cout << "Error: Could not open file " << path << std::endl;
        std::cout << "===========================================" << std::endl;
        displayMainMenu();
        return;
    }

    file << "\n-----------------------------------------" << std::endl;
    file << "Student Name      : " << s1.full_name << std::endl;
    file << "Date of Birth     : " << s1.date_of_birth << std::endl;
    file << "Parent's Name     : " << s1.parent_name << std::endl;
    file << "Place             : " << s1.place << std::endl;
    file << "School            : " << s1.school_name << std::endl;
    file << "Roll No           : " << s1.rollno << std::endl;
    file << "Subject           : " << s1.subjects << std::endl;
    file << "Marks             : " << s1.marks_of_subjects << std::endl;
    file << "-----------------------------------------" << std::endl;

    file.close();

    std::cout << "\n===========================================" << std::endl;
    std::cout << "  Student record saved successfully!" << std::endl;
    std::cout << "===========================================" << std::endl;

    std::cout << "\nPress Enter to continue...";
    std::cin.get();
    displayMainMenu();
}

// Student function
void SchoolManagementSystem::studentPage(const std::string &username __attribute__((unused)))
{
    std::cout << "\n===========================================" << std::endl;
    std::cout << "             STUDENT PAGE" << std::endl;
    std::cout << "===========================================" << std::endl;

    std::string name;

    std::cout << "\nEnter your name to view records: ";
    std::getline(std::cin, name);

    if (name.empty())
    {
        std::cout << "\nName cannot be empty!" << std::endl;
        displayMainMenu();
        return;
    }

    std::string path = "Marks/" + name + ".txt";

    std::ifstream file0(path.c_str());

    if (!file0.is_open())
    {
        std::cout << "\n===========================================" << std::endl;
        std::cout << "Error: Could not find records for '" << name << "'" << std::endl;
        std::cout << "Make sure the name matches exactly as entered by teacher." << std::endl;
        std::cout << "===========================================" << std::endl;
        displayMainMenu();
        return;
    }

    std::cout << "\n===========================================" << std::endl;
    std::cout << "          STUDENT DETAILS" << std::endl;
    std::cout << "===========================================" << std::endl;

    std::string line;
    while (std::getline(file0, line))
    {
        std::cout << line << std::endl;
    }

    file0.close();

    std::cout << "\n===========================================" << std::endl;
    std::cout << "Press Enter to continue...";
    std::cin.get();
    displayMainMenu();
}

// Other function
void SchoolManagementSystem::otherPage()
{
    std::cout << "\n===========================================" << std::endl;
    std::cout << "              OTHER PAGE" << std::endl;
    std::cout << "===========================================" << std::endl;
    std::cout << "\nThis section is under development." << std::endl;
    std::cout << "Please check back later for updates." << std::endl;
    std::cout << "===========================================" << std::endl;

    std::cout << "\nPress Enter to continue...";
    std::cin.get();
    displayMainMenu();
}

// Main function
int main()
{
    try
    {
        SchoolManagementSystem sms;
        sms.displayMainMenu();
    }
    catch (const std::exception &e)
    {
        std::cerr << "\nAn error occurred: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
