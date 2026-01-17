#!/bin/bash
echo "🔨 Compilation du projet Cinéma DES MAX..."
echo "==========================================="

# Nettoyer
rm -f CinemaDESMAX

# Compilation
g++ -std=c++17 -fPIC \
    -I/usr/include/qt6 \
    -I/usr/include/x86_64-linux-gnu/qt6 \
    main.cpp MainWindow.cpp CinemaSystem.cpp Reservation.cpp Seat.cpp GroupBooking.cpp \
    -lQt6Core -lQt6Widgets -lQt6Gui -o CinemaDESMAX

# Vérification
if [ $? -eq 0 ]; then
    echo ""
    echo "✅ COMPILATION RÉUSSIE !"
    echo "🎬 Lancement de l'application..."
    echo "==========================================="
    ./CinemaDESMAX
else
    echo ""
    echo "❌ ERREUR DE COMPILATION"
    echo "Vérifiez que Qt6 est installé:"
    echo "sudo apt install qt6-base-dev"
fi
