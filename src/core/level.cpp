#include "level.h"
#include "util.h"
#include <fstream>
#include <iostream>
using namespace std;

bool isItem(char c)
{
    return c == ENT_MASTER_KEY || c == ENT_ENERGY_PACK || c == ENT_EMERGENCY_TOOLKIT || c == ENT_CLUE_4 || c == ENT_FUSE || c == ENT_CAT || c == ENT_CONTROL_PANEL || c == ENT_LIFT_PASS || c == ENT_PASSENGER || c == ENT_MEDICAL_KIT || c == ENT_EMERGENCY_CARD || c == ENT_CLUE_2 || c == ENT_CLUE_7 || c == ENT_CABINET_TRAIN_KEY || c == ENT_CAT_CARRIER || c == ENT_OBSERVATION_TOKEN;
}

bool loadBuildingMap(const char *filename, char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1], char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
    // Read file
    ifstream myfile(filename);
    if (!myfile.is_open()) // file validation
    {
        cout << "Error: Could not open map file: " << filename << endl;
        return false;
    }
    // Empty arrays
    for (int f = 0; f < NUM_FLOORS; f++)
    {
        for (int r = 0; r < ROOMS_PER_FLOOR - 1; r++)
            horizontalConn[f][r] = CONN_NONE;
        for (int r = 0; r < ROOMS_PER_FLOOR; r++)
            entityCounts[f][r] = 0;
    }
    char line1[256] = {0};
    char line2[256] = {0};
    bool done = false;
    while (!done && myfile.getline(line1, 256))
    {
        bool map = false;
        for (int i = 0; i < 256 && line1[i] != '\0'; i++)
        {
            if (line1[i] == '|')
            {
                map = true;
                break;
            }
        }
        if (!map)
            continue;
        int floorNum = -1;
        {
            for (int i = 0; i < 256 && line1[i] != '\0'; i++)
            {
                if (line1[i] == 'F' && line1[i + 1] >= '1' && line1[i + 1] <= '5' && line1[i + 2] == '-' && line1[i + 3] == 'R' && line1[i + 4] == '1')
                {
                    floorNum = line1[i + 1] - '0';
                    break;
                }
            }
        }
        if (floorNum != -1)
        {
            int f = floorNum - 1;

            for (int z = 0; z < 256; z++)
                line2[z] = 0;
            myfile.getline(line2, 256);
            for (int r = 0; r < ROOMS_PER_FLOOR; r++)
            {
                char roomTag[6];
                roomTag[0] = 'F';
                roomTag[1] = '0' + floorNum;
                roomTag[2] = '-';
                roomTag[3] = 'R';
                roomTag[4] = '1' + r;
                roomTag[5] = '\0';

                // room position
                int position = -1;
                for (int i = 0; i < 256 && line1[i] != '\0'; i++)
                {
                    if (line1[i] == roomTag[0] && line1[i + 1] == roomTag[1] && line1[i + 2] == roomTag[2] && line1[i + 3] == roomTag[3] && line1[i + 4] == roomTag[4])
                    {
                        position = i;
                        break;
                    }
                }

                // finding horizontal connection
                if (position != -1)
                {
                    if (r < ROOMS_PER_FLOOR - 1)
                    {
                        for (int j = position + 5; j < 256 && line1[j] != '\0'; j++)
                        {
                            if (line1[j] != ' ')
                            {
                                if (line1[j] == 'L' && (line1[j + 1] == '1')) // for lift 1
                                    horizontalConn[f][r] = CONN_DOOR;
                                else if (line1[j] == 'L' && (line1[j + 1] == '2')) // for lift 2
                                    horizontalConn[f][r] = CONN_NONE;
                                else
                                    horizontalConn[f][r] = line1[j];
                                break;
                            }
                        }
                    }

                    // finding items
                    int startSearch = position;
                    int endSearch = position + 12;
                    for (int k = startSearch; k < endSearch && line2[k] != '\0'; k++)
                    {
                        if (isItem(line2[k]))
                        {
                            int &count = entityCounts[f][r];
                            if (count < MAX_ENTITIES_PER_ROOM)
                            {
                                roomEntities[f][r][count] = line2[k];
                                count++;
                            }
                        }
                    }
                }
            }
        }
    }
    myfile.close();

    roomEntities[0][3][entityCounts[0][3]] = ENT_ENERGY_PACK;
    entityCounts[0][3]++;

    return true;
}

