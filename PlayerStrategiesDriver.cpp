// PlayerStrategiesDriver.cpp
// COMP 345 - Assignment 3 - Part 1: Player strategy pattern
//
// Demonstrates that (1) different players get different strategies that lead to
// different behavior, (2) the strategy of a player can be changed during play,
// and (3) the human player decides through the console while the computer players
// (Aggressive, Benevolent, Neutral, Cheater) decide automatically. It also shows a
// Neutral player becoming Aggressive when attacked, and the Cheater conquering its
// adjacent territories only once per turn.
//
// Compile: g++ -std=c++17 PlayerStrategiesDriver.cpp PlayerStrategies.cpp Player.cpp Map.cpp Cards.cpp Orders.cpp GameEngine.cpp CommandProcessing.cpp LoggingObserver.cpp -o player_strategies

#include <iostream>
#include <vector>

#include "Map.h"
#include "Player.h"
#include "PlayerStrategies.h"

/**
 * Adds an edge between two territories, in both directions.
 */
static void connect(Territory &a, Territory &b)
{
    a.addNeighbor(&b);
    b.addNeighbor(&a);
}

/**
 * Gives a territory, with a number of armies, to a player.
 */
static void giveTerritory(Territory &territory, Player &player, int armies)
{
    territory.setOwner(&player);
    territory.setArmies(armies);
    player.addTerritory(&territory);
}

/**
 * Prints the owner and armies of each territory.
 */
static void printOwners(const std::vector<Territory *> &territories)
{
    for (Territory *territory : territories)
    {
        std::cout << "  " << *territory << std::endl;
    }
}

/**
 * Lets a player issue all its orders for one turn (its strategy decides) and prints them.
 */
static void issueAllOrders(Player &player, const std::vector<Player *> &players)
{
    player.resetPlannedArmies();
    while (player.issueOrder(players, nullptr))
    {
    }
    std::cout << "  " << player.getName() << " (" << *player.getStrategy() << ") issued: "
              << *player.getOrders() << std::endl;
}

/**
 * Executes the orders of a player, deploy orders first, and prints their effects.
 */
static void executeAllOrders(Player &player)
{
    OrdersList *orders = player.getOrders();
    for (int pass = 0; pass < 2; pass++)
    {
        for (int i = 0; i < orders->size();)
        {
            Order *order = orders->get(i);
            bool isDeploy = dynamic_cast<Deploy *>(order) != nullptr;
            if ((pass == 0) != isDeploy)
            {
                i++;
                continue;
            }
            order->execute();
            std::cout << "  " << player.getName() << ": " << order->getDescription()
                      << " -> " << order->getEffect() << std::endl;
            orders->remove(i);
        }
    }
}

static void issueOneOrder(Player &player, const std::vector<Player *> &players)
{
    std::cout << std::endl
              << player.getName() << " uses the " << *player.getStrategy() << "." << std::endl;
    const bool issued = player.issueOrder(players, nullptr);
    std::cout << player.getName() << (issued ? " issued an order." : " has no more orders this turn.")
              << std::endl;
    std::cout << "Orders so far: " << *player.getOrders() << std::endl;
}

