# Makefile for the Game of Life project
#   make        -> builds game.exe (console version)
#   make gui    -> builds game_gui.exe (SFML window)
#   make test   -> builds and runs tests.exe (no SFML needed)
#   make run    -> builds and starts the console version
#                  make run ARGS="boards/glider.txt"          (board from a file)
#                  make run ARGS="boards/glider.txt --torus"  (edges connected)
#   make clean  -> removes the executables
# On Windows (MSYS2) use "mingw32-make" instead of "make".

CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Iinclude
SFML     = -lsfml-graphics -lsfml-window -lsfml-system

# Classes shared by every program
CORE = src/CellState.cpp src/Cell.cpp src/Grid.cpp src/Game.cpp src/Pattern.cpp src/Menu.cpp src/Rule.cpp src/BoardFile.cpp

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

$(GAME): src/main.cpp src/ConsoleView.cpp $(CORE) include/*.h
	$(CXX) $(CXXFLAGS) src/main.cpp src/ConsoleView.cpp $(CORE) -o $(GAME)

gui: $(GUI)

$(GUI): src/main_gui.cpp src/Renderer.cpp $(CORE) include/*.h
	$(CXX) $(CXXFLAGS) src/main_gui.cpp src/Renderer.cpp $(CORE) -o $(GUI) $(SFML)

test: $(TESTS)
	./$(TESTS)

$(TESTS): tests/tests.cpp $(CORE) include/*.h
	$(CXX) $(CXXFLAGS) tests/tests.cpp $(CORE) -o $(TESTS)

run: $(GAME)
	./$(GAME) $(ARGS)

clean:
	$(RM) $(GAME) $(GUI) $(TESTS)
