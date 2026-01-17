#include <iostream>
#include <cstdlib>
#include <thread>
#include <chrono>
#include "CinemaSystem.h"
#include "UI.h"

void displayWelcome() {
    UI::clearScreen();
    std::cout << UI::MAGENTA << UI::BOLD << "╔════════════════════════════════════════════════════════════════╗" << UI::RESET << std::endl;
    std::cout << UI::MAGENTA << UI::BOLD << "║" << UI::RESET << std::endl;
    std::cout << UI::MAGENTA << UI::BOLD << "║    " << UI::CYAN << "🎬  CINÉMA DU MAX - SYSTÈME DE RÉSERVATION  🎬" << UI::RESET << std::endl;
    std::cout << UI::MAGENTA << UI::BOLD << "║" << UI::RESET << std::endl;
    std::cout << UI::MAGENTA << UI::BOLD << "║    " << UI::YELLOW << "    Expérience Cinématographique qui PIGE!" << UI::RESET << std::endl;
    std::cout << UI::MAGENTA << UI::BOLD << "║" << UI::RESET << std::endl;
    std::cout << UI::MAGENTA << UI::BOLD << "╚════════════════════════════════════════════════════════════════╝" << UI::RESET << std::endl;
    std::cout << std::endl;
}

void reserveSingleSeat(CinemaSystem& cinema) {
    UI::clearScreen();
    UI::displayHeader();

    std::cout << UI::BOLD << UI::BLUE << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << UI::RESET << std::endl;
    std::cout << UI::BOLD << "🎫 " << UI::CYAN << "RÉSERVATION DE SIÈGE UNIQUE" << UI::RESET << std::endl;
    std::cout << UI::BOLD << UI::BLUE << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << UI::RESET << std::endl;
    std::cout << std::endl;

    std::string userId = UI::getStringInput("👤 ID Utilisateur: ");
    int seatNumber = UI::getIntInput("💺 Numéro de siège: ", 1, cinema.getHallCapacity());

    UI::loadingAnimation("Traitement de la réservation", 2);

    if (cinema.reserveSeat(userId, seatNumber)) {
        UI::printSuccess("Demande de réservation envoyée avec succès!");
    } else {
        UI::printError("Erreur lors de la demande de réservation");
    }
}

void reserveGroupSeats(CinemaSystem& cinema) {
    UI::clearScreen();
    UI::displayHeader();

    std::cout << UI::BOLD << UI::BLUE << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << UI::RESET << std::endl;
    std::cout << UI::BOLD << "👨‍👩‍👧‍👦 " << UI::CYAN << "RÉSERVATION DE SIÈGES ADJACENTS" << UI::RESET << std::endl;
    std::cout << UI::BOLD << UI::BLUE << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << UI::RESET << std::endl;
    std::cout << std::endl;

    std::string userId = UI::getStringInput("👤 ID Utilisateur: ");
    int numSeats = UI::getIntInput("👥 Nombre de sièges: ", 1, 10);
    int preferredStart = UI::getIntInput("📍 Siège de départ préféré (-1 pour automatique): ", -1, cinema.getHallCapacity());

    UI::loadingAnimation("Recherche de sièges adjacents", 3);

    if (cinema.reserveGroupSeats(userId, numSeats, preferredStart)) {
        UI::printSuccess("Réservation de groupe envoyée avec succès!");
    } else {
        UI::printError("Aucun groupe de sièges disponible pour cette configuration");
    }
}

void reserveSpecificSeats(CinemaSystem& cinema) {
    UI::clearScreen();
    UI::displayHeader();

    std::cout << UI::BOLD << UI::BLUE << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << UI::RESET << std::endl;
    std::cout << UI::BOLD << "📍 " << UI::CYAN << "RÉSERVATION DE SIÈGES SPÉCIFIQUES" << UI::RESET << std::endl;
    std::cout << UI::BOLD << UI::BLUE << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << UI::RESET << std::endl;
    std::cout << std::endl;

    std::string userId = UI::getStringInput("👤 ID Utilisateur: ");
    int numSeats = UI::getIntInput("🎫 Nombre de sièges spécifiques: ", 1, 10);

    std::vector<int> seatNumbers;
    std::cout << UI::CYAN << "💺 Entrez les numéros de sièges (un par ligne):" << UI::RESET << std::endl;
    for (int i = 0; i < numSeats; i++) {
        int seat = UI::getIntInput("  → ", 1, cinema.getHallCapacity());
        seatNumbers.push_back(seat);
    }

    UI::loadingAnimation("Vérification des sièges", 2);

    if (cinema.reserveSpecificSeats(userId, seatNumbers)) {
        UI::printSuccess("Réservation spécifique envoyée avec succès!");
    } else {
        UI::printError("Erreur dans la réservation spécifique");
    }
}

