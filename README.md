# The Last Train - CS 1002 Programming Fundamentals Project

**Group Members:** Bisma Tahir (26I-0012) & Abeeha Shahzad (26I-0024)

## Overview

A deterministic 2D text-based rescue game developed in C++17 using strictly primitive, procedural programming (no OOP, no Structs). The player must navigate a 5-floor building, rescue a passenger and a cat, solve the cabinet puzzle, and prepare the train.

## Build Instructions (g++ C++17)

To compile the game, run the following command in the root directory:

```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/core/*.cpp -o last_train
```

## How to Run the Simulation

1. Ensure the data/ folder contains building.txt and initial-state.txt.
2. Ensure the out/ folder exists (the game will write savegame.txt and game_summary.txt here).
3. Execute the compiled binary by this command:

```bash
   ./last_train
```

4. Follow the on-screen dashboard prompts. You can type commands like move, inspect, collect, use, save, load, help, or quit.

## Step by Step Determinism Verification

The simulation is strictly deterministic: identical initial states and command sequences will produce identical outputs everytime (text based game).

To verify the deterministic file outputs, follow these steps:

1. Ensure the data/ folder contains the pre-recorded winning command sequence file (my_win.txt).
2. Execute the game and feed the commands directly into the program using input redirection:

```bash
   ./last_train < data/my_win.txt
```

3. The game will automatically run through the entire sequence, print the victory screen, and terminate.
4. Open the generated report file:
   cat out/game*summary.txt
   *(You will see the final score, the victory status, and the completed objectives checklist).\_
5. Prove Determinism: Run the exact command again:

```bash
./last_train < data/my_win.txt
```

6. Compare the newly generated out/game_summary.txt and out/savegame.txt with the previous ones.Run the exact commad:

```bash
diff out/game_summary.txt out/run1.txt && echo "IDENTICAL"
```

It will print

```bash
"IDENTICAL"
```

It means both are completely identical character-by-character, proving the deterministic requirement of the project.
