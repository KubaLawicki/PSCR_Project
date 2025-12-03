# Minimalna wymagana wersja CMake
cmake_minimum_required(VERSION 3.10)

# Nazwa Twojego projektu
project(pscr_project C)

# Ustawienie standardu C (opcjonalne, ale zalecane)
# Użyj C11 lub C99, w zależności od potrzeb projektu
set(CMAKE_C_STANDARD 90)
set(CMAKE_C_STANDARD_REQUIRED True)

# Zdefiniowanie listy wszystkich plików źródłowych (.c)
set(SOURCE_FILES
        main.c
        test_1.c
        tsi148_pci.c
        tsi148_pci_check.c
        tsi148_regs_check.c
)

# Utworzenie głównego programu wykonywalnego (executable)
# Nazwa programu będzie "pscr_project"
add_executable(pscr_project ${SOURCE_FILES})