#include "BoardFile.h"
#include "Game.h"
#include "Grid.h"
#include "Pattern.h"
#include "Rule.h"
#include <iostream>
#include <memory>
#include <stdexcept>

static int failures = 0;

#define CHECK(cond)                                                      \
    do {                                                                 \
        if (!(cond)) {                                                   \
            std::cout << "FAIL line " << __LINE__ << ": " #cond << "\n"; \
            failures++;                                                  \
        }                                                                \
    } while (0)

void testGridBasics() {
    Grid g(5, 5);
    CHECK(g.aliveCount() == 0);
    g.setAlive(2, 2, true);
    CHECK(g.isAlive(2, 2));
    CHECK(g.aliveCount() == 1);
    g.setAlive(2, 2, false);
    CHECK(!g.isAlive(2, 2));
}

void testWrapAround() {
    Grid g(5, 5);
    g.setAlive(-1, -1, true);
    CHECK(g.isAlive(4, 4));
    CHECK(g.isAlive(-1, -1));
    CHECK(g.countNeighbors(0, 0) == 1);
}

void testNeighbors() {
    Grid g(7, 7);
    g.setAlive(3, 2, true);
    g.setAlive(3, 3, true);
    g.setAlive(3, 4, true);
    CHECK(g.countNeighbors(2, 3) == 3);
    CHECK(g.countNeighbors(3, 3) == 2);
}

void testEquality() {
    Grid a(5, 5), b(5, 5);
    CHECK(a == b);
    a.setAlive(1, 1, true);
    CHECK(!(a == b));
    b.setAlive(1, 1, true);
    CHECK(a == b);
}

void testBlinker() {
    Game game(7, 7);
    Pattern::blinker().placeOn(game.grid(), 3, 2);
    game.step();
    CHECK(game.grid().isAlive(2, 3));
    CHECK(game.grid().isAlive(3, 3));
    CHECK(game.grid().isAlive(4, 3));
    CHECK(game.grid().aliveCount() == 3);
    game.step();
    CHECK(game.grid().isAlive(3, 2));
    CHECK(game.grid().isAlive(3, 3));
    CHECK(game.grid().isAlive(3, 4));
    CHECK(game.generation() == 2);
}

void testBlockIsStable() {
    Game game(6, 6);
    Pattern::block().placeOn(game.grid(), 2, 2);
    Grid before = game.grid();
    game.step();
    CHECK(game.grid() == before);
}

void testGliderMoves() {
    Game game(10, 10);
    Pattern::glider().placeOn(game.grid(), 1, 1);
    for (int i = 0; i < 4; i++) game.step();

    Grid expected(10, 10);
    Pattern::glider().placeOn(expected, 2, 2);
    CHECK(game.grid() == expected);
}

void testLonelyCellDies() {
    Game game(5, 5);
    game.grid().setAlive(2, 2, true);
    game.step();
    CHECK(game.grid().aliveCount() == 0);
}

void testRules() {
    ClassicRule classic;
    HighLifeRule highlife;
    CHECK(classic.nextState(true, 2));
    CHECK(classic.nextState(true, 3));
    CHECK(!classic.nextState(true, 4));
    CHECK(classic.nextState(false, 3));
    CHECK(!classic.nextState(false, 6));
    CHECK(highlife.nextState(false, 6));
    CHECK(highlife.nextState(false, 3));

    const Rule& r = highlife;  // polymorphism: base reference
    CHECK(r.nextState(false, 6));
    CHECK(r.name() == "HighLife (B36/S23)");
}

void testGameUsesRule() {
    Game game(5, 5, std::make_unique<HighLifeRule>());
    CHECK(game.rule().name() == "HighLife (B36/S23)");
}

void testBoardFile() {
    BoardData data = BoardFile::read("boards/test_blinker.txt");
    CHECK(data.rows == 5);
    CHECK(data.cols == 5);

    Grid g(data.rows, data.cols);
    BoardFile::apply(data, g);
    CHECK(g.aliveCount() == 3);
    CHECK(g.isAlive(1, 2));
    CHECK(g.isAlive(2, 2));
    CHECK(g.isAlive(3, 2));
}

void testBoardFileMissing() {
    bool thrown = false;
    try {
        BoardFile::read("boards/does_not_exist.txt");
    } catch (const std::runtime_error&) {
        thrown = true;
    }
    CHECK(thrown);
}

void testBoardFileBadRow() {
    bool thrown = false;
    try {
        BoardFile::read("boards/test_bad_row.txt");
    } catch (const std::runtime_error&) {
        thrown = true;
    }
    CHECK(thrown);
}

void testBoardFileTooFewRows() {
    bool thrown = false;
    try {
        BoardFile::read("boards/test_few_rows.txt");
    } catch (const std::runtime_error&) {
        thrown = true;
    }
    CHECK(thrown);
}

void testToadPeriod2() {
    Game game(10, 10);
    Pattern::toad().placeOn(game.grid(), 3, 3);
    Grid start = game.grid();
    game.step();
    CHECK(!(game.grid() == start));
    game.step();
    CHECK(game.grid() == start);
}

void testBeaconPeriod2() {
    Game game(10, 10);
    Pattern::beacon().placeOn(game.grid(), 3, 3);
    Grid start = game.grid();
    game.step();
    CHECK(!(game.grid() == start));
    game.step();
    CHECK(game.grid() == start);
}

void testPulsarPeriod3() {
    Game game(20, 20);
    Pattern::pulsar().placeOn(game.grid(), 3, 3);
    Grid start = game.grid();
    game.step();
    CHECK(!(game.grid() == start));
    game.step();
    game.step();
    CHECK(game.grid() == start);
}

void testMaxAlive() {
    Game game(10, 10);
    Pattern::blinker().placeOn(game.grid(), 3, 3);
    game.step();
    game.step();
    CHECK(game.maxAlive() == 3);
}

void testClear() {
    Grid g(5, 5);
    g.randomize(1.0);
    CHECK(g.aliveCount() == 25);
    g.clear();
    CHECK(g.aliveCount() == 0);
}

void testMaxAliveAtStart() {
    Game game(10, 10);
    Pattern::blinker().placeOn(game.grid(), 3, 3);
    CHECK(game.maxAlive() == 3);
}

int main() {
    testGridBasics();
    testWrapAround();
    testNeighbors();
    testEquality();
    testBlinker();
    testBlockIsStable();
    testGliderMoves();
    testLonelyCellDies();
    testRules();
    testGameUsesRule();
    testBoardFile();
    testBoardFileMissing();
    testBoardFileBadRow();
    testBoardFileTooFewRows();
    testToadPeriod2();
    testBeaconPeriod2();
    testPulsarPeriod3();
    testMaxAlive();
    testClear();
    testMaxAliveAtStart();

    if (failures == 0)
        std::cout << "All tests passed.\n";
    else
        std::cout << failures << " check(s) failed.\n";
    return failures == 0 ? 0 : 1;
}