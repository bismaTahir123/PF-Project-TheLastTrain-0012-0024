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
    return text[0];
}

static bool num(const char text[],int& value)
{
    if (text==nullptr||text[0]=='\0')
        return false;
    value=0;
    for (int i=0;text[i]!='\0';i++)
    {
        if (text[i]<'0'||text[i]>'9')
            return false;
        value=value*10+(text[i]-'0');
    }
    return true;
}

static void lower(char text[])
{
    for (int i=0;text[i]!='\0';i++)
    {
        if (text[i]>='A'&&text[i]<='Z')
            text[i]=text[i]+32;
    }
}

static void readWord(const char line[], int& pos, char word[], int size)
{
    int length = 0;
    while (line[pos]==' ')
        pos++;
    while (line[pos]!='\0'&&line[pos]!=' ')
    {
        if (length<size-1)
        {
            word[length]=line[pos];
            length++;
        }
        pos++;
    }
    word[length]='\0';
}

bool handleMoveCommand(int toFloor,int toRoom,int& floor,int& room,int& energy,int& time,const char hallways[][ROOMS_PER_FLOOR - 1], 
    const char inventory[],int inventoryCount,int& trips,bool active)
    {
char connection;
    if (!isDirectlyConnected(floor,room,toFloor,toRoom,hallways,connection))
    {
        cout<<"no path to move"<<endl;
        return false;
    }
     if (!canTraverse(toFloor,toRoom,connection,inventory,inventoryCount,trips,active))
    {
        cout<<"Cannot traverse"<<endl;
        return false;
    }
if (connection==CONN_WINDOW)
    {
        applyResourceDelta(energy,time,COST_MOVE_WINDOW_ENERGY,COST_MOVE_WINDOW_TIME);
    }
     else if (connection==CONN_LIFT1||connection==CONN_LIFT2)
    {
        applyResourceDelta(energy,time,COST_MOVE_LIFT_ENERGY,COST_MOVE_LIFT_TIME);
        if (connection==CONN_LIFT2&&!active)
            trips--;
    }
    else
    {
     applyResourceDelta(energy,time,COST_MOVE_ORDINARY_ENERGY,COST_MOVE_ORDINARY_TIME);
    }

    floor=toFloor;
    room=toRoom;
    cout<<"updated floor"<<floor<<"updated room"<<room;
    return true;
    }

    bool handleInspectCommand(int currentFloor, int currentRoom,int& energy, int& time,
    const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],int entityCount, bool objectives[NUM_OBJECTIVES], int& score){
         applyResourceDelta(energy,time,COST_INSPECT_ENERGY,COST_INSPECT_TIME);
    renderRoomDetails(currentFloor,currentRoom,roomEntities,entityCount);
    for (int i=0;i<entityCount;i++){
        char symbol=roomEntities[currentFloor-1][currentRoom-1][i];
        int clue=-1;
        if (symbol=='4')
            clue=OBJ_CLUE_4;
        if (symbol=='2')
            clue=OBJ_CLUE_2;
        if (symbol=='7')
            clue=OBJ_CLUE_7;

            if (clue>=0)
        {
            objectives[clue]=true;
            applyScoreDelta(score,SCORE_CLUE_FOUND);
            cout<<"clue digit"<<symbol<<" is found"<< endl;
        }
    }
    return true;
    }

    bool handleCollectCommand(char itemSymbol, int currentFloor, int currentRoom,
                          int& energy, int& time, int& score,
                          char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                          int& entityCount,
                          char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                          bool objectives[NUM_OBJECTIVES]){

                            int found=-1;
                            for (int i=0;i<entityCount;i++){
                                if (roomEntities[currentFloor-1][currentRoom-1][i]==itemSymbol)
                                found=i;
                        
                            }
                            if (found<0){
                            cout<<"item not found";
                        return false;}

 if (itemSymbol=='~'||itemSymbol=='!'||itemSymbol==';'||itemSymbol=='4'||itemSymbol=='2'||itemSymbol=='7')
    {
        cout<<"cant pick it up"<<endl;
        return false;
    }

     if (itemSymbol=='^'&&!objectives[OBJ_CABINET_UNLOCKED])
    {
        cout<<"the cabinet is locked"<<endl;
        return false;
    }

    if ( itemSymbol !=')'&& itemSymbol != '\\' && itemSymbol != '&' && inventoryCount>=MAX_INVENTORY_CAPACITY )
    {
        cout << "inventory is full" << endl;
        return false;
    }

     applyResourceDelta(energy, time, COST_ITEM_PICKUP_ENERGY, COST_ITEM_PICKUP_TIME);

    if (itemSymbol==')')
    {
        applyResourceDelta(energy,time,BONUS_ENERGY_PACK, 0);
    }
    else if (itemSymbol=='\\')
    {
        applyResourceDelta(energy,time,BONUS_EMERGENCY_TOOLKIT,0);
    }
    else if (itemSymbol=='&')
    {
        applyResourceDelta(energy,time,0,BONUS_OBSERVATION_TOKEN);
    }
    else
    {
        addItem(inventory,inventoryCount, itemSymbol);

        if (itemSymbol=='<')
        {
            objectives[OBJ_MASTER_KEY]=true;
            applyScoreDelta(score,SCORE_KEY_COLLECT);
        }
        if (itemSymbol =='(')
        {
            objectives[OBJ_LIFT_PASS]=true;
            applyScoreDelta(score, SCORE_LIFT_PASS);
        }
        if (itemSymbol=='^')
        {
            objectives[OBJ_TRAIN_KEY]=true;
            applyScoreDelta(score, SCORE_TRAIN_KEY);
        }
        if (itemSymbol=='*')
            objectives[OBJ_FUSE_COLLECTED]=true;
        if (itemSymbol=='@')
            objectives[OBJ_CAT_CARRIER]=true;
    }

    for (int i=found;i<entityCount-1;i++)
        roomEntities[currentFloor-1][currentRoom-1][i]=roomEntities[currentFloor-1][currentRoom-1 ][i+1];
    entityCount--;
    return true;
  }

  bool handleUseCommand(char itemSymbol, int currentFloor, int currentRoom,
                      int& energy, int& time, int& score,
                      char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                      bool objectives[NUM_OBJECTIVES]){

                        if (!hasItem(inventory, inventoryCount, itemSymbol))
    {
        cout<<"you do not have that item in inventory"<<endl;
        return false;
    }

     if (itemSymbol=='*'&&(currentFloor!=3||currentRoom!=4))
    {
        cout<<"you cant use it yet use it at the control panel"<<endl;
        return false;
    }
     if (itemSymbol=='%'&&(currentFloor!=4||currentRoom!=1))
    {
        cout << "you can use it at the first aid station dont here"<< endl;
        return false;
    }
    if (itemSymbol=='@' && (currentFloor!=3||currentRoom!=3))
    {
        cout << "you can only use it near the cat"<<endl;
        return false;
    }
if (itemSymbol=='^'&&(currentFloor!=5||currentRoom!=2||!objectives[OBJ_PASSENGER_RESCUED]||!objectives[OBJ_CAT_SECURED]))
    {
        cout<<"train is nt ready to board"<<endl;
        return false;
    }
    if (itemSymbol=='<')
    {
        cout<<"key works automatically on the locked door"<<endl;
        return false;
    }

    applyResourceDelta(energy,time,COST_ITEM_USE_ENERGY,COST_ITEM_USE_TIME);
    if (itemSymbol=='*')
    {
        installFuseControlPanel(inventory,inventoryCount,objectives, score);
    }
    if (itemSymbol=='%')
    {
        objectives[OBJ_PASSENGER_RESCUED]=true;
        applyScoreDelta(score,SCORE_RESCUE_PASSENGER);
        removeItem(inventory,inventoryCount, itemSymbol);
    }
    if (itemSymbol=='@')
    {
        objectives[OBJ_CAT_SECURED]=true;
        applyScoreDelta(score,SCORE_SECURE_CAT);
        removeItem(inventory,inventoryCount, itemSymbol);
    }
    if (itemSymbol=='^')
    {
        objectives[OBJ_TRAIN_PREPARED]=true;
        objectives[OBJ_MISSION_WON] =true;
        applyScoreDelta(score, SCORE_PREPARE_TRAIN + SCORE_MISSION_VICTORY);
    }
    return true;
 }



