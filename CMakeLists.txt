cmake_minimum_required(VERSION 3.16)
project(CinemaReservationSystem)

# Spécifier la version de C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Trouver les packages Qt6 REQUIS
find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

# Initialiser le projet Qt6
qt_standard_project_setup()

# Activer les métatypes Qt
qt6_standard_project_setup()

# Fichiers sources
set(SOURCES
    main.cpp
    MainWindow.cpp
    CinemaSystem.cpp
    Reservation.cpp
    Seat.cpp
    GroupBooking.cpp
)

# Fichiers d'en-tête
set(HEADERS
    MainWindow.h
    CinemaSystem.h
    Reservation.h
    Seat.h
    GroupBooking.h
)

# Créer l'exécutable
add_executable(CinemaReservationSystem ${SOURCES} ${HEADERS})

# Lier les bibliothèques Qt
target_link_libraries(CinemaReservationSystem Qt6::Core Qt6::Widgets)

# Inclure les répertoires actuels
target_include_directories(CinemaReservationSystem PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

# Activer les métatypes Qt
set_target_properties(CinemaReservationSystem PROPERTIES
    AUTOMOC ON
    AUTORCC ON
    AUTOUIC ON
)
