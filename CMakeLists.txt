# Minimalna wymagana wersja CMake
cmake_minimum_required(VERSION 3.10)

# Nazwa Twojego projektu
project(pscr_project C)

# Ustawienie standardu C (opcjonalne, ale zalecane)
# Użyj C11 lub C99, w zależności od potrzeb projektu
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED True)

# Zdefiniowanie listy wszystkich plików źródłowych (.c)
set(SOURCE_FILES
        main.c
        test_1.c
        cio32.c
        tsi148_pci.c
        tsi148_interrupts.c
        ip235.c
)

# Utworzenie głównego programu wykonywalnego (executable)
# Nazwa programu będzie "pscr_project"
add_executable(pscr_project ${SOURCE_FILES})

# math for sin/llround
target_link_libraries(pscr_project m)