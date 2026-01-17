#ifndef UI_H
#define UI_H

#include <iostream>
#include <string>
#include <vector>
#include <memory>

class Seat;

class UI {
public:
    static const std::string RESET;
    static const std::string BLACK;
    static const std::string RED;
    static const std::string GREEN;
    static const std::string YELLOW;
    static const std::string BLUE;
    static const std::string MAGENTA;
    static const std::string CYAN;
    static const std::string WHITE;
    static const std::string BOLD;
    static const std::string UNDERLINE;

    static void clearScreen();
    static void displayHeader();
    static void displayMenu();
    static void displaySeatMap(const std::vector<std::shared_ptr<Seat>>& seats, int totalSeats);
    static void displayStatistics(int totalSeats, int availableSeats, int successful, int failed, int totalRequests);
    static void printColored(const std::string& text, const std::string& color);
    static void printSuccess(const std::string& text);
    static void printError(const std::string& text);
    static void printWarning(const std::string& text);
    static void printInfo(const std::string& text);
    static void loadingAnimation(const std::string& message, int duration = 2);

    static int getChoice(int min, int max);
    static std::string getStringInput(const std::string& prompt);
    static int getIntInput(const std::string& prompt, int min, int max);

    static void typewriterEffect(const std::string& text, int delay = 50);
};

#endif // UI_H