void displaySeatMap(CinemaSystem& cinema) {
    UI::clearScreen();
    UI::displayHeader();
    cinema.displayStatus();

    std::cout << std::endl;
    UI::printInfo("Appuyez sur Entrée pour retourner au menu...");
    std::cin.ignore();
    std::cin.get();
}

void displayStatistics(CinemaSystem& cinema) {
    UI::clearScreen();
    UI::displayHeader();
    cinema.showStatistics();

    std::cout << std::endl;
    UI::printInfo("Appuyez sur Entrée pour retourner au menu...");
    std::cin.ignore();
    std::cin.get();
}

void displayReservationsWithTime(CinemaSystem& cinema) {
    UI::clearScreen();
    UI::displayHeader();

    std::cout << UI::BOLD << UI::BLUE << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << UI::RESET << std::endl;
    std::cout << UI::BOLD << "⏰ " << UI::CYAN << "HORODATAGE DES RÉSERVATIONS" << UI::RESET << std::endl;
    std::cout << UI::BOLD << UI::BLUE << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << UI::RESET << std::endl;
    std::cout << std::endl;

    cinema.showStatistics();

    std::cout << std::endl;
    UI::printInfo("Appuyez sur Entrée pour retourner au menu...");
    std::cin.ignore();
    std::cin.get();
}

void runSimulation(CinemaSystem& cinema) {
    UI::clearScreen();
    UI::displayHeader();

    std::cout << UI::BOLD << UI::BLUE << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << UI::RESET << std::endl;
    std::cout << UI::BOLD << "🎭 " << UI::CYAN << "SIMULATION AUTOMATIQUE" << UI::RESET << std::endl;
    std::cout << UI::BOLD << UI::BLUE << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << UI::RESET << std::endl;
    std::cout << std::endl;

    int numUsers = UI::getIntInput("👥 Nombre d'utilisateurs simulés: ", 1, 20);
    int duration = UI::getIntInput("⏱️  Durée de simulation (secondes): ", 5, 60);

    std::cout << std::endl;
    UI::loadingAnimation("Préparation de la simulation", 2);

    std::cout << std::endl;
    UI::printInfo("🎬 Démarrage de la simulation...");
    std::cout << UI::YELLOW << "   " << numUsers << " utilisateurs actifs pendant " << duration << " secondes" << UI::RESET << std::endl;
    std::cout << std::endl;

    cinema.simulateUserActivity(numUsers, duration);

    UI::printSuccess("Simulation terminée avec succès!");
}

void displayGoodbye() {
    UI::clearScreen();
    std::cout << UI::GREEN << UI::BOLD << "╔════════════════════════════════════════════════════════════════╗" << UI::RESET << std::endl;
    std::cout << UI::GREEN << UI::BOLD << "║" << UI::RESET << std::endl;
    std::cout << UI::GREEN << UI::BOLD << "║    " << UI::YELLOW << "🎭  MERCI D'AVOIR UTILISÉ CINÉMA DES MAX!  🎭" << UI::RESET << std::endl;
    std::cout << UI::GREEN << UI::BOLD << "║" << UI::RESET << std::endl;
    std::cout << UI::GREEN << UI::BOLD << "║    " << UI::CYAN << "À bientôt pour une nouvelle séance !" << UI::RESET << std::endl;
    std::cout << UI::GREEN << UI::BOLD << "║" << UI::RESET << std::endl;
    std::cout << UI::GREEN << UI::BOLD << "╚════════════════════════════════════════════════════════════════╝" << UI::RESET << std::endl;
    std::cout << std::endl;
}

int main() {
    const int HALL_CAPACITY = 100;
    CinemaSystem cinema(HALL_CAPACITY);

    displayWelcome();
    UI::loadingAnimation("Démarrage des services système", 3);

    cinema.startSystem();

    UI::printSuccess("Système prêt! Redirection vers le menu principal...");
    std::this_thread::sleep_for(std::chrono::seconds(2));

    int choice;

    do {
        UI::displayHeader();
        UI::displayMenu();

        choice = UI::getChoice(1, 7);

        switch(choice) {
            case 1:
                reserveSingleSeat(cinema);
                break;
            case 2:
                reserveGroupSeats(cinema);
                break;
            case 3:
                reserveSpecificSeats(cinema);
                break;
            case 4:
                displaySeatMap(cinema);
                break;
            case 5:
                displayStatistics(cinema);
                break;

            case 6:
                runSimulation(cinema);
                break;
            case 7:
                UI::printInfo("Arrêt du système en cours...");
                break;
        }

        if (choice != 7) {
            std::cout << std::endl;
            UI::printInfo("Appuyez sur Entrée pour continuer...");
            std::cin.get();
        }

    } while (choice != 7);

    cinema.stopSystem();
    displayGoodbye();

    return 0;
}
