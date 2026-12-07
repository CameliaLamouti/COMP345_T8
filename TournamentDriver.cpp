// TournamentDriver.cpp
// COMP 345 - Assignment 3 - Part 2: Tournament mode driver.
//
// Demostrates:
//  (1) CommandProcessor processes and validates the tournament command.
//  (2) GameEngine executes it and produces the results table.
//  (3) G games are played on each of the M maps between 2-4 computer strategies.
//  (4) A game is a draw after D turns.
//  (5) Bad options are rejected by the CommandProcessor (the error is saved as the
//      command's effect) and nothing runs.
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

    // Scenario A2: a second valid tournament where some games end in a draw after D turns
    std::cout << "\n=== A2. valid tournament command (some games are draws after D turns) ===\n";
    Command cmdA2("tournament -M europe.map,WoW.map -P Aggressive,Benevolent -G 4 -D 20");
    if (!processor.validate(&cmdA2, engine.getCurrentState()))
    {
        std::cout << "Unexpected rejection: " << cmdA2.getEffect() << "\n";
    }
    else
    {
        engine.handleTournament(&cmdA2);
        std::cout << cmdA2.getEffect() << "\n";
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

    // Scenario E: invalid - the same strategy twice
    std::cout << "\n=== E. invalid: -P Aggressive,Aggressive (strategies must be different) ===\n";
    Command cmdE("tournament -M europe.map -P Aggressive,Aggressive -G 2 -D 10");
    if (!processor.validate(&cmdE, engine.getCurrentState()))
    {
        std::cout << "Rejected by validation: " << cmdE.getEffect() << "\n";
    }
    else
    {
        engine.handleTournament(&cmdE);
        std::cout << cmdE.getEffect() << "\n";
    }

    std::cout << "\nThe results tables of A and A2 were appended to gamelog.txt.\n";
}

int main()
{
    testTournamentMode();
    return 0;
}