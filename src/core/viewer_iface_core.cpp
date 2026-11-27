#include "viewer_iface.h"
#include "util.h"
#include "level.h"
#include <iostream>
using namespace std;

static const char* names[NUM_FLOORS][ROOMS_PER_FLOOR]={{"entrance","reception","waiting","utility"}
,{"lounge","archive","lab","meetingroom"},{"stairwell anex","security vestibule","animal room","control room"}
,{"first aid station","medical room","maintainance corridor","office"}
,{"security room","train boarding platform","storage room","observation deck"}};

void renderDashboard(int floor, int room, int energy, int time, int score, const char inventory[], int inventoryCount, int trips){
    cout<<"THE LAST TRAIN"<<endl;
    cout<<"location:F"<<floor<<" R "<<room<<names[floor-1][room-1]<<endl;
    cout<<"energy:"<<energy<<"/"<<MAX_ENERGY<<endl;
    cout<<"time:"<<time<<"/"<<MAX_TIME<<endl;
    cout<<"score:"<<score<<endl;
    cout<<"inventory:";
    if (inventoryCount==0)
    cout<<"empty inventory"<<endl;
else
{
    for (int i=0;i<inventoryCount;i++)
    cout<<" "<<inventory[i];
cout<<endl;
}
cout<<"emergency trips left:"<<trips<<endl;
}

void renderRoomDetails(int floor, int room,
                       const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                       int entityCount)
                       {
                        cout<<"room:F"<<floor<<" R "<<room<<names[floor-1][room-1]<<endl;
                        if (entityCount==0){
                        cout<<"noting";
                    return;}
                    for (int i=0;i<entityCount;i++){
                        char symbol=roomEntities[floor-1][room-1][i];
                        cout<<symbol<<" "<<getEntityName(symbol);
                    }
                       }

void renderAsciiBuilding(int playerFloor, int playerRoom)
{
    for (int floor=5;floor>=1;floor--){
        cout<<"floor:"<<floor;
        for (int room=1;room<=4;room++){
            if (floor==playerFloor&&room==playerRoom)
            cout<<"you";
        else
        cout<<" ";

        }
        cout<<endl;
    }
}

const char* getObjectiveName(int index)
{
    if (index==0)
        return "cat secured";
    else if (index==1)
        return "passenger rescued";
    else if (index==2)
        return "train board";
    else
        return "Unknown objective";
}



void renderObjectivesChecklist(const bool objectives[NUM_OBJECTIVES]){
    for (int i=0;i<NUM_OBJECTIVES;i++){
        if (i!=OBJ_MISSION_FAILED)
        {
            if (objectives[i])
            cout<<"done";
        else
        cout<<"not done";
    cout<<getObjectiveName(i);
        }

    }
}


