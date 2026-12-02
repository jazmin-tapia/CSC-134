//final project messing around 
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <limits>
using namespace std;

string line = "--------------------------------------------------------------------------";
int bandaidchoice;
int talktoAureliachoice;
int talktoSeraphinachoice;
int talktoJasonchoice;
int Jasonchoices;
int Seraphinachoices;
int Aureliachoices;
int talktoaureliaagain;
int Nursechoice;
int boxchoice;
int choiceopenbox;
string trycode;
bool hasbandaid = false;
bool hasvasepiece = false;
bool unlockjason = false;
bool unlockaurelia = false;
bool unlockbandaid = false;
bool unlock4digcode = false;
bool gameRunning = true;

int readChoice() {
    int choice;
    while (!(cin >> choice)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Please enter a number: ";
    }
    return choice;
}



// Define constants for directions
enum Direction {
NORTH = 0,
EAST = 1,
SOUTH = 2,
WEST = 3,
NUM_DIRECTIONS = 4
};

// Direction strings for output
const string DIRECTION_NAMES[NUM_DIRECTIONS] = {
    "north", "east", "south", "west"
};

// Define constants for rooms
enum Room {
COMMONROOM = 0,
STUDYHALL = 1,
CONSERVATORY = 2,
INFIRMARY = 3,
BALLROOM = 4,
NUM_ROOMS = 5
};

void commonroom();
void studyhall();
void infirmary();
void conservatory();
void ballroom();


// start main 
int main() {
// Optional room-specific actions, indexed by Room
void (*roomActions[NUM_ROOMS])() = {
    commonroom,
    studyhall,
    conservatory,
    infirmary,
    ballroom
};


 // Room names array
string roomNames[NUM_ROOMS] = {
"Common Room",
"Study Hall",
"Conservatory",
"Infirmary",
"Ballroom"
};
// Room descriptions array
 string roomDescriptions[NUM_ROOMS] = {
"A large, sophisticated room with a central crystal chandelier. Fancy pillars surround the interior" ,
"Walls align with perfectly rowed books. Tall shelves with tall arches, wtih a marble shining floor.",
"A spacious, glass enclosed building with luscious flowers, plants and greenery surrounding it.",
"A grand medical room, with medical beds and an abundance of medical supplies. ",
"A grand, sophisticated ballroom, with detailed crown molding and the most detailed chandelier. "
};
    
// Adjacency list using a 2D array
// connections[from_room][direction] = to_room or -1 if no connection
int connections[NUM_ROOMS][NUM_DIRECTIONS];
    
// Initialize all connections to -1 (no connection)
for (int i = 0; i < NUM_ROOMS; i++) {
for (int j = 0; j < NUM_DIRECTIONS; j++) {
    connections[i][j] = -1;
}
}
    
// Define the connections between rooms using the Room enum
// Common Room connections
connections[COMMONROOM][NORTH] = -1;            //No connection North
connections[COMMONROOM][EAST] = INFIRMARY;      //Common Room > E > Infirmary
connections[COMMONROOM][SOUTH] = BALLROOM;      //Common Room > S > Ballroom
connections[COMMONROOM][WEST] = STUDYHALL;      //Common Room > W > Study Hall
    
// Study Hall connections
connections[STUDYHALL][NORTH] = -1;             //No connection North
connections[STUDYHALL][EAST] = COMMONROOM;      //Study Hall > E > Common Room 
connections[STUDYHALL][SOUTH] = -1;             //No connection South
connections[STUDYHALL][WEST] = -1;              //No connection West
    
// Conservatory connections
connections[CONSERVATORY][NORTH] = -1;          //No connection North
connections[CONSERVATORY][EAST] = -1;           //No connection East
connections[CONSERVATORY][SOUTH] = -1;          //No connnection South
connections[CONSERVATORY][WEST] = BALLROOM;     //Conservatory > W > Ballroom
    
// Infirmary connections
connections[INFIRMARY][NORTH] = -1;             //No connection North
connections[INFIRMARY][EAST] = -1;              //No connection East
connections[INFIRMARY][SOUTH] = -1;             //No connection South
connections[INFIRMARY][WEST] = COMMONROOM;      //Infirmary > W > Common Room

// Ballroom connections
connections[BALLROOM][NORTH] = COMMONROOM;      //Ballroom > N > Common Room
connections[BALLROOM][EAST] = CONSERVATORY;     //Ballroom > E > Conservatory 
connections[BALLROOM][SOUTH] = -1;              //No connection South
connections[BALLROOM][WEST] = -1;               //No connection West
    
// Game state
int currentRoom = COMMONROOM; // Start in the Common Room 
    
// Game loop
while (gameRunning) {
// Display current room information
cout << "\nYou are in the " << roomNames[currentRoom] << endl;
cout << roomDescriptions[currentRoom] << endl;
if (roomActions[currentRoom] != nullptr) {
    roomActions[currentRoom]();
}
if (!gameRunning) {
    break;
}
        
// Show available exits
cout << "Exits: ";
 bool hasExits = false;
for (int dir = 0; dir < NUM_DIRECTIONS; dir++) {
    if (connections[currentRoom][dir] != -1) {
        cout << DIRECTION_NAMES[dir] << " ";
        hasExits = true;
        }
    }
    if (!hasExits) {
        cout << "none";
    }
    cout << endl;
    // Get player input
string command;
    cout << "\nWhat would you like to do? ";
    cin >> command;
        
    // Process movement commands
    if (command == "north" || command == "n") {
        if (connections[currentRoom][NORTH] != -1) {
            currentRoom = connections[currentRoom][NORTH];
        } else {
            cout << "You can't go that way." << endl;
        }
    } else if (command == "east" || command == "e") {
        if (connections[currentRoom][EAST] != -1) {
            currentRoom = connections[currentRoom][EAST];
        } else {
            cout << "You can't go that way." << endl;
        }
    } else if (command == "south" || command == "s") {
        if (connections[currentRoom][SOUTH] != -1) {
            currentRoom = connections[currentRoom][SOUTH];
        } else {
            cout << "You can't go that way." << endl;
        }
    } else if (command == "west" || command == "w") {
        if (connections[currentRoom][WEST] != -1) {
            currentRoom = connections[currentRoom][WEST];
        } else {
            cout << "You can't go that way." << endl;
        }
    } else if (command == "quit" || command == "q") {
        gameRunning = false;
    } else {
        cout << "I don't understand that command." << endl;
    }
}
cout << "Thanks for playing!" << endl;
return 0;
}
// end main

