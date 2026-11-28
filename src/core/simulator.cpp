#include "simulator.h"
#include "physics.h"
#include "switches.h"
#include "logger.h"
#include "viewer_iface.h"
#include "level.h"
#include "util.h"
#include <iostream>
using namespace std;

static char sym(const char text[])
{
    if (text == nullptr || text[0] == '\0')
        return 0;
    if (text[1] == '\0')
        return text[0];

    if (stringEquals(text, "key"))
        return '<';
    if (stringEquals(text, "fuse"))
        return '*';
    if (stringEquals(text, "kit"))
        return '%';
    if (stringEquals(text, "carrier"))
        return '@';
    if (stringEquals(text, "pass"))
        return '(';
    if (stringEquals(text, "energy"))
        return ')';
    if (stringEquals(text, "toolkit"))
        return '\\';
    if (stringEquals(text, "card"))
        return '$';
    if (stringEquals(text, "train"))
        return '^';

    return text[0];
}

static bool num(const char text[], int &value)
{
    if (text == nullptr || text[0] == '\0')
        return false;
    value = 0;
    for (int i = 0; text[i] != '\0'; i++)
    {
        if (text[i] < '0' || text[i] > '9')
            return false;
        value = value * 10 + (text[i] - '0');
    }
    return true;
}

static void lower(char text[])
{
    for (int i = 0; text[i] != '\0'; i++)
    {
        if (text[i] >= 'A' && text[i] <= 'Z')
            text[i] = text[i] + 32;
    }
}

static void readWord(const char line[], int &pos, char word[], int size)
{
    int length = 0;
    while (line[pos] == ' ')
        pos++;
    while (line[pos] != '\0' && line[pos] != ' ')
    {
        if (length < size - 1)
        {
            word[length] = line[pos];
            length++;
        }
        pos++;
    }
    word[length] = '\0';
}

bool handleMoveCommand(int toFloor, int toRoom, int &currentFloor, int &currentRoom, int &energy, int &time, const char hallways[NUM_FLOORS][ROOMS_PER_FLOOR - 1], const char inventory[], int inventoryCount, int &trips, bool active)
{
    char connection;
    if (!isDirectlyConnected(currentFloor, currentRoom, toFloor, toRoom, hallways, connection))
    {
        cout << "No path to move there." << endl;
        return false;
    }
    if (!canTraverse(toFloor, toRoom, connection, inventory, inventoryCount, trips, active))
    {
        cout << "Cannot traverse. Path is locked or blocked." << endl;
        return false;
    }
    if (connection == CONN_WINDOW)
    {
        applyResourceDelta(energy, time, COST_MOVE_WINDOW_ENERGY, COST_MOVE_WINDOW_TIME);
    }
    else if (connection == CONN_LIFT1 || connection == CONN_LIFT2)
    {
        applyResourceDelta(energy, time, COST_MOVE_LIFT_ENERGY, COST_MOVE_LIFT_TIME);
        if (connection == CONN_LIFT2 && !active && trips > 0)
            trips--;
    }
    else
    {
        applyResourceDelta(energy, time, COST_MOVE_ORDINARY_ENERGY, COST_MOVE_ORDINARY_TIME);
    }

    currentFloor = toFloor;
    currentRoom = toRoom;
    cout << "Move to Floor " << currentFloor << ", Room " << currentRoom << endl;
    return true;
}

bool handleInspectCommand(int currentFloor, int currentRoom, int &energy, int &time, const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int entityCount, bool objectives[NUM_OBJECTIVES], int &score)
{
    applyResourceDelta(energy, time, COST_INSPECT_ENERGY, COST_INSPECT_TIME);
    renderRoomDetails(currentFloor, currentRoom, roomEntities, entityCount);
    for (int i = 0; i < entityCount; i++)
    {
        char symbol = roomEntities[currentFloor - 1][currentRoom - 1][i];
        int clue = -1;
        if (symbol == '4')
            clue = OBJ_CLUE_4;
        if (symbol == '2')
            clue = OBJ_CLUE_2;
        if (symbol == '7')
            clue = OBJ_CLUE_7;

        if (clue >= 0 && !objectives[clue])
        {
            objectives[clue] = true;
            applyScoreDelta(score, SCORE_CLUE_FOUND);
            cout << "Clue digit" << symbol << " is found" << endl;
        }
    }
    return true;
}

