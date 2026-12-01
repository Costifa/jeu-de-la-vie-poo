#pragma once
#include "Game.h"

class Menu {
public:
    static int chooseMode();
    static void setup(Game& game, int mode);
};