#include "switches.h"
#include "util.h"
#include "physics.h"
using namespace std;

bool canUseLift1(int fromFloor, int toFloor)
{
    if ((fromFloor == 1 && toFloor == 2) || (fromFloor == 2 && toFloor == 1))
        return true;
    else
        return false;
}

bool canUseLift2(int fromFloor, int toFloor, bool lift2Operational, int emergencyTripsLeft)
{
    bool validFloor = false;
    if ((fromFloor == 2 || fromFloor == 4 || fromFloor == 5) && (toFloor == 2 || toFloor == 4 || toFloor == 5) && (fromFloor != toFloor))
        validFloor = true;
    if (!validFloor)
        return false;
    if (lift2Operational)
        return true;
    if (emergencyTripsLeft > 0)
        return true;
    return false;
}

bool unlockFloor3Door(const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount)
{
    return hasItem(inventory, inventoryCount, ENT_MASTER_KEY);
}

bool installFuseControlPanel(char inventory[MAX_INVENTORY_CAPACITY], int &inventoryCount, bool objectives[NUM_OBJECTIVES], int &score)
{
    if (hasItem(inventory, inventoryCount, ENT_FUSE))
    {
        removeItem(inventory, inventoryCount, ENT_FUSE);
        objectives[OBJ_FUSE_INSTALLED] = true;
        objectives[OBJ_LIFT2_ACTIVE] = true;
        applyScoreDelta(score, SCORE_INSTALL_FUSE);
        return true;
    }
    return false;
}

bool verifyCabinetCode(const char *enteredCode, const bool objectives[NUM_OBJECTIVES])
{
    if (!stringEquals(enteredCode, "427"))
        return false;
    if (!objectives[OBJ_CLUE_4] || !objectives[OBJ_CLUE_2] || !objectives[OBJ_CLUE_7])
        return false;
    return true;
}