bool loadInitialState(const char *filename, int &playerFloor, int &playerRoom, int &energy, int &time, int &score, char[MAX_INVENTORY_CAPACITY], int &, bool[NUM_OBJECTIVES], int &emergencyTripsLeft)
{
    ifstream file(filename);
    if (!file.is_open())
        return false;

    char line[256];
    while (file.getline(line, 256))
    {
        trimWhitespace(line);
        if (line[0] == '\0')
            continue;
        char label[128] = {0};
        char value[128] = {0};
        // copy label
        int i = 0, k = 0;
        while (line[i] != ':' && line[i] != '\0')
        {
            label[k++] = line[i++];
        }
        label[k] = '\0';
        trimWhitespace(label);
        // skip colon
        if (line[i] == ':')
            i++;
        // copy value
        k = 0;
        while (line[i] != '\0')
        {
            value[k++] = line[i++];
        }
        trimWhitespace(value);

        // checking label
        if (stringEquals(label, "START_ROOM"))
        {
            playerFloor = 1;
            playerRoom = 1;
        }
        else if (stringEquals(label, "INITIAL_ENERGY"))
        {
            energy = 0;
            for (int j = 0; value[j] != '\0'; j++)
                energy = energy * 10 + (value[j] - '0'); // convert char into int
        }
        else if (stringEquals(label, "INITIAL_TIME"))
        {
            time = 0;
            for (int j = 0; value[j] != '\0'; j++)
                time = time * 10 + (value[j] - '0');
        }
        else if (stringEquals(label, "INITIAL_SCORE"))
        {
            score = 0;
            for (int j = 0; value[j] != '\0'; j++)
                score = score * 10 + (value[j] - '0');
        }
    }
    file.close();
    emergencyTripsLeft = 0;

    return true;
}

bool validateStartingRoom(int startFloor, int startRoom, const char[NUM_FLOORS][ROOMS_PER_FLOOR - 1])
{
    if (startFloor < 1 || startFloor > NUM_FLOORS)
        return false;
    if (startRoom < 1 || startRoom > ROOMS_PER_FLOOR)
        return false;
    return true;
}

const char *getEntityName(char entitySymbol)
{
    if (entitySymbol == ENT_CABINET_TRAIN_KEY)
        return "Cabinet / Train key";
    if (entitySymbol == ENT_CAT)
        return "Cat";
    if (entitySymbol == ENT_CAT_CARRIER)
        return "Cat carrier";
    if (entitySymbol == ENT_CLUE_2)
        return "Clue Digit 2";
    if (entitySymbol == ENT_CLUE_4)
        return "Clue Digit 4";
    if (entitySymbol == ENT_CLUE_7)
        return "Clue Digit 7";
    if (entitySymbol == ENT_CONTROL_PANEL)
        return "Control Panel";
    if (entitySymbol == ENT_EMERGENCY_CARD)
        return "Emergency Access Card";
    if (entitySymbol == ENT_EMERGENCY_TOOLKIT)
        return "Emergency Toolkit";
    if (entitySymbol == ENT_ENERGY_PACK)
        return "Energy Pack";
    if (entitySymbol == ENT_FUSE)
        return "Fuse";
    if (entitySymbol == ENT_LIFT_PASS)
        return "Lift Pass";
    if (entitySymbol == ENT_MASTER_KEY)
        return "Master Key";
    if (entitySymbol == ENT_MEDICAL_KIT)
        return "Medical Kit";
    if (entitySymbol == ENT_OBSERVATION_TOKEN)
        return "Observation Token";
    if (entitySymbol == ENT_PASSENGER)
        return "Injured Passenger";
    return "Unknown Entity";
}