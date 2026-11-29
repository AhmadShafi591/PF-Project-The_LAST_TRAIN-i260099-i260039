#include "viewer_iface.h"
#include "util.h"
#include "level.h"
#include<iostream>
#include<fstream>
using namespace std;

// Terminal UI and dashboard rendering using primitive parameters

//20 room names 
const char *roomNames[NUM_FLOORS][ROOMS_PER_FLOOR] = {
    {"Entrance Lobby", "Reception", "Waiting Area", "Utility Room"},
    {"Lounge", "Archive", "Lab", "Meeting Room"},
    {"Stairwell Annex", "Security Vestibule", "Animal Room", "Control Room"},
    {"First Aid Station", "Medical Room", "Maintenance Corridor", "Office"},
    {"Security Room", "Train Boarding Platform", "Storage Room", "Observation Deck"},
};


//checklist of tasks done
const char* objectiveNames[NUM_OBJECTIVES - 2] = {"Master Key Collected", "Clue digit 4 found", "Clue Digit 2 found", "Clue digit 7 found", "Cabinet Unlocked", "Train Key collected", "Fuse Collected", "Fuse installed", "Lift Pass collected", "Lift 2 active", "Passenger Rescued", "Cat carrier collected", "Cat secured", "Train prepared"};


//Print energy, time, score, inventory and room and emergency trip only shown when trips are left else not shown
void renderDashboard(int playerFloor, int playerRoom, int energy, int time, int score, const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount, int emergencyTripsLeft) {
    cout << "----------------------------------------\n";
    cout << "Room: F" << playerFloor << "-R" << playerRoom;
    cout << " (" << roomNames[playerFloor - 1][playerRoom - 1] << ")\n";
    cout << "Energy: " << energy << "  Time: " << time << "  Score: " << score << "\n";
    cout << "Inventory: ";

    if (inventoryCount == 0) cout << "Empty";
    for (int i = 0; i < inventoryCount; ++i) {
            cout << inventory[i] << " ";
        }
    cout << "\n";
    if (emergencyTripsLeft > 0) {
        cout << "Emergency Trips Left: " << emergencyTripsLeft << "\n";
    }
}

void renderRoomDetails(int floor, int room, const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int entityCount){

    cout << "You search F" << floor << "-R" << room;
    cout << " (" << roomNames[floor - 1][room - 1] << "):\n";

    if (entityCount == 0) cout << "Nothing here.\n";
    
    for (int i = 0; i < entityCount; i++) {
        char symbol = roomEntities[floor - 1][room - 1][i];
        cout << " " << symbol << " = " << getEntityName(symbol) << "\n";
    }
}

// drawing the building from building.txt as it is, objects (item symbols + OBJECTS list) only on the very first call, player's room tag becomes P
void renderAsciiBuilding(int playerFloor, int playerRoom){
    ifstream file("data/building.txt");
    if(!file){
        cout << "Could not open data/building.txt" << endl;
        return;
    }

    char line[MAX_LINE_LEN];
    bool inMap = true;              // turns false at the first blank line (legend starts after it)
    static bool firstTime = true;   // OBJECTS list is shown only when this is the first call

    cout << "\n";
    while(file.getline(line, MAX_LINE_LEN)){
        if(line[0] == '\0' || line[0] == '\r') inMap = false;

        // after the first call, stop before the OBJECTS: list
        if(!firstTime && !inMap && line[0] == 'O') break;

        if(inMap){
            for(int i = 0; line[i] != '\0'; i++){
                if(line[i] == 'F' && line[i+1] == '0' + playerFloor && line[i+2] == '-' && line[i+3] == 'R' && line[i+4] == '0' + playerRoom){
                    line[i]   = ' ';
                    line[i+1] = ' ';
                    line[i+2] = 'P';
                    line[i+3] = ' ';
                    line[i+4] = ' ';
                }
            }
        }

        for(int i = 0; line[i] != '\0'; i++){
            if(line[i] != '\r') cout << line[i];
        }
        cout << "\n";
    }
    file.close();

    if(firstTime) cout << "P = YOU" << endl;
    firstTime = false;
}

// printing the checklist
void renderObjectivesChecklist(const bool objectives[NUM_OBJECTIVES]){
    cout << endl << "OBJECTIVES: " << endl;
    for(int i=0; i<NUM_OBJECTIVES-2; i++){
        cout << (objectives[i] ? "[X] " : "[ ] ");
        cout << objectiveNames[i] << endl;
    }
}
