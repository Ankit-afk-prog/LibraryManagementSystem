// =============================================================================
// File: Utils.h
// Description: Utility functions, constants, and console formatting helpers
// =============================================================================

#ifndef UTILS_H
#define UTILS_H

#include <iostream>
#include <string>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <thread>
#include <limits>

#ifdef _WIN32
    #include <conio.h>
    #include <windows.h>
#else
    #include <termios.h>
    #include <unistd.h>
#endif

namespace Utils {

// =============================================================================
// Console Colors (Windows-compatible ANSI codes)
// =============================================================================
namespace Color {
    const std::string RESET   = "\033[0m";
    const std::string RED     = "\033[31m";
    const std::string GREEN   = "\033[32m";
    const std::string YELLOW  = "\033[33m";
    const std::string BLUE    = "\033[34m";
    const std::string MAGENTA = "\033[35m";
    const std::string CYAN    = "\033[36m";
    const std::string WHITE   = "\033[37m";
    const std::string BOLD    = "\033[1m";
}

// =============================================================================
// Enable ANSI colors on Windows console
// =============================================================================
inline void enableConsoleColors() {
#ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
#endif
}

// =============================================================================
// Clear console screen
// =============================================================================
inline void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// =============================================================================
// Pause and wait for user input
// =============================================================================
inline void pause() {
    std::cout << "\n" << Color::CYAN << "Press Enter to continue..." 
              << Color::RESET;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();
}

// =============================================================================
// Password input with masking
// =============================================================================
inline std::string getPassword() {
    std::string password;
#ifdef _WIN32
    char ch;
    while ((ch = _getch()) != '\r') {  // Enter key
        if (ch == '\b') {  // Backspace
            if (!password.empty()) {
                password.pop_back();
                std::cout << "\b \b";
            }
        } else {
            password += ch;
            std::cout << '*';
        }
    }
    std::cout << '\n';
#else
    termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~ECHO;
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    
    std::getline(std::cin, password);
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    std::cout << '\n';
#endif
    return password;
}

// =============================================================================
// Get current date and time as formatted string
// =============================================================================
inline std::string getCurrentDateTime() {
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    std::stringstream ss;
    ss << std::put_time(std::localtime(&time), "%Y-%m-%d %H:%M:%S");
    return ss.str();
}

// =============================================================================
// Get current date only (YYYY-MM-DD)
// =============================================================================
inline std::string getCurrentDate() {
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    std::stringstream ss;
    ss << std::put_time(std::localtime(&time), "%Y-%m-%d");
    return ss.str();
}

// =============================================================================
// Calculate days between two dates (format: YYYY-MM-DD)
// =============================================================================
inline int daysBetween(const std::string& date1, const std::string& date2) {
    std::tm tm1 = {}, tm2 = {};
    std::istringstream ss1(date1), ss2(date2);
    ss1 >> std::get_time(&tm1, "%Y-%m-%d");
    ss2 >> std::get_time(&tm2, "%Y-%m-%d");
    
    auto time1 = std::mktime(&tm1);
    auto time2 = std::mktime(&tm2);
    
    auto diff = std::difftime(time2, time1);
    return static_cast<int>(diff / (60 * 60 * 24));
}

// =============================================================================
// Loading animation
// =============================================================================
inline void showLoading(const std::string& message, int durationMs = 1000) {
    const char spinner[] = {'|', '/', '-', '\\'};
    int iterations = durationMs / 100;
    
    for (int i = 0; i < iterations; ++i) {
        std::cout << "\r" << Color::YELLOW << message << " " 
                  << spinner[i % 4] << Color::RESET << std::flush;
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    std::cout << "\r" << message << " " << Color::GREEN << "✓" 
              << Color::RESET << "   \n";
}

// =============================================================================
// Print decorative line
// =============================================================================
inline void printLine(char ch = '=', int length = 55) {
    std::cout << std::string(length, ch) << '\n';
}

// =============================================================================
// Print centered text
// =============================================================================
inline void printCentered(const std::string& text, int width = 55) {
    int padding = (width - static_cast<int>(text.length())) / 2;
    if (padding > 0) {
        std::cout << std::string(padding, ' ');
    }
    std::cout << text << '\n';
}

// =============================================================================
// Print colored header box
// =============================================================================
inline void printHeader(const std::string& title) {
    std::cout << Color::CYAN << Color::BOLD;
    printLine('=');
    printCentered(title);
    printLine('=');
    std::cout << Color::RESET;
}

// =============================================================================
// Print success message
// =============================================================================
inline void printSuccess(const std::string& message) {
    std::cout << Color::GREEN << "[✓] " << message << Color::RESET << '\n';
}

// =============================================================================
// Print error message
// =============================================================================
inline void printError(const std::string& message) {
    std::cout << Color::RED << "[✗] " << message << Color::RESET << '\n';
}

// =============================================================================
// Print warning message
// =============================================================================
inline void printWarning(const std::string& message) {
    std::cout << Color::YELLOW << "[!] " << message << Color::RESET << '\n';
}

// =============================================================================
// Print info message
// =============================================================================
inline void printInfo(const std::string& message) {
    std::cout << Color::BLUE << "[i] " << message << Color::RESET << '\n';
}

// =============================================================================
// Safe integer input
// =============================================================================
inline int getIntInput(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        printError("Invalid input. Please enter a number.");
    }
}

// =============================================================================
// Safe string input (non-empty)
// =============================================================================
inline std::string getStringInput(const std::string& prompt, bool allowEmpty = false) {
    std::string input;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, input);
        
        // Trim whitespace
        size_t start = input.find_first_not_of(" \t");
        size_t end = input.find_last_not_of(" \t");
        
        if (start == std::string::npos) {
            input = "";
        } else {
            input = input.substr(start, end - start + 1);
        }
        
        if (!input.empty() || allowEmpty) {
            return input;
        }
        printError("Input cannot be empty. Please try again.");
    }
}

// =============================================================================
// Generate unique ID with prefix
// =============================================================================
inline std::string generateId(const std::string& prefix, int counter) {
    std::stringstream ss;
    ss << prefix << std::setw(4) << std::setfill('0') << counter;
    return ss.str();
}

// =============================================================================
// Convert string to lowercase
// =============================================================================
inline std::string toLower(const std::string& str) {
    std::string result = str;
    for (char& c : result) {
        c = std::tolower(c);
    }
    return result;
}

// =============================================================================
// Check if string contains substring (case-insensitive)
// =============================================================================
inline bool containsIgnoreCase(const std::string& haystack, 
                                const std::string& needle) {
    return toLower(haystack).find(toLower(needle)) != std::string::npos;
}

}  // namespace Utils

#endif  // UTILS_H
