#include "UI.h"
#include "Seat.h"
#include <iostream>
#include <chrono>
#include <thread>
#include <iomanip>
#include <sstream>

const std::string UI::RESET = "\033[0m";
const std::string UI::BLACK = "\033[30m";
const std::string UI::RED = "\033[31m";
const std::string UI::GREEN = "\033[32m";
const std::string UI::YELLOW = "\033[33m";
const std::string UI::BLUE = "\033[34m";
const std::string UI::MAGENTA = "\033[34m";
const std::string UI::CYAN = "\033[36m";
const std::string UI::WHITE = "\033[37m";
const std::string UI::BOLD = "\033[1m";
const std::string UI::UNDERLINE = "\033[4m";

void UI::clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void UI::displayHeader() {
    clearScreen();

    std::cout << CYAN << BOLD << "╔════════════════════════════════════════════════════════════════╗" << RESET << std::endl;
    std::cout << CYAN << BOLD << "║" << RESET << std::endl;
    std::cout << CYAN << BOLD << "║    " << MAGENTA << "🎬  CINÉMA DU MAX - SYSTÈME DE RÉSERVATION INTELLIGENT  🎬" << RESET << std::endl;
    std::cout << CYAN << BOLD << "║" << RESET << std::endl;
    std::cout << CYAN << BOLD << "║    " << YELLOW << "Expérience Cinématographique qui PIGE" << RESET << std::endl;
    std::cout << CYAN << BOLD << "║" << RESET << std::endl;
    std::cout << CYAN << BOLD << "╚════════════════════════════════════════════════════════════════╝" << RESET << std::endl;
    std::cout << std::endl;
}

void UI::displayMenu() {
    std::cout << BOLD << BLUE << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << RESET << std::endl;
    std::cout << BOLD << "📋 " << CYAN << "MENU PRINCIPAL" << RESET << std::endl;
    std::cout << BOLD << BLUE << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << RESET << std::endl;

    std::vector<std::string> menuItems = {
        "🎫  Réserver un siège unique",
        "👨‍👩‍👧‍👦  Réserver des sièges adjacents (groupe)",
        "📍  Réserver des sièges spécifiques",
        "🗺️   Afficher plan des sièges",
        "📊  Afficher statistiques en temps réel",
        "🎭  Simulation automatique",
        "🚪  Quitter le système"
    };

    for (size_t i = 0; i < menuItems.size(); i++) {
        std::cout << "  " << BOLD << i + 1 << ". " << WHITE << menuItems[i] << RESET << std::endl;
        if (i < menuItems.size() - 1) {
            std::cout << "     " << std::string(60, '-') << std::endl;
        }
    }

    std::cout << BOLD << BLUE << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << RESET << std::endl;
    std::cout << "💡 " << YELLOW << "Votre choix" << RESET << " [" << GREEN << "1-7" << RESET << "]: ";
}

void UI::displaySeatMap(const std::vector<std::shared_ptr<Seat>>& seats, int totalSeats) {
    int availableCount = 0;
    for (const auto& seat : seats) {
        if (seat->isAvailable()) availableCount++;
    }

    std::cout << BOLD << BLUE << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << RESET << std::endl;
    std::cout << BOLD << "🗺️  " << CYAN << "PLAN DES SIÈGES - SALLE PRINCIPALE" << RESET << std::endl;
    std::cout << "   " << GREEN << "✅ Disponible: " << availableCount << "/" << totalSeats << RESET;
    std::cout << " | " << RED << "❌ Occupé: " << (totalSeats - availableCount) << RESET << std::endl;
    std::cout << BOLD << BLUE << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << RESET << std::endl;
    std::cout << std::endl;

    std::cout << "      ";
    for (int i = 1; i <= 10; i++) {
        std::cout << std::setw(3) << i << " ";
    }
    std::cout << std::endl;

    std::cout << "     +";
    for (int i = 0; i < 10; i++) {
        std::cout << "----";
    }
    std::cout << "+" << std::endl;

    int rows = (totalSeats + 9) / 10;
    for (int row = 0; row < rows; row++) {
        std::cout << " " << std::setw(2) << (row + 1) << " | ";
        for (int col = 0; col < 10; col++) {
            int seatIndex = row * 10 + col;
            if (seatIndex < totalSeats) {
                if (seats[seatIndex]->isAvailable()) {
                    std::cout << GREEN << "[" << std::setw(2) << (seatIndex + 1) << "]" << RESET << " ";
                } else {
                    std::cout << RED << "[XX]" << RESET << " ";
                }
            } else {
                std::cout << "    ";
            }
        }
        std::cout << "|" << std::endl;
    }

    std::cout << "     +";
    for (int i = 0; i < 10; i++) {
        std::cout << "----";
    }
    std::cout << "+" << std::endl;

    std::cout << std::endl;
    std::cout << BOLD << "🎭 " << YELLOW << "ÉCRAN PRINCIPAL" << RESET << std::endl;
    std::cout << "   " << std::string(50, '=') << std::endl;
    std::cout << "   " << "█ CINÉMA DU MAX - FILM EN COURS █" << std::endl;
    std::cout << "   " << std::string(50, '=') << std::endl;
    std::cout << std::endl;
}

