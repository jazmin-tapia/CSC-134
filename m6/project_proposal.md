# CSC 134 Final Project Proposal

**Student:** Jazmin Tapia  
**Project:** Crown Heights Academy Mystery  
**Course:** CSC 134  
**Type:** Text-Based C++ Adventure Game

## Project Overview

Crown Heights Academy Mystery is a text-based adventure game set at a prestigious academy. The player has accidentally broken a valuable antique vase and must recover its final missing piece before Angeline and the History Club repair it.

The player explores five rooms, meets academy characters, collects a key item, learns a passcode, and opens a locked box to complete the quest.

## Story and Goal

The player begins in the Common Room after breaking a vase worth 80,000 dollars. Angeline offers to help, but only if the player finds all of the vase pieces. The player must locate the final piece somewhere in the academy.

The completed game will provide:

1. An introduction explaining the player's problem.
2. Room exploration using directional commands.
3. Character conversations that reveal clues.
4. A chain of tasks leading to the missing vase piece.
5. A successful ending when the player brings the piece to Angeline.

## Game Environment

The game contains five rooms:

| Room | Description |
| --- | --- |
| Common Room | The starting location and Angeline's waiting area |
| Study Hall | Freddie provides clues about the locked box |
| Conservatory | Amelia requests a bandage in exchange for a code |
| Infirmary | The nurse provides the requested bandage |
| Ballroom | The golden locked box contains the missing vase piece |

The rooms will be connected with a directional movement system:

- Common Room: east to the Infirmary, south to the Ballroom, west to the Study Hall
- Study Hall: east to the Common Room
- Conservatory: west to the Ballroom
- Infirmary: west to the Common Room
- Ballroom: north to the Common Room, east to the Conservatory

## Main Gameplay

The player will enter commands such as `north`, `east`, `south`, `west`, or `quit`. The game will display the player's current room, a room description, and available exits.

Room visits can trigger the following events:

- In the Common Room, speak with Angeline for an introduction and quest updates.
- In the Study Hall, speak with Freddie to learn that a locked box may contain the missing piece.
- In the Conservatory, speak with Amelia to learn that a four-digit code is needed.
- In the Infirmary, obtain a bandage for Amelia.
- In the Ballroom, enter the code and open the golden box.

The sequence is:

1. Learn the quest from Angeline.
2. Unlock Freddie's clue in the Study Hall.
3. Unlock Amelia's conversation in the Conservatory.
4. Retrieve a bandage from the Infirmary.
5. Return to Amelia and receive the code `0117`.
6. Enter the code in the Ballroom box.
7. Return the vase piece to Angeline to win.

## C++ Features

The project will use the following concepts:

- Enumerations for rooms and directions
- Arrays for room names and descriptions
- A two-dimensional adjacency array for room connections
- Functions for the main game loop and room actions
- Function pointers to execute the action associated with each room
- Boolean variables to track quest progress and collected items
- `cin` and `cout` for text input and output
- Input validation for numbered menu choices
- Loops for the game-running state and repeated exploration
- Strings for player commands and the four-digit box code

## User Interface

The interface is text-based and will include:

- A clear introduction and story setup
- Descriptive room headings
- Available movement directions
- Numbered dialogue choices
- Useful error messages for invalid choices
- A quit command
- A clear winning and closing message

## Planned Improvements

The submitted project may improve the current prototype by:

- Organizing repeated dialogue and menu code into clearer helper functions
- Improving input handling for movement and menu commands
- Adding a consistent player inventory display
- Adding more feedback after a clue or item is acquired
- Ensuring that all rooms and story states behave consistently
- Correcting prototype typos or isolated dialogue errors
- Testing every room and every required puzzle step

## Technical Structure

The proposed program structure follows a standard C++ layout:

| Section | Purpose |
| --- | --- |
| Includes and constants | Provide libraries and the separator line |
| Enumerations | Define directions and rooms |
| Function prototypes | Declare room and helper functions |
| `main()` | Initialize room connections and run the game loop |
| Room functions | Handle location descriptions and local interactions |

The final program will keep each room's behavior in a separate function:

- `commonroom()`
- `studyhall()`
- `conservatory()`
- `infirmary()`
- `ballroom()`

## Testing Plan

Testing will cover the complete quest and common user mistakes:

| Test | Expected Result |
| --- | --- |
| Move into each room using valid directions | Player reaches the correct room |
| Attempt to move through a wall | Display a direction-error message |
| Enter invalid menu input | Display a validation message |
| Enter `quit` or `q` | End the game |
| Ask Freddie before it is appropriate | The clue remains unavailable until unlocked |
| Talk to Amelia before Freddie | She has no useful clue yet |
| Request a bandage and return to Amelia | Amelia gives the code |
| Enter a wrong box code | Box remains locked |
| Enter `0117` in the box | Vase piece is collected |
| Return to Angeline with the piece | The winning ending appears |

## Project Timeline

1. Finalize the room map and quest order.
2. Clean up and organize the existing prototype.
3. Improve input validation and game-state transitions.
4. Test every story path and menu choice.
5. Compile and run the final program.
6. Submit the source code and project proposal.

## Completion Criteria

The project is complete when the program:

- Compiles successfully as C++.
- Starts in the Common Room.
- Allows valid movement among all five rooms.
- Implements the Freddie, Amelia, and nurse quest sequence.
- Collects a bandage and learns the box code.
- Opens the box with the correct code.
- Returns the vase piece to Angeline.
- Displays a winning ending.
