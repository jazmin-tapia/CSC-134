//final project prototype// M6HW
//Jazmin Tapia
// CSC 134
// December 2nd 2026
// gold
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <limits>
using namespace std;

string line = "--------------------------------------------------------------------------";
int bandaidchoice;
int talktoAmeliachoice;
int talktoAngelinechoice;
int talktoFreddiechoice;
int Freddiechoices;
int Angelinechoices;
int Ameliachoices;
int talktoameliaagain;
int Nursechoice;
int boxchoice;
int choiceopenbox;
string trycode;
bool hasbandaid = false;
bool hasvasepiece = false;
bool unlockfreddie = false;
bool unlockamelia = false;
bool unlockbandaid = false;
bool unlock4digcode = false;
bool hascatalogcard = false;
bool hasboxkey = false;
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
ARTGALLERY = 5,
COURTYARD = 6,
ARCHIVES = 7,
NUM_ROOMS = 8
};

void showInventory() {
    cout << line << endl;
    cout << "Inventory and quest progress:" << endl;
    if (hasbandaid) {
        cout << "- Bandaid: carrying" << endl;
    } else if (unlock4digcode) {
        cout << "- Bandaid: given to Amelia" << endl;
    } else {
        cout << "- Bandaid: not collected" << endl;
    }

    if (hascatalogcard) {
        cout << "- Artifact catalog card: carrying" << endl;
    } else if (hasboxkey) {
        cout << "- Artifact catalog card: returned to the Archives" << endl;
    } else {
        cout << "- Artifact catalog card: not collected" << endl;
    }

    cout << "- Brass display-box key: " << (hasboxkey ? "have it" : "not found") << endl;
    cout << "- Box combination: " << (unlock4digcode ? "learned" : "not learned") << endl;
    cout << "- Missing vase piece: " << (hasvasepiece ? "found" : "not found") << endl;
    cout << line << endl;
}

void showMap(const string roomNames[NUM_ROOMS],
             const int connections[NUM_ROOMS][NUM_DIRECTIONS],
             int currentRoom) {
    cout << line << endl;
    cout << "Academy map:" << endl;
    for (int room = 0; room < NUM_ROOMS; room++) {
        cout << "- " << roomNames[room];
        if (room == currentRoom) {
            cout << " (you are here)";
        }
        cout << ": ";

        bool hasExits = false;
        for (int dir = 0; dir < NUM_DIRECTIONS; dir++) {
            if (connections[room][dir] != -1) {
                if (hasExits) {
                    cout << ", ";
                }
                cout << DIRECTION_NAMES[dir] << " to " << roomNames[connections[room][dir]];
                hasExits = true;
            }
        }
        if (!hasExits) {
            cout << "no exits";
        }
        cout << endl;
    }
    cout << line << endl;
}

void commonroom();
void studyhall();
void infirmary();
void conservatory();
void ballroom();
void artgallery();
void courtyard();
void archives();