void commonroom() {
    cout << "Gold accents decorate the dome, and the balcony has an overlook of the mountain town." << endl;
    cout << "Velvet furniture and glass accents are scattered throughout the vast room." << endl;
    cout << line << endl;
    cout << "Seraphina is sitting on a seat, reading a book." << endl;
    cout << "Wanna talk with Seraphina?" << endl;
    cout << "[1] Yes" << endl;
    cout << "[2] No" << endl;
    talktoSeraphinachoice = readChoice();
if (1 == talktoSeraphinachoice) {
    cout << line << endl;
    cout << "Seraphina: Hi! What's up?" << endl;
    cout << "[1] I have the missing vase piece!!" << endl;
    cout << "[2] Where should I start?" << endl;
    cout << "[3] Just saying hi!" << endl;
    Seraphinachoices = readChoice();
    cout << line << endl;
    if (1 == Seraphinachoices) {
        if (!hasvasepiece) {
            cout << "Seraphina: Hahaha, funny joke." << endl;
            cout << "On a real note, come find me when you find the vase piece, okay?" << endl;
            cout << line << endl;
        } else if (hasvasepiece) {
            cout << "Seraphina: Wow!! you actually have it, that's great!" << endl;
            cout << "Let me go get my clubmates, just give us a day to fix it and don't worry about it from now on!! " << endl;
            cout << "We've got you, there's no chance you'll lose your scholarship now. " << endl;
            cout << " * They fix the vase, and you go on to live your best life, with no worries about losing your scholarship at this" << endl;
            cout << "prestigious academy. * " << endl;
            cout << " * YOU WON!:D * " << endl;
            gameRunning = false;
            
        } 
    } else if (2 == Seraphinachoices) {
        cout << "Seraphina: Ummm, I would say find Jason, he has eyes everywhere." << endl;
        cout << "Maybe he knows something about the vase piece. " << endl;
        unlockjason = true;
        cout << line << endl;
    } else if (3 == Seraphinachoices) {
        cout << "Seraphina: Hi! " << endl;
        cout << "I can't wait until you find the vase piece. " << endl;
        cout << "I know it might be a bit difficult, this academy is massive." << endl;
        cout << "Welcome though! So happy you're here." << endl;
        cout << line << endl;
    } else {
        cout << "That's not a valid choice, please try again." << endl;
    }
} else if (2 == talktoSeraphinachoice) {
    return;
} else {
    cout << "That's not a valid choice, please try again." << endl;
}
}