<<<<<<< HEAD
bool handleCollectCommand(char itemSymbol, int currentFloor, int currentRoom, int &energy, int &time, int &score, char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int &entityCount, char inventory[MAX_INVENTORY_CAPACITY], int &inventoryCount,int &trips, bool objectives[NUM_OBJECTIVES])
=======
<<<<<<< HEAD
bool handleCollectCommand(char itemSymbol, int currentFloor, int currentRoom, int &energy, int &time, int &score, char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int &entityCount, char inventory[MAX_INVENTORY_CAPACITY], int &inventoryCount, bool objectives[NUM_OBJECTIVES]) == == == =
                                                                                                                                                                                                                                                                                                                      bool handleCollectCommand(char itemSymbol, int currentFloor, int currentRoom, int &energy, int &time, int &score, char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int &entityCount, char inventory[MAX_INVENTORY_CAPACITY], int &inventoryCount, int &trips, bool objectives[NUM_OBJECTIVES])
>>>>>>> 894c9994a1a80a83a284e5b11d5488765c9af8d3
>>>>>>> ab753a85a3a29381cc4757b62a3bac1ebe277768
{
    int found = -1;
    for (int i = 0; i < entityCount; i++)
    {
        if (roomEntities[currentFloor - 1][currentRoom - 1][i] == itemSymbol)
        {
            found = i;
            break;
        }
    }
    if (found < 0)
    {
        cout << "Item not found in this room." << endl;
        return false;
    }

    if (itemSymbol == '~' || itemSymbol == '!' || itemSymbol == ';' || itemSymbol == '4' || itemSymbol == '2' || itemSymbol == '7')
    {
        cout << "You cannot pick that up." << endl;
        return false;
    }

    if (itemSymbol == '^' && !objectives[OBJ_CABINET_UNLOCKED])
    {
        cout << "The cabinet is locked. You need to unlock it first." << endl;
        return false;
    }

    if (itemSymbol != ')' && itemSymbol != '\\' && itemSymbol != '&' && inventoryCount >= MAX_INVENTORY_CAPACITY)
    {
        cout << "Inventory is full!" << endl;
        return false;
    }

    applyResourceDelta(energy, time, COST_ITEM_PICKUP_ENERGY, COST_ITEM_PICKUP_TIME);

    if (itemSymbol==ENT_EMERGENCY_CARD){
        applyResourceDelta(energy, time, ENT_EMERGENCY_CARD, 0);
        trips=3;
    }

    if (itemSymbol == ')')
    {
        applyResourceDelta(energy, time, BONUS_ENERGY_PACK, 0);
    }
    else if (itemSymbol == '\\')
    {
        applyResourceDelta(energy, time, BONUS_EMERGENCY_TOOLKIT, 0);
    }
    else if (itemSymbol == '&')
    {
        applyResourceDelta(energy, time, 0, BONUS_OBSERVATION_TOKEN);
    }
    else
    {
        addItem(inventory, inventoryCount, itemSymbol);
        if (itemSymbol == '<')
        {
            objectives[OBJ_MASTER_KEY] = true;
            applyScoreDelta(score, SCORE_KEY_COLLECT);
        }
        if (itemSymbol == '(')
        {
            objectives[OBJ_LIFT_PASS] = true;
            applyScoreDelta(score, SCORE_LIFT_PASS);
        }
        if (itemSymbol == '^')
        {
            objectives[OBJ_TRAIN_KEY] = true;
            applyScoreDelta(score, SCORE_TRAIN_KEY);
        }
        if (itemSymbol == '*')
            objectives[OBJ_FUSE_COLLECTED] = true;
        if (itemSymbol == '@')
            objectives[OBJ_CAT_CARRIER] = true;
    }

    for (int i = found; i < entityCount - 1; i++)
        roomEntities[currentFloor - 1][currentRoom - 1][i] = roomEntities[currentFloor - 1][currentRoom - 1][i + 1];
    entityCount--;
    cout << "Collected item." << endl;
    return true;
}