// start main 
int main() {
// Optional room-specific actions, indexed by Room
cout << "You: Oh no.. I just knocked over this fancy vase! It looks really expensive and old..." << endl;
cout << line << endl;
cout << "Angeline: It looks like you broke something.." << endl;
cout << "That vase was worth 80,000 dollars!" << endl;
cout << "Are you a new student? I'm Angeline, a part of the History club at Crown Heights Academy." << endl;
cout << line << endl;
cout << "You: yeah, will I get in trouble for breaking the vase? I don't want to lose my scholarship here!" << endl;
cout << line << endl;
cout << "Angeline: Oh, don't worry! Just find all the missing pieces of the vase and we can put it back together!" << endl;
cout << line << endl;
cout << "You: All right.." << endl;
cout << "You find most pieces over the next few days, but notice there is a piece missing.." << endl;
cout << line << endl;
cout << "Angeline: Oh! Find the last piece, it must be in the Academy somewhere, " << endl;
cout << "Bring it to me and we'll fix it for you; just let me know when you find it. I'll be waiting. " << endl;
cout << line << endl;
cout << "  " << endl;

void (*roomActions[NUM_ROOMS])() = {
    commonroom,
    studyhall,
    conservatory,
    infirmary,
    ballroom,
    artgallery,
    courtyard,
    archives
};


 // Room names array
string roomNames[NUM_ROOMS] = {
"Common Room",
"Study Hall",
"Conservatory",
"Infirmary",
"Ballroom",
"Art Gallery",
"Courtyard",
"Archives"
};
// Room descriptions array
 string roomDescriptions[NUM_ROOMS] = {
"A large, sophisticated room with a central crystal chandelier. Fancy pillars surround the interior" ,
"Walls align with perfectly rowed books. Tall shelves with tall arches, wtih a marble shining floor.",
"A spacious, glass enclosed building with luscious flowers, plants and greenery surrounding it.",
"A grand medical room, with medical beds and an abundance of medical supplies. ",
"A grand, sophisticated ballroom, with detailed crown molding and the most detailed chandelier. ",
"Portraits of the academy's founders line the walls, and a curator carefully dusts the frames.",
"A quiet courtyard with stone paths, ivy-covered walls, and a small fountain.",
"A quiet records room filled with old ledgers, locked cabinets, and the smell of paper."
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
connections[STUDYHALL][EAST] = COMMONROOM;      //Study Hall > E > Common Room 
connections[STUDYHALL][NORTH] = ARTGALLERY;     //Study Hall > N > Art Gallery
connections[STUDYHALL][SOUTH] = -1;             //No connection South
connections[STUDYHALL][WEST] = -1;              //No connection West
    
// Conservatory connections
connections[CONSERVATORY][NORTH] = -1;          //No connection North
connections[CONSERVATORY][EAST] = -1;           //No connection East
connections[CONSERVATORY][SOUTH] = COURTYARD;   //Conservatory > S > Courtyard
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

// Art Gallery connections
connections[ARTGALLERY][NORTH] = -1;
connections[ARTGALLERY][EAST] = ARCHIVES;
connections[ARTGALLERY][SOUTH] = STUDYHALL;
connections[ARTGALLERY][WEST] = -1;

// Courtyard connections
connections[COURTYARD][NORTH] = CONSERVATORY;
connections[COURTYARD][EAST] = -1;
connections[COURTYARD][SOUTH] = -1;
connections[COURTYARD][WEST] = -1;

// Archives connections
connections[ARCHIVES][NORTH] = -1;
connections[ARCHIVES][EAST] = -1;
connections[ARCHIVES][SOUTH] = -1;
connections[ARCHIVES][WEST] = ARTGALLERY;
    
// Game state
int currentRoom = COMMONROOM; // Start in the Common Room 
bool showCurrentRoom = true;
    
// Game loop
while (gameRunning) {
// Display current room information
if (showCurrentRoom) {
cout << "\nYou are in the " << roomNames[currentRoom] << endl;
cout << roomDescriptions[currentRoom] << endl;
if (roomActions[currentRoom] != nullptr) {
    roomActions[currentRoom]();
}
if (!gameRunning) {
    break;
}
showCurrentRoom = false;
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
    cout << "\nWhat would you like to do? (direction, inventory, map, quit) ";
    cin >> command;
        
    // Process movement commands
    if (command == "north" || command == "n") {
        if (connections[currentRoom][NORTH] != -1) {
            currentRoom = connections[currentRoom][NORTH];
            showCurrentRoom = true;
        } else {
            cout << "You can't go that way." << endl;
        }
    } else if (command == "east" || command == "e") {
        if (connections[currentRoom][EAST] != -1) {
            currentRoom = connections[currentRoom][EAST];
            showCurrentRoom = true;
        } else {
            cout << "You can't go that way." << endl;
        }
    } else if (command == "south" || command == "s") {
        if (connections[currentRoom][SOUTH] != -1) {
            currentRoom = connections[currentRoom][SOUTH];
            showCurrentRoom = true;
        } else {
            cout << "You can't go that way." << endl;
        }
    } else if (command == "west" || command == "w") {
        if (connections[currentRoom][WEST] != -1) {
            currentRoom = connections[currentRoom][WEST];
            showCurrentRoom = true;
        } else {
            cout << "You can't go that way." << endl;
        }
    } else if (command == "inventory" || command == "i") {
        showInventory();
    } else if (command == "map" || command == "m") {
        showMap(roomNames, connections, currentRoom);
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
    cout << "Angeline is sitting on a seat, reading a book." << endl;
    cout << "Wanna talk with Angeline?" << endl;
    cout << "[1] Yes" << endl;
    cout << "[2] No" << endl;
    talktoAngelinechoice = readChoice();
if (1 == talktoAngelinechoice) {
    cout << line << endl;
    cout << "Angeline: Hi! What's up?" << endl;
    cout << "[1] I have the missing vase piece!!" << endl;
    cout << "[2] Where should I start?" << endl;
    cout << "[3] Just saying hi!" << endl;
    Angelinechoices = readChoice();
    cout << line << endl;
    if (1 == Angelinechoices) {
        if (!hasvasepiece) {
            cout << "Angeline: Hahaha, funny joke." << endl;
            cout << "On a real note, come find me when you find the vase piece, okay?" << endl;
            cout << line << endl;
        } else if (hasvasepiece) {
            cout << "Angeline: Wow!! you actually have it, that's great!" << endl;
            cout << "Let me go get my clubmates, just give us a day to fix it and don't worry about it from now on!! " << endl;
            cout << "We've got you, there's no chance you'll lose your scholarship now. " << endl;
            cout << " * They fix the vase, and you go on to live your best life, with no worries about losing your scholarship at this" << endl;
            cout << "prestigious academy. * " << endl;
            cout << line << endl;
            cout << " * YOU WON!:D * " << endl;
            gameRunning = false;
            
        } 
    } else if (2 == Angelinechoices) {
        cout << "Angeline: Ummm, I would say find Freddie, he has eyes everywhere." << endl;
        cout << "Maybe he knows something about the vase piece. " << endl;
        unlockfreddie = true;
        cout << line << endl;
    } else if (3 == Angelinechoices) {
        cout << "Angeline: Hi! " << endl;
        cout << "I can't wait until you find the vase piece. " << endl;
        cout << "I know it might be a bit difficult, this academy is massive." << endl;
        cout << "Welcome though! So happy you're here." << endl;
        cout << line << endl;
    } else {
        cout << "That's not a valid choice, please try again." << endl;
    }
} else if (2 == talktoAngelinechoice) {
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
    if (unlockfreddie) {
        cout << "It seems like this might be who Angeline was talking about. " << endl;
        cout << "[1] Approach him" << endl;
        cout << "[2] Ignore him" << endl;
        talktoFreddiechoice = readChoice();
        if (talktoFreddiechoice == 1 && !unlockamelia) {
            cout << line << endl;
            cout << "Freddie: Shhhh! I'm trying to study here. Do you need something right now?" << endl;
            cout << "[1] Do you know anything about a missing vase piece?" << endl;
            cout << "[2] Just wanted to say hello!" << endl;
            cout << "[3] Never mind..." << endl;
            Freddiechoices = readChoice();
            if (Freddiechoices == 1) {
                cout << line << endl;
                cout << "Freddie: I mean, I did see a golden suspicious box around the academy not too long ago," << endl;
                cout << "Maybe that has something to do with it?" << endl;
                cout << "It was locked though, so find the combination to the box," << endl;
                cout << "I'm sure someone has it around here." << endl;
                cout << "I'm going back to studying now, okay?" << endl;
                unlockamelia = true;
                cout << line << endl;
            } else if (Freddiechoices == 2) {
                cout << line << endl;
                cout << "Freddie: Oh... Hi! " << endl;
                cout << "Sorry I was so rude, I just have a test coming up, I'm stressed." << endl;
                cout << "We could catch up another day though, when I'm not studying." << endl;
                cout << line << endl;
            } else if (Freddiechoices == 3) {
                cout << line << endl;
                cout << "Freddie: Oh! Alright." << endl;
                cout << line << endl;
            } else {
                cout << "That's not a valid choice, please try again." << endl;
            }
        } else if (talktoFreddiechoice == 2) {
            cout << "You leave Freddie alone and look around the Study Hall." << endl;
        } else if (talktoFreddiechoice == 1 && unlockamelia) {
            cout << line << endl;
            cout << "Freddie: Remember, I'm trying to study here!" << endl;
            cout << line << endl;
        } else {
            cout << "That's not a valid choice, please try again." << endl;
        }
    }
    if (!hascatalogcard && !hasboxkey) {
        cout << "An old artifact catalog card has slipped behind the return desk." << endl;
        cout << "[1] Pick up the card" << endl;
        cout << "[2] Leave it" << endl;
        int cardchoice = readChoice();
        if (cardchoice == 1) {
            hascatalogcard = true;
            cout << "You pick up the card. The Archives might know who it belongs to." << endl;
        } else if (cardchoice != 2) {
            cout << "That's not a valid choice, please try again." << endl;
        }
    }
}
void conservatory() {
cout << "The sunlight is beaming in, and the detailed white arches of the conservatory are bright" << endl;
cout << "The flowers make a rainbow of different colors; there are butterflies as well" << endl;
cout << "On the other side of the conservatory, there is a redhead girl sniffing flowers." << endl;
cout << "  " << endl;
cout << "She notices you coming in and immediately scowls." << endl;
cout << line << endl;
if (!unlockbandaid) {
cout << "[1] Attempt to strike up a conversation with her" << endl;
cout << "[2] Sniff a flower too" << endl;
talktoAmeliachoice = readChoice();
    if (talktoAmeliachoice == 1 && unlockamelia) {
cout << line << endl;
cout << "Amelia: What do you want? " << endl;
cout << "[1] Do you know anything about a combination to a box?" << endl;
cout << "[2] Nothing.. you scare me." << endl;
Ameliachoices = readChoice();
        if (Ameliachoices == 1) {
    cout << line << endl;
    cout << "Amelia: I might've seen a 4-digit code somewhere.. maybe that's what you're looking for?" << endl;
    cout << "I'll only give it to you if you get me a bandaid though." << endl;
    cout << "I got a papercut earlier, it hurts and I don't know where I could find one." << endl;
    cout << "Don't bother me until you find one." << endl;
    cout << line << endl;
    unlockbandaid = true;
        } else if (Ameliachoices == 2) {
    cout << line << endl;
    cout << "Amelia: Uhhh.. I don't really care." << endl;
    cout << line << endl;
        }
    } else if (talktoAmeliachoice == 1 && !unlockamelia) {
        cout << line << endl;
        cout << "You: Nice weather out huh?" << endl;
        cout << "Amelia: ...I don't care about the weather ... " << endl;
        cout << line << endl;
    } else if (talktoAmeliachoice == 2) {
    cout << line << endl;
    cout << "The flowers smell good!!" << endl;
    cout << line << endl;
    } else {
    cout << "That's not a valid choice, please try again." << endl;
        }
} else if (unlockbandaid) {
cout << "Talk to Amelia? " << endl;
cout << "[1] Yes" << endl;
 cout << "[2] No" << endl;
talktoameliaagain = readChoice();
    if (talktoameliaagain == 1 && hasbandaid) {
        cout << line << endl;
        cout << "You: I have your bandaid!" << endl;
        cout << "*You give the bandaid to Amelia*" << endl;
        cout << "Oh, you did find one! I guess this means I'll give you the code I found..." << endl;
        cout << "I saw 0117 on a post it note in class. That's all I can give you." << endl;
        unlock4digcode = true;
        cout << line << endl;
    } else if (talktoameliaagain == 1 && !hasbandaid) {
            cout << line << endl;
            cout << "Amelia: Ummm.. let me know when you find a bandaid." << endl;
            cout << line << endl;
    } else if (talktoameliaagain ==2) {
            return;
    } else {
        cout << "That's not a valid choice, please try again." << endl;
    }   
} else if (unlock4digcode) {
cout << "Amelia realizes it's you and cracks a smile. " << endl;
}
}

void infirmary() {
cout << "A nurse is sitting at the front desk, and the air smells like disinfectants and fresh linen. " << endl;
if (!unlockbandaid) {
   cout << "   " << endl;
   cout <<  "You look around, but it doesn't seem like the piece of vase would be here." << endl;
   cout << line << endl;
} else if (unlockbandaid) {
    cout << "   " << endl;
    cout << "Talk to the nurse?" << endl;
    cout << "[1] Yes" << endl;
    cout << "[2] No" << endl;
    Nursechoice = readChoice();
    if (Nursechoice == 1 && !hasbandaid) {
        cout << line << endl;
        cout << "The nurse: What can I do for you? " << endl;
        cout << "You: I need a bandaid for someone I know." << endl;
        cout << "She has an injury. " << endl;
        cout << "The nurse: Oh dear!" << endl;
        cout << "*Gives you the bandaid*" << endl;
        cout << "The nurse: That should be good enough!" << endl;
        hasbandaid = true;
        cout << line << endl;
    } else if (Nursechoice == 2) {
        return;
    } else if (Nursechoice == 1 && hasbandaid) {
        cout << line << endl;
        cout << "The Nurse: let me know if there is anything else I can do for you!" << endl;
        cout << line << endl;
    } else {
        cout << "That's not a valid choice, please try again." << endl;

    }
}
}

void ballroom() {
cout << "For some reason, there is classical music playing. There are grandeur columns surrounding the room." << endl;
cout << line << endl;
cout << "You spot a golden box leaned against a corinthian pillar. " << endl;
cout << "A combination dial and a small brass keyhole secure its lid." << endl;
cout << "[1] Ignore it" << endl;
cout << "[2] Inspect it" << endl;
boxchoice = readChoice();
cout << line << endl;
if (boxchoice == 1) {
    return;
} else if (boxchoice ==2) {
    cout << "It's a pretty, gold box that requires a 4 number combination to open..." << endl;
    cout << "   " << endl;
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
        if (!hasboxkey) {
            cout << line << endl;
            cout << "The box stays shut. You need a small brass key for its keyhole." << endl;
            cout << line << endl;
        } else {
            cout << line << endl;
            cout << "What code should I try?" << endl;
            cin >> trycode;
            if (trycode == "0117") {
                cout << line << endl;
                cout << "It unlocked." << endl;
                cout << "The vase piece is in here!" << endl;
                cout << "*You pick up the vase piece*" << endl;
                cout << "I should find Angeline and let her know." << endl;
                hasvasepiece = true;
                cout << line << endl;
            } else {
                cout << line << endl;
                cout << "That's the wrong code, it won't unlock." << endl;
                cout << line << endl;
            }
        }
    } else if (choiceopenbox == 2) {
        cout << "I guess I'll try and open this box later." << endl;

    }
}

}

void artgallery() {
    cout << "A curator named Ms. Bell is polishing one of the academy's old portraits." << endl;
    cout << "[1] Ask about the portrait" << endl;
    cout << "[2] Look at the portraits" << endl;
    cout << "[3] Leave her alone" << endl;
    int choice = readChoice();

    if (choice == 1) {
        cout << "Ms. Bell: This portrait shows the academy's first graduating class." << endl;
    } else if (choice == 2) {
        cout << "One portrait shows the academy's first students standing beside a vase." << endl;
    } else if (choice != 3) {
        cout << "That's not a valid choice, please try again." << endl;
    }
}

void courtyard() {
    cout << "Theo, the groundskeeper, is tending to the flowers beside the fountain." << endl;
    cout << "[1] Ask Theo for a hint" << endl;
    cout << "[2] Listen to the fountain" << endl;
    cout << "[3] Leave" << endl;
    int choice = readChoice();

    if (choice == 1) {
        cout << line << endl;
        if (!unlockfreddie) {
            cout << "Theo: Angeline in the Common Room can point you in the right direction." << endl;
        } else if (!unlockamelia) {
            cout << "Theo: Freddie spends most of his time in the Study Hall. Try asking him about the vase." << endl;
        } else if (!unlockbandaid) {
            cout << "Theo: I saw Amelia in the Conservatory looking at a note. She might know about the box." << endl;
        } else if (!hasbandaid) {
            cout << "Theo: The Infirmary keeps first-aid supplies. The nurse should be able to help." << endl;
        } else if (!unlock4digcode) {
            cout << "Theo: Now that you have a bandaid, go give it to Amelia in the Conservatory." << endl;
        } else if (!hascatalogcard && !hasboxkey) {
            cout << "Theo: I heard the archivist needs an artifact catalog card from the Study Hall. The Archives are beside the Art Gallery." << endl;
        } else if (!hasboxkey) {
            cout << "Theo: Take that catalog card to the archivist in the Archives. They can lend you the display box's key." << endl;
        } else if (!hasvasepiece) {
            cout << "Theo: The golden box is in the Ballroom. Use its key and Amelia's combination." << endl;
        } else {
            cout << "Theo: You found the piece! Angeline is in the Common Room." << endl;
        }
        cout << line << endl;
    } else if (choice == 2) {
        cout << "The fountain's water is cool and clear. A few butterflies drift past." << endl;
    } else if (choice != 3) {
        cout << "That's not a valid choice, please try again." << endl;
    }
}

void archives() {
    cout << "Archivist Rowan is organizing the academy's old records." << endl;
    if (hasboxkey) {
        cout << "Rowan: Thanks for returning the catalog card. The brass key is yours to keep." << endl;
    } else if (hascatalogcard) {
        cout << "Rowan: This card identifies the founder's display box. May I keep it with the records?" << endl;
        cout << "[1] Give Rowan the card" << endl;
        cout << "[2] Keep it for now" << endl;
        int choice = readChoice();
        if (choice == 1) {
            hascatalogcard = false;
            hasboxkey = true;
            cout << "Rowan: Thank you! You can borrow the small brass key to the display box." << endl;
        } else if (choice == 2) {
            cout << "Rowan: Please bring it back when you can." << endl;
        } else {
            cout << "That's not a valid choice, please try again." << endl;
        }
    } else {
        cout << "Rowan: The catalog card for the founder's display box is missing. Bring it from the Study Hall, and I'll lend you the brass key." << endl;
    }
}