void studyhall() {
    cout << "Auburn wooden long tables with perfect matching auburn chairs, and scattered study supplies" << endl;
    cout << "Stone statues and luxury detail decorate the grand hall. You could hear a pin drop." << endl;
    cout << " " << endl;
    cout << "Out of the corner of your eye, you see a blonde guy who is writing intensively into a notebook." << endl;
    cout << line << endl;
    if (unlockjason) {
        cout << "It seems like this might be who Seraphina was talking about. " << endl;
        cout << "[1] Approach him" << endl;
        cout << "[2] Ignore him" << endl;
        talktoJasonchoice = readChoice();
        if (talktoJasonchoice == 1 && !unlockaurelia) {
            cout << line << endl;
            cout << "Jason: Shhhh! I'm trying to study here. Do you need something right now?" << endl;
            cout << "[1] Do you know anything about a missing vase piece?" << endl;
            cout << "[2] Just wanted to say hello!" << endl;
            cout << "[3] Never mind..." << endl;
            Jasonchoices = readChoice();
            if (Jasonchoices == 1) {
                cout << line << endl;
                cout << "Jason: I mean, I did see a golden suspicious box around the academy not too long ago," << endl;
                cout << "Maybe that has something to do with it?" << endl;
                cout << "It was locked though, so find the combination to the box," << endl;
                cout << "I'm sure someone has it around here." << endl;
                cout << "I'm going back to studying now, okay?" << endl;
                unlockaurelia = true;
                cout << line << endl;
            } else if (Jasonchoices == 2) {
                cout << "Jason: Oh... Hi! " << endl;
                cout << "Sorry I was so rude, I just have a test coming up, I'm stressed." << endl;
                cout << "We could catch up another day though, when I'm not studying." << endl;
            } else if (Jasonchoices == 3) {
                cout << "Jason: Oh! Alright." << endl;
            } else {
                cout << "That's not a valid choice, please try again." << endl;
            }
        } else if (talktoJasonchoice == 2) {
            return;
        } else if (talktoJasonchoice == 1 && unlockaurelia) {
            cout << line << endl;
            cout << "Jason: Remember, I'm trying to study here!" << endl;
            cout << line << endl;
        } else {
            cout << "That's not a valid choice, please try again." << endl;
        }
    }
}
void conservatory() {
cout << "The sunlight is beaming in, and the detailed white arches of the conservatory are bright" << endl;
cout << "The flowers make a rainbow of different colors; there are butterflies as well" << endl;
cout << "On the other side of the conservatory, there is a redhead girl sniffing flowers." << endl;
cout << "She notices you coming in and immediately scowls" << endl;

if (!unlockbandaid) {
cout << "[1] Attempt to strike up a conversation with her" << endl;
cout << "[2] Sniff a flower too" << endl;
talktoAureliachoice = readChoice();
    if (talktoAureliachoice == 1 && unlockaurelia) {
cout << "Aurelia: What do you want? " << endl;
cout << "[1] Do you know anything about a combination to a box?" << endl;
cout << "[2] Nothing.. you scare me." << endl;
Aureliachoices = readChoice();
        if (Aureliachoices == 1) {
    cout << "I might've seen a 4-digit code somewhere.. maybe that's what you're looking for?" << endl;
    cout << "I'll only give it to you if you get me a bandaid though." << endl;
    cout << "I got a papercut earlier, it hurts and I don't know where I could find one." << endl;
    cout << "Don't bother me until you find one." << endl;
    unlockbandaid = true;
        } else if (Aureliachoices == 2) {
    cout << "Uhhh.. I don't really care." << endl;
        }
    } else if (talktoAureliachoice == 1 && !unlockaurelia) {
        cout << "You: Nice weather out huh?" << endl;
        cout << "Aurelia: ...I don't care about the weather ... " << endl;
    } else if (talktoAureliachoice == 2) {
    cout << "The flowers smell good!!" << endl;
    } else {
    cout << "That's not a valid choice, please try again." << endl;
        }
} else if (unlockbandaid) {
cout << "Talk to Aurelia? " << endl;
cout << "[1] Yes" << endl;
 cout << "[2] No" << endl;
talktoaureliaagain = readChoice();
    if (talktoaureliaagain == 1 && hasbandaid) {
        cout << "You: I have your bandaid!" << endl;
        cout << "*You give the bandaid to Aurelia*" << endl;
        cout << "Oh, you did find one! I guess this means I'll give you the code I found..." << endl;
        cout << "I saw 0117 on a post it note in class. That's all I can give you." << endl;
        unlock4digcode = true;
    } else if (talktoaureliaagain == 1 && !hasbandaid) {
            cout << "Aurelia: Ummm.. let me know when you find a bandaid." << endl;
    } else if (talktoaureliaagain ==2) {
            return;
    } else {
        cout << "That's not a valid choice, please try again." << endl;
    }   
} else if (unlock4digcode) {
cout << "Aurelia realizes it's you and cracks a smile. " << endl;
}
}

