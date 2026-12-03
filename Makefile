# Makefile for the Game of Life project (Group 2)
#   make        -> builds game.exe (console version)
#   make gui    -> builds game_gui.exe (SFML window)
#   make test   -> builds and runs tests.exe (no SFML needed)
#   make run    -> builds and starts the console version
#                  make run ARGS="boards/glider.txt"          (board from a file)
#                  make run ARGS="boards/glider.txt --torus"  (edges connected)
#   make clean  -> removes the executables
# On Windows (MSYS2) use "mingw32-make" instead of "make".
#
# The code is split in three layers (one folder each in include/ and src/):
#   presentation -> metier (business) -> donnees (data)

CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pthread -Iinclude
SFML     = -lsfml-graphics -lsfml-window -lsfml-system

# Data layer: files only
DONNEES = src/donnees/BoardFile.cpp src/donnees/IterationFiles.cpp
# Business layer: the game of life itself (no console, no SFML)
METIER  = src/metier/CellState.cpp src/metier/Cell.cpp src/metier/Grid.cpp \
          src/metier/Rule.cpp src/metier/Game.cpp src/metier/Pattern.cpp \
          src/metier/BoardConverter.cpp src/metier/GameFactory.cpp src/metier/Simulation.cpp
# Presentation layer shared by the two programs
PRESENTATION = src/presentation/CommandLine.cpp src/presentation/Menu.cpp

CORE    = $(METIER) $(DONNEES)
HEADERS = $(wildcard include/*/*.h)

GAME  = game.exe
GUI   = game_gui.exe
TESTS = tests.exe

# "del" when make runs in the Windows command prompt, "rm" everywhere else
ifeq ($(OS),Windows_NT)
ifeq ($(SHELL),sh.exe)
RM = del /Q /F
endif
endif
RM ?= rm -f

.PHONY: all gui test run clean

all: $(GAME)

$(GAME): src/presentation/main.cpp src/presentation/ConsoleView.cpp $(PRESENTATION) $(CORE) $(HEADERS)
	$(CXX) $(CXXFLAGS) src/presentation/main.cpp src/presentation/ConsoleView.cpp $(PRESENTATION) $(CORE) -o $(GAME)

gui: $(GUI)

$(GUI): src/presentation/main_gui.cpp src/presentation/Renderer.cpp src/presentation/SettingsScreen.cpp $(PRESENTATION) $(CORE) $(HEADERS)
	$(CXX) $(CXXFLAGS) src/presentation/main_gui.cpp src/presentation/Renderer.cpp src/presentation/SettingsScreen.cpp $(PRESENTATION) $(CORE) -o $(GUI) $(SFML)

test: $(TESTS)
	./$(TESTS)

$(TESTS): tests/tests.cpp src/presentation/CommandLine.cpp $(CORE) $(HEADERS)
	$(CXX) $(CXXFLAGS) tests/tests.cpp src/presentation/CommandLine.cpp $(CORE) -o $(TESTS)

run: $(GAME)
	./$(GAME) $(ARGS)

clean:
	$(RM) $(GAME) $(GUI) $(TESTS)