void UI::displayStatistics(int totalSeats, int availableSeats, int successful, int failed, int totalRequests) {
    double successRate = totalRequests > 0 ? (successful * 100.0) / totalRequests : 0;
    double occupancyRate = ((totalSeats - availableSeats) * 100.0) / totalSeats;

    std::cout << BOLD << BLUE << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << RESET << std::endl;
    std::cout << BOLD << "📊 " << CYAN << "STATISTIQUES EN TEMPS RÉEL" << RESET << std::endl;
    std::cout << BOLD << BLUE << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << RESET << std::endl;

    std::vector<std::pair<std::string, std::string>> metrics = {
        {"🎯 Capacité totale", std::to_string(totalSeats) + " sièges"},
        {"✅ Sièges disponibles", std::to_string(availableSeats) + " (" + std::to_string((int)((availableSeats * 100.0) / totalSeats)) + "%)"},
        {"❌ Sièges occupés", std::to_string(totalSeats - availableSeats) + " (" + std::to_string((int)occupancyRate) + "%)"},
        {"📨 Requêtes traitées", std::to_string(totalRequests)},
        {"🎫 Réservations réussies", std::to_string(successful)},
        {"🚫 Réservations échouées", std::to_string(failed)},
        {"📈 Taux de succès", std::to_string((int)successRate) + "%"}
    };

    for (const auto& metric : metrics) {
        std::cout << "  " << BOLD << metric.first << RESET << std::string(25 - metric.first.length(), ' ')
                  << " : " << GREEN << metric.second << RESET << std::endl;
    }

    std::cout << std::endl << "  " << BOLD << "📊 Niveau d'occupation:" << RESET << std::endl;
    std::cout << "  [";
    int bars = (occupancyRate / 100.0) * 40;
    for (int i = 0; i < 40; i++) {
        if (i < bars) {
            if (occupancyRate < 50) std::cout << GREEN;
            else if (occupancyRate < 80) std::cout << YELLOW;
            else std::cout << RED;
            std::cout << "█" << RESET;
        } else {
            std::cout << " ";
        }
    }
    std::cout << "] " << (int)occupancyRate << "%" << std::endl;
}

void UI::printColored(const std::string& text, const std::string& color) {
    std::cout << color << text << RESET;
}

void UI::printSuccess(const std::string& text) {
    std::cout << GREEN << "✅ " << text << RESET << std::endl;
}

void UI::printError(const std::string& text) {
    std::cout << RED << "❌ " << text << RESET << std::endl;
}

void UI::printWarning(const std::string& text) {
    std::cout << YELLOW << "⚠️  " << text << RESET << std::endl;
}

void UI::printInfo(const std::string& text) {
    std::cout << CYAN << "💡 " << text << RESET << std::endl;
}

void UI::loadingAnimation(const std::string& message, int duration) {
    std::cout << BOLD << BLUE << "⏳ " << message << RESET;
    std::cout.flush();

    for (int i = 0; i < duration * 2; i++) {
        std::cout << BLUE << " █" << RESET;
        std::cout.flush();
        std::this_thread::sleep_for(std::chrono::milliseconds(250));
    }
    std::cout << " " << GREEN << "✓ Terminé!" << RESET << std::endl;
}

void UI::typewriterEffect(const std::string& text, int delay) {
    for (char c : text) {
        std::cout << c << std::flush;
        std::this_thread::sleep_for(std::chrono::milliseconds(delay));
    }
    std::cout << std::endl;
}

int UI::getChoice(int min, int max) {
    int choice;
    while (true) {
        std::cin >> choice;
        if (std::cin.fail() || choice < min || choice > max) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << RED << "❌ Choix invalide! Veuillez entrer un nombre entre "
                      << min << " et " << max << ": " << RESET;
        } else {
            std::cin.ignore(10000, '\n');
            return choice;
        }
    }
}

std::string UI::getStringInput(const std::string& prompt) {
    std::string input;
    std::cout << CYAN << prompt << RESET;
    std::getline(std::cin, input);
    return input;
}

int UI::getIntInput(const std::string& prompt, int min, int max) {
    int value;
    while (true) {
        std::cout << CYAN << prompt << RESET;
        std::cin >> value;
        if (std::cin.fail() || value < min || value > max) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << RED << "❌ Valeur invalide! Doit être entre " << min << " et " << max << RESET << std::endl;
        } else {
            std::cin.ignore(10000, '\n');
            return value;
        }
    }
}