void infirmary() {
cout << "A nurse is sitting at the front desk, and the air smells like disinfectants and fresh linen. " << endl;
if (!unlockbandaid) {
   cout <<  "You look around, but it doesn't seem like the piece of vase would be here." << endl;
} else if (unlockbandaid) {
    cout << "Talk to the nurse?" << endl;
    cout << "[1] Yes" << endl;
    cout << "[2] No" << endl;
    Nursechoice = readChoice();
    if (Nursechoice == 1 && !hasbandaid) {
        cout << "The nurse: What can I do for you? " << endl;
        cout << "You: I need a bandaid for someone I know." << endl;
        cout << "She has an injury. " << endl;
        cout << "The nurse: Oh dear!" << endl;
        cout << "*Gives you the bandaid*" << endl;
        cout << "The nurse: That should be good enough!" << endl;
        hasbandaid = true;
    } else if (Nursechoice == 2) {
        return;
    } else if (Nursechoice == 1 && hasbandaid) {
        cout << "The Nurse: let me know if there is anything else I can do for you!" << endl;
    } else {
        cout << "That's not a valid choice, please try again." << endl;

    }
}
}

void ballroom() {
cout << "For some reason, there is classical music playing. There are grandeur columns surrounding the room." << endl;
cout << "You spot a golden box leaned against a corinthian pillar. " << endl;
cout << "[1] Ignore it" << endl;
cout << "[2] Inspect it" << endl;
boxchoice = readChoice();
if (boxchoice == 1) {
    return;
} else if (boxchoice ==2) {
    cout << "It's a pretty, gold box that requires a 4 number combination to open..." << endl;
    if (!unlock4digcode) {
        cout << "You: I don't really want to try a random combination.. I'd have to just guess." << endl;
        cout << "[1] try to guess the combination anyways " << endl;
        cout << "[2] Nevermind!! " << endl;
        choiceopenbox = readChoice();
    } else if (unlock4digcode) {
        cout << "You: Should I open it? I have the code now." << endl;
        cout << "[1] Type in a 4 digit code" << endl;
        cout << "[2] Maybe later" << endl;
        choiceopenbox = readChoice();
    } else {
        cout << "That's not a valid choice, please try again." << endl;
    }
    if (choiceopenbox == 1) {
        cout << "What code should I try?";
        cin >> trycode;
        if (trycode == "0117") {
            cout << "It unlocked." << endl;
            cout << "The vase piece is in here!" << endl;
            cout << "*You pick up the vase piece*" << endl;
            cout << "I should find Seraphina and let her know." << endl;
            hasvasepiece = true;
        }
    } else if (choiceopenbox == 2) {
        cout << "I guess I'll try and open this box later.";
    }
}




}