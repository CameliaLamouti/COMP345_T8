// TournamentDriver.cpp
// COMP 345 - Assignment 3 - Part 2: Tournament mode driver.
//
// Demostrates:
//  (1) CommandProcessor processes and validates the tournament command.
//  (2) GameEngine executes it and produces the results table.
//  (3) G games are played on each of the M maps between 2-4 computer strategies.
//  (4) A game is a draw after D turns.
//  (5) Bad options are rejected with a logged effect and nothing runs.
//
//  Compile: g++ -std=c++17 TournamentDriver.cpp GameEngine.cpp CommandProcessing.cpp
//           Player.cpp PlayerStrategies.cpp Map.cpp Cards.cpp Orders.cpp LoggingObserver.cpp -o tournamentMode_driver
//  Run:     ./tournamentMode_driver

#include "GameEngine.h"
#include "CommandProcessing.h"

#include <iostream>
#include <string>

void testTournamentMode()
{
    std::cout << "==============================================\n"
                 "=========== Tournament Mode Demo =============\n"
                 "==============================================\n";

    CommandProcessor processor;
    GameEngine engine(&processor);

    // Scenario A : a valid tournament
    // 3 maps, all 4 computers strategies, 2 games per map, 15 turns max

    std::cout << "\n=== A. valid tournament command ===\n";
    Command cmdA("tournament -M europe.map,rio_de_janeiro.map,WoW.map -P Aggressive,Benevolent,Neutral,Cheater -G 4 -D 30");
    if (!processor.validate(&cmdA, engine.getCurrentState()))
    {
        std::cout << "Unexpected rejection: " << cmdA.getEffect() << "\n";
    }
    else
    {
        engine.handleTournament(&cmdA);
        std::cout << cmdA.getEffect() << "\n";
    }

    // Scenario B: invalid - games out of range

    std::cout << "\n=== B. invalid: -G 9 (must be be 1..5) ===\n";
    Command cmdB("tournament -M europe.map -P Aggressive,Benevolent -G 9 -D 10");
    if (!processor.validate(&cmdB, engine.getCurrentState()))
    {
        std::cout << "Rejected by validation: " << cmdB.getEffect() << "\n";
    }
    else
    {
        engine.handleTournament(&cmdB);
        std::cout << cmdB.getEffect() << "\n";
    }

    // Scenario C: invalid - unknown strategy

    std::cout << "\n=== C. invalid: -P Aggressive,Wizard ===\n";
    Command cmdC("tournament -M europe.map -P Aggressive,Wizard -G 2 -D 10");
    if (!processor.validate(&cmdC, engine.getCurrentState()))
    {
        std::cout << "Rejected by validation: " << cmdC.getEffect() << "\n";
    }
    else
    {
        engine.handleTournament(&cmdC);
        std::cout << cmdC.getEffect() << "\n";
    }

    // Scenario D: invalid - turns out of range

    std::cout << "\n=== D. invalid: -D 99 (must be 10.. 50) ===\n";
    Command cmdD("tournament -M europe.map -P aggressive,Benevolent -G 2 -D 99");
    if (!processor.validate(&cmdD, engine.getCurrentState()))
    {
        std::cout << "Rejected by validation: " << cmdD.getEffect() << "\n";
    }
    else
    {
        engine.handleTournament(&cmdD);
        std::cout << cmdD.getEffect() << "\n";
    }

    std::cout << "\nThe results table for A was appended to gamelog.txt.\n";
}

int main()
{
    testTournamentMode();
    return 0;
}