int main()
{
    std::cout << "===== Part 1: Player strategy pattern =====" << std::endl;

    Territory home("Human territory", 1);
    Territory computerTerritory("Computer territory", 2);
    home.addNeighbor(&computerTerritory);
    computerTerritory.addNeighbor(&home);

    Player human("Human player");
    Player computer("Computer player");
    human.setStrategy(new HumanPlayerStrategy(&human));
    computer.setStrategy(new NeutralPlayerStrategy(&computer));

    human.addTerritory(&home);
    home.setOwner(&human);
    computer.addTerritory(&computerTerritory);
    computerTerritory.setOwner(&computer);
    human.setPool(3);

    std::vector<Player *> players{&human, &computer};

    std::cout << std::endl
              << "--- Different players, different behavior ---" << std::endl;
    std::cout << "The human strategy will ask for your target and deployment choices." << std::endl;
    issueOneOrder(human, players);

    std::cout << std::endl
              << "The computer strategy acts without asking for input." << std::endl;
    issueOneOrder(computer, players);

    std::cout << std::endl
              << "--- Changing a strategy during play ---" << std::endl;
    std::cout << human.getName() << " changes from the " << *human.getStrategy()
              << " to the Neutral strategy." << std::endl;
    human.setStrategy(new NeutralPlayerStrategy(&human));
    issueOneOrder(human, players);

    std::cout << std::endl
              << "--- Computer players decide automatically ---" << std::endl;
    std::cout << "Map: Alberta(Aggressive, 5) - Nunavut(Neutral, 0) - Quebec(Cheater, 2)" << std::endl
              << "     Alberta - Manitoba(Benevolent, 1) - Ontario(Benevolent, 4) - Quebec" << std::endl;

    Territory alberta("Alberta", 10);
    Territory nunavut("Nunavut", 11);
    Territory manitoba("Manitoba", 12);
    Territory ontario("Ontario", 13);
    Territory quebec("Quebec", 14);
    connect(alberta, nunavut);
    connect(alberta, manitoba);
    connect(manitoba, ontario);
    connect(ontario, quebec);
    connect(quebec, nunavut);

    Player aggressive("Aggressive player");
    Player benevolent("Benevolent player");
    Player neutral("Neutral player");
    Player cheater("Cheater player");
    aggressive.setStrategy(new AggressivePlayerStrategy(&aggressive));
    benevolent.setStrategy(new BenevolentPlayerStrategy(&benevolent));
    neutral.setStrategy(new NeutralPlayerStrategy(&neutral));
    cheater.setStrategy(new CheaterPlayerStrategy(&cheater));

    giveTerritory(alberta, aggressive, 5);
    giveTerritory(nunavut, neutral, 0);
    giveTerritory(manitoba, benevolent, 1);
    giveTerritory(ontario, benevolent, 4);
    giveTerritory(quebec, cheater, 2);
    aggressive.setPool(4);
    benevolent.setPool(3);
    neutral.setPool(3);

    std::vector<Player *> computers{&aggressive, &benevolent, &neutral, &cheater};

    std::cout << std::endl
              << "Aggressive: deploys on its strongest territory, then attacks until it cannot anymore." << std::endl;
    issueAllOrders(aggressive, computers);
    std::cout << "Benevolent: deploys on its weakest territory and never attacks." << std::endl;
    issueAllOrders(benevolent, computers);
    std::cout << "Neutral: never issues any order." << std::endl;
    issueAllOrders(neutral, computers);

    std::cout << std::endl
              << "--- A Neutral player that is attacked becomes Aggressive ---" << std::endl;
    std::cout << "Neutral player's strategy before the attack: " << *neutral.getStrategy() << std::endl;
    executeAllOrders(aggressive);
    std::cout << "Neutral player's strategy after the attack:  " << *neutral.getStrategy() << std::endl;

    std::cout << std::endl
              << "--- Cheater conquers its adjacent territories, once per turn ---" << std::endl;
    printOwners({&alberta, &nunavut, &manitoba, &ontario, &quebec});
    cheater.resetPlannedArmies();   // start of the cheater's turn
    cheater.issueOrder(computers, nullptr);
    std::cout << "After the cheater's turn:" << std::endl;
    printOwners({&alberta, &nunavut, &manitoba, &ontario, &quebec});
    cheater.issueOrder(computers, nullptr);
    std::cout << "Asked again in the same turn, the cheater conquers nothing more:" << std::endl;
    printOwners({&alberta, &nunavut, &manitoba, &ontario, &quebec});

    std::cout << std::endl
              << "===== End of Part 1 demonstration =====" << std::endl;
    return 0;
}