bool handleUseCommand(char itemSymbol, int currentFloor, int currentRoom, int &energy, int &time, int &score, char inventory[MAX_INVENTORY_CAPACITY], int &inventoryCount, bool objectives[NUM_OBJECTIVES])
{
    if (!hasItem(inventory, inventoryCount, itemSymbol))
    {
        cout << "You do not have that item in your inventory." << endl;
        return false;
    }
    if (itemSymbol == '*' && (currentFloor != 3 || currentRoom != 4))
    {
        cout << "You can only use the Fuse at the Control Panel in F3-R4." << endl;
        return false;
    }
    if (itemSymbol == '%' && (currentFloor != 4 || currentRoom != 1))
    {
        cout << "You can only use the Medical Kit at the First Aid Station in F4-R1." << endl;
        return false;
    }
    if (itemSymbol == '@' && (currentFloor != 3 || currentRoom != 3))
    {
        cout << "You can only use the Cat Carrier in the Animal Room F3-R3." << endl;
        return false;
    }
    if (itemSymbol == '^' && (currentFloor != 5 || currentRoom != 2 || !objectives[OBJ_PASSENGER_RESCUED] || !objectives[OBJ_CAT_SECURED]))
    {
        cout << "You cannot board the train yet. Ensure you are at F5-R2 and have rescued the passenger and cat." << endl;
        return false;
    }
    if (itemSymbol == '<')
    {
        cout << "The Master Key is used automatically when you try to open the locked door." << endl;
        return false;
    }

    applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
    if (itemSymbol == '*')
        installFuseControlPanel(inventory, inventoryCount, objectives, score);
    if (itemSymbol == '%')
    {
        objectives[OBJ_PASSENGER_RESCUED] = true;
        applyScoreDelta(score, SCORE_RESCUE_PASSENGER);
        removeItem(inventory, inventoryCount, itemSymbol);
        cout << "You treated the injured passenger!" << endl;
    }
    if (itemSymbol == '@')
    {
        objectives[OBJ_CAT_SECURED] = true;
        applyScoreDelta(score, SCORE_SECURE_CAT);
        removeItem(inventory, inventoryCount, itemSymbol);
        cout << "You secured the cat!" << endl;
    }
    if (itemSymbol == '^')
    {
        objectives[OBJ_TRAIN_PREPARED] = true;
        objectives[OBJ_MISSION_WON] = true;
        applyScoreDelta(score, SCORE_PREPARE_TRAIN + SCORE_MISSION_VICTORY);
        cout << "You prepared the train and escaped!" << endl;
    }
    return true;
}

