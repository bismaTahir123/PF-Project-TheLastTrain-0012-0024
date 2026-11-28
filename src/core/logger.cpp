#include "logger.h"
#include "util.h"
#include <fstream>
#include <cstring>
using namespace std;

const char *getObjectiveName(int index)
{
    if (index == OBJ_MASTER_KEY)
        return "Master Key Found";
    if (index == OBJ_CLUE_4)
        return "Clue Digit 4 Found";
    if (index == OBJ_CLUE_2)
        return "Clue Digit 2 Found";
    if (index == OBJ_CLUE_7)
        return "Clue Digit 7 Found";
    if (index == OBJ_CABINET_UNLOCKED)
        return "Cabinet Unlocked";
    if (index == OBJ_TRAIN_KEY)
        return "Train Key Acquired";
    if (index == OBJ_FUSE_COLLECTED)
        return "Fuse Collected";
    if (index == OBJ_FUSE_INSTALLED)
        return "Fuse Installed";
    if (index == OBJ_LIFT_PASS)
        return "Lift Pass Collected";
    if (index == OBJ_LIFT2_ACTIVE)
        return "Lift 2 Active";
    if (index == OBJ_PASSENGER_RESCUED)
        return "Passenger Rescued";
    if (index == OBJ_CAT_CARRIER)
        return "Cat Carrier Collected";
    if (index == OBJ_CAT_SECURED)
        return "Cat Secured";
    if (index == OBJ_TRAIN_PREPARED)
        return "Train Prepared";
    if (index == OBJ_MISSION_WON)
        return "Mission Won";
    if (index == OBJ_MISSION_FAILED)
        return "Mission Failed";
    return "Unknown Objective";
}

void writeGameSummaryReport(const char *filename, int score, int remainingEnergy, int remainingTime, const bool objectives[NUM_OBJECTIVES], bool victory)
{
    ofstream file(filename);
    if (!file)
        return;
    file << "THE LAST TRAIN game sumary" << endl;
    if (victory)
        file << "Result:Victory" << endl;
    else
        file << "Result:Defeat" << endl;

    if (!victory)
    {
        if (remainingEnergy <= 0)
            file << "Defeat because of no energy" << endl;
        else if (remainingTime <= 0)
            file << "Defeat because of no time" << endl;
        else
            file << "Session ended by player" << endl;
    }

    file << "Final score (out of 520): " << score << endl;
    file << "Remaining energy: " << remainingEnergy << endl;
    file << "Remaining time: " << remainingTime << endl;

    file << "Objectives:" << endl;
    for (int i = 0; i < NUM_OBJECTIVES; i++)
    {
        file << getObjectiveName(i) << ": ";
        if (objectives[i])
            file << "completed" << endl;
        else
            file << "not completed" << endl;
    }

    file.close();
}

bool saveGameStateToFile(const char *filename, int playerFloor, int playerRoom, int energy, int time, int score, const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount, const bool objectives[NUM_OBJECTIVES], int emergencyTripsLeft, const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], const int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
    ofstream file(filename);
    if (!file)
        return false;

    file << "PLAYER_FLOOR: " << playerFloor << endl;
    file << "PLAYER_ROOM: " << playerRoom << endl;
    file << "ENERGY: " << energy << endl;
    file << "TIME: " << time << endl;
    file << "SCORE: " << score << endl;
    file << "EMERGENCY_TRIPS_LEFT: " << emergencyTripsLeft << endl;

    file << "INVENTORY: " << inventoryCount;
    if (inventoryCount == 0)
    {
        file << "NONE";
        file << endl;
    }
    else
    {
        for (int i = 0; i < inventoryCount; i++)
            file << inventory[i];
    }
    file << endl;

    file << "OBJECTIVES:";
    file << endl;
    for (int i = 0; i < NUM_OBJECTIVES; i++)
    {
        if (objectives[i])
            file << "1 ";
        else
            file << "0 ";
    }

    for (int floor = 1; floor <= NUM_FLOORS; floor++)
    {
        for (int room = 1; room <= ROOMS_PER_FLOOR; room++)
        {
            int count = entityCounts[floor - 1][room - 1];
            file << "ROOM " << floor << " " << room << " : " << count;
            for (int i = 0; i < count; i++)
                file << " " << roomEntities[floor - 1][room - 1][i];
            file << endl;
        }
    }

    file.close();
    return true;
}

bool startsWith(const char line[], const char key[])
{
    int i = 0;
    while (key[i] != '\0')
    {
        if (line[i] != key[i])
            return false;
        i++;
    }
    return true;
}

bool readNumber(const char line[], int &pos, int &number)
{
    while (line[pos] == ' ')
        pos++;

    if (line[pos] < '0' || line[pos] > '9')
        return false;

    number = 0;
    while (line[pos] >= '0' && line[pos] <= '9')
    {
        number = number * 10 + (line[pos] - '0');
        pos++;
    }
    return true;
}

bool getValue(const char line[], const char key[], int &result)
{
    if (!startsWith(line, key))
        return false;

    int pos = strlen(key);
    return readNumber(line, pos, result);
}

