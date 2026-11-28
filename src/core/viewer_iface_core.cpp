#include "viewer_iface.h"
#include "util.h"
#include "level.h"
#include <iostream>
using namespace std;

static const char *names[NUM_FLOORS][ROOMS_PER_FLOOR] = {{"entrance", "reception", "waiting", "utility"}, {"lounge", "archive", "lab", "meeting room"}, {"stairwell annex", "security vestibule", "animal room", "control room"}, {"first aid station", "medical room", "maintenance corridor", "office"}, {"security room", "train boarding platform", "storage room", "observation deck"}};

void renderDashboard(int floor, int room, int energy, int INITIAL_TIME, int score, const char inventory[], int inventoryCount, int trips)
{
    clearScreen();
    cout << "THE LAST TRAIN" << endl;
    cout << "Location: F" << floor << " R" << room << " " << names[floor - 1][room - 1] << endl;
    cout << "Energy:" << energy << "/" << MAX_ENERGY << endl;
    cout << "Time:" << INITIAL_TIME << "/" << MAX_TIME << endl;
    cout << "Score:" << score << endl;
    cout << "Inventory:";
    if (inventoryCount == 0)
        cout << "Empty inventory" << endl;
    else
    {
        for (int i = 0; i < inventoryCount; i++)
            cout << " " << inventory[i];
        cout << endl;
    }
    cout << "Emergency trips left:" << trips << endl;
}

void renderRoomDetails(int floor, int room,
                       const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                       int entityCount)
{
    cout << "ROOM: F" << floor << " R" << room << " " << names[floor - 1][room - 1] << endl;
    if (entityCount == 0)
    {
        cout << "nothing" << endl;
        return;
    }
    for (int i = 0; i < entityCount; i++)
    {
        char symbol = roomEntities[floor - 1][room - 1][i];
        cout << symbol << " " << getEntityName(symbol) << endl;
    }
}

void renderAsciiBuilding(int playerFloor, int playerRoom)
{
    cout << "--- Facility Map ---"<<endl;
    for (int floor = 5; floor >= 1; floor--)
    {
        cout << "F" << floor << " | ";
        for (int room = 1; room <= ROOMS_PER_FLOOR; room++)
        {
            if (floor == playerFloor && room == playerRoom)
                cout << "[ YOU ]";
            else
                cout << "[F" << floor << "-R" << room << "]";

            if (room < ROOMS_PER_FLOOR)
                cout << "--";
        }
        cout << endl;
    }
    cout << "--------------------"<<endl;
}

void renderObjectivesChecklist(const bool objectives[NUM_OBJECTIVES])
{
    cout << "--- Objectives ---"<<endl;
    cout << (objectives[OBJ_MASTER_KEY] ? "[obj done] " : "[not done] ") << "Master Key"<<endl;
    cout << (objectives[OBJ_PASSENGER_RESCUED] ? "[obj done] " : "[not done] ") << "Passenger Rescued"<<endl;
    cout << (objectives[OBJ_CAT_SECURED] ? "[obj done] " : "[not done] ") << "Cat Secured"<<endl;
    cout << (objectives[OBJ_TRAIN_PREPARED] ? "[obj done] " : "[not done] ") << "Train Prepared"<<endl;
    cout << "------------------";
}