bool handleUnlockCabinetCommand(const char *code, int currentFloor, int currentRoom, bool objectives[NUM_OBJECTIVES], int &score, char[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int &)
{
    if (currentFloor != 5 || currentRoom != 1)
    {
        cout << "There is no cabinet here to unlock." << endl;
        return false;
    }
    if (verifyCabinetCode(code, objectives))
    {
        objectives[OBJ_CABINET_UNLOCKED] = true;
        applyScoreDelta(score, SCORE_CABINET_UNLOCK);
        cout << "Cabinet unlocked! The Train Key is now available. pick it up." << endl;
        return true;
    }
    else
    {
        cout << "Incorrect code or missing clues." << endl;
        return false;
    }
}

bool checkEndConditions(int energy, int time, const bool objectives[NUM_OBJECTIVES])
{
    if (energy <= 0)
    {
        cout << "\nGAME OVER: You ran out of Energy!" << endl;
        return true;
    }
    if (time <= 0)
    {
        cout << "\nGAME OVER: You ran out of Time!" << endl;
        return true;
    }
    if (objectives[OBJ_MISSION_WON])
    {
        cout << "\nVICTORY: You escaped on the train!" << endl;
        return true;
    }
    if (objectives[OBJ_MISSION_FAILED])
    {
        cout << "\nYou lost the game!" << endl;
        return true;
    }
    return false;
}

void runSimulation(int &playerFloor, int &playerRoom, int &energy, int &time, int &score, char inventory[MAX_INVENTORY_CAPACITY], int &inventoryCount, bool objectives[NUM_OBJECTIVES], int &emergencyTripsLeft, char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1], char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
    char line[256] = {0};
    char command[32] = {0};
    while (!checkEndConditions(energy, time, objectives))
    {
        // Loads screen everytime
        renderDashboard(playerFloor, playerRoom, energy, time, score, inventory, inventoryCount, emergencyTripsLeft);
        renderRoomDetails(playerFloor, playerRoom, roomEntities, entityCounts[playerFloor - 1][playerRoom - 1]);
        renderAsciiBuilding(playerFloor, playerRoom);
        renderObjectivesChecklist(objectives);
        cout << "\nCommand (move, inspect, collect, use, unlock, save, load, quit): ";
        cin.getline(line, 256);
        if (line[0] == '\0')
            continue;
        int position = 0;
        readWord(line, position, command, 32);
        lower(command); // convert entered command to lowercase
        if (stringEquals(command, "move"))
        {
            char floor[10] = {0}, room[10] = {0};
            readWord(line, position, floor, 10);
            readWord(line, position, room, 10);
            int toFloor, toRoom;
            if (num(floor, toFloor) && num(room, toRoom))
                handleMoveCommand(toFloor, toRoom, playerFloor, playerRoom, energy, time, horizontalConn, inventory, inventoryCount, emergencyTripsLeft, objectives[OBJ_LIFT2_ACTIVE]);
            else
                cout << "Invalid coordinates." << endl;
        }
        else if (stringEquals(command, "collect"))
        {
            char itemStr[32] = {0};
            readWord(line, position, itemStr, 32);
            char item = sym(itemStr);
            handleCollectCommand(item, playerFloor, playerRoom, energy, time, score, roomEntities, entityCounts[playerFloor - 1][playerRoom - 1], inventory, inventoryCount, emergencyTripsLeft, objectives);
        }
        else if (stringEquals(command, "inspect"))
        {
            handleInspectCommand(playerFloor, playerRoom, energy, time, roomEntities, entityCounts[playerFloor - 1][playerRoom - 1], objectives, score);
        }
        else if (stringEquals(command, "use"))
        {
            char itemStr[32] = {0};
            readWord(line, position, itemStr, 32);
            char item = sym(itemStr);
            handleUseCommand(item, playerFloor, playerRoom, energy, time, score, inventory, inventoryCount, objectives);
        }
        else if (stringEquals(command, "unlock"))
        {
            char code[10] = {0};
            readWord(line, position, code, 10);
            handleUnlockCabinetCommand(code, playerFloor, playerRoom, objectives, score, roomEntities, entityCounts[playerFloor - 1][playerRoom - 1]);
        }
        else if (stringEquals(command, "save"))
        {
            saveGameStateToFile("out/savegame.txt", playerFloor, playerRoom, energy, time, score, inventory, inventoryCount, objectives, emergencyTripsLeft, roomEntities, entityCounts);
            cout << "Game Saved." << endl;
        }
        else if (stringEquals(command, "load"))
        {
            loadGameStateFromFile("out/savegame.txt", playerFloor, playerRoom, energy, time, score, inventory, inventoryCount, objectives, emergencyTripsLeft, roomEntities, entityCounts);
            cout << "Game Loaded." << endl;
        }
        else if (stringEquals(command, "quit"))
        {
            objectives[OBJ_MISSION_FAILED] = true;
        }
        else
            cout << "Unknown Command. Try Again." << endl;
    }

    bool victory = objectives[OBJ_MISSION_WON];
    writeGameSummaryReport("out/game_summary.txt", score, energy, time, objectives, victory);
    cout << "\nFInal report written to out/game_summary.txt\n";
    cout << "Thank you for playing The Last Train!" << endl;
}