bool loadGameStateFromFile(const char *filename,
                           int &playerFloor, int &playerRoom,
                           int &energy, int &time, int &score,
                           char inventory[MAX_INVENTORY_CAPACITY], int &inventoryCount,
                           bool objectives[NUM_OBJECTIVES], int &emergencyTripsLeft,
                           char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                           int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
    if (filename == nullptr)
        return false;

    ifstream file(filename);
    if (!file)
        return false;

    int saved_floor = 0, saved_room = 0, saved_energy = 0;
    int saved_time = 0, saved_score = 0, saved_trip = 0;
    bool found[6] = {false};
    bool found_inventory = false;
    bool found_objectives = false;
    bool found_room[NUM_FLOORS][ROOMS_PER_FLOOR] = {false};

    char saved_inventory[MAX_INVENTORY_CAPACITY] = {0};
    int sinventory_count = 0;
    bool saved_objectives[NUM_OBJECTIVES] = {false};
    char saved_entities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM] = {};
    int saved_entity_counts[NUM_FLOORS][ROOMS_PER_FLOOR] = {};

    char line[MAX_LINE_LEN];
    bool good = true;

    while (good && file.getline(line, MAX_LINE_LEN))
    {
        if (line[0] == '\0')
            continue;

        if (startsWith(line, "PLAYER_FLOOR:"))
            found[0] = getValue(line, "PLAYER_FLOOR:", saved_floor);

        else if (startsWith(line, "PLAYER_ROOM:"))
            found[1] = getValue(line, "PLAYER_ROOM:", saved_room);

        else if (startsWith(line, "ENERGY:"))
            found[2] = getValue(line, "ENERGY:", saved_energy);

        else if (startsWith(line, "TIME:"))
            found[3] = getValue(line, "TIME:", saved_time);

        else if (startsWith(line, "SCORE:"))
            found[4] = getValue(line, "SCORE:", saved_score);

        else if (startsWith(line, "EMERGENCY_TRIPS_LEFT:"))
            found[5] = getValue(line, "EMERGENCY_TRIPS_LEFT:", saved_trip);

        else if (startsWith(line, "INVENTORY:"))
        {
            int position = 10;
            found_inventory = true;

            if (!readNumber(line, position, sinventory_count) ||
                sinventory_count < 0 || sinventory_count > MAX_INVENTORY_CAPACITY)
            {
                good = false;
            }
            else
            {
                for (int i = 0; i < sinventory_count; i++)
                {
                    while (line[position] == ' ')
                        position++;
                    if (line[position] == '\0')
                    {
                        good = false;
                        break;
                    }
                    saved_inventory[i] = line[position];
                    position++;
                }
            }
        }

        else if (startsWith(line, "OBJECTIVES:"))
        {
            int position = 11;
            found_objectives = true;

            for (int i = 0; i < NUM_OBJECTIVES; i++)
            {
                int value = 0;
                if (!readNumber(line, position, value) || (value != 0 && value != 1))
                {
                    good = false;
                    break;
                }
                saved_objectives[i] = (value == 1);
            }
        }

        else if (startsWith(line, "ROOM"))
        {
            int position = 4;
            int floor = 0, room = 0, room_count = 0;

            if (!readNumber(line, position, floor) || !readNumber(line, position, room))
            {
                good = false;
                continue;
            }

            while (line[position] == ' ')
                position++;
            if (line[position] != ':')
            {
                good = false;
                continue;
            }
            position++;

            if (!readNumber(line, position, room_count))
            {
                good = false;
                continue;
            }

            if (floor < 1 || floor > NUM_FLOORS || room < 1 || room > ROOMS_PER_FLOOR ||
                room_count < 0 || room_count > MAX_ENTITIES_PER_ROOM)
            {
                good = false;
                continue;
            }

            if (found_room[floor - 1][room - 1]) // same room twice = bad file
            {
                good = false;
                continue;
            }

            found_room[floor - 1][room - 1] = true;
            saved_entity_counts[floor - 1][room - 1] = room_count;

            for (int i = 0; i < room_count; i++)
            {
                while (line[position] == ' ')
                    position++;
                if (line[position] == '\0')
                {
                    good = false;
                    break;
                }
                saved_entities[floor - 1][room - 1][i] = line[position];
                position++;
            }
        }
    }

    for (int i = 0; i < 6; i++)
    {
        if (!found[i])
            good = false;
    }
    if (!found_inventory || !found_objectives)
        good = false;

    for (int floor = 0; floor < NUM_FLOORS; floor++)
    {
        for (int room = 0; room < ROOMS_PER_FLOOR; room++)
        {
            if (!found_room[floor][room])
                good = false;
        }
    }
    if (saved_floor < 1 || saved_floor > NUM_FLOORS ||
        saved_room < 1 || saved_room > ROOMS_PER_FLOOR ||
        saved_energy < 0 || saved_energy > MAX_ENERGY ||
        saved_time < 0 || saved_time > MAX_TIME ||
        saved_score < 0 || saved_trip < 0 || saved_trip > 3)
        good = false;

    file.close();

    if (!good)
        return false;

    playerFloor = saved_floor;
    playerRoom = saved_room;
    energy = saved_energy;
    time = saved_time;
    score = saved_score;
    emergencyTripsLeft = saved_trip;
    inventoryCount = sinventory_count;

    for (int i = 0; i < sinventory_count; i++)
        inventory[i] = saved_inventory[i];

    for (int i = 0; i < NUM_OBJECTIVES; i++)
        objectives[i] = saved_objectives[i];

    for (int floor = 0; floor < NUM_FLOORS; floor++)
    {
        for (int room = 0; room < ROOMS_PER_FLOOR; room++)
        {
            entityCounts[floor][room] = saved_entity_counts[floor][room];
            for (int i = 0; i < MAX_ENTITIES_PER_ROOM; i++)
                roomEntities[floor][room][i] = saved_entities[floor][room][i];
        }
    }
    return true;
}