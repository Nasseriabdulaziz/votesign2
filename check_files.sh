#!/bin/bash
echo "🔍 Vérification des fichiers..."
echo "==========================================="

# Liste des fichiers requis
files=(
    "main.cpp"
    "MainWindow.h" 
    "MainWindow.cpp"
    "CinemaSystem.h"
    "CinemaSystem.cpp"
    "Reservation.h"
    "Reservation.cpp"
    "Seat.h"
    "Seat.cpp"
    "GroupBooking.h"
    "GroupBooking.cpp"
    "qt_config.h"
    "build.sh"
)

missing_files=0

for file in "${files[@]}"; do
    if [ -f "$file" ]; then
        echo "✅ $file"
    else
        echo "❌ $file - MANQUANT"
        ((missing_files++))
    fi
done

echo ""
echo "==========================================="
if [ $missing_files -eq 0 ]; then
    echo "✅ Tous les fichiers sont présents"
else
    echo "❌ $missing_files fichier(s) manquant(s)"
    echo "Créez les fichiers manquants avant de compiler"
fi
