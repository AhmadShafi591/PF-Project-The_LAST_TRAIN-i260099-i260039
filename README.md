THE LAST TRAIN:
==============

CS-1002: Programming Fundamentals (AI & DS) - Semester Project
Team: Aynan Mehar (26i-0039) and Ahmad Shafi (26i-0099)

About the game:
--------------

The Last Train is a text-based rescue game written in C++17. The player explores a building with 5 floors and 4 rooms on each floor. The goal is to rescue an injured passenger and a stranded cat, find the three hidden clue digits (4, 2, 7), open the cabinet with the code to get the Train Key, and prepare the train at F5-R2 before Energy or Time reaches 0.

Neighbouring rooms on a floor are joined by a door, a window, a locked door (needs the Master Key) or a solid wall. Stairs join the first rooms of neighbouring floors (F1-F2, F2-F3, F4-F5), Lift 1 joins rooms 2 and 3 of Floors 1 and 2, and Lift 2 joins the fourth rooms of Floors 2, 4 and 5.

Project structure:
-----------------

  - include/ - header files
  - src/core/ - source files
  - data/ - building.txt (map), initial-state.txt (starting values) and the test input files (test_win.txt, test_lose.txt, test_bad_input.txt, test_save.txt, test_load.txt)
  - out/ - savegame.txt, game_summary.txt and a sample run (run1.txt)
  - docs/ - architecture diagram, flowchart and console screenshot

The project is purely procedural: no structs or classes, only int, char, bool and arrays. There are no global variables; all game data is created in main() and passed to functions (by reference where a function must change it).

Build:
-----

g++ -std=c++17 -Wall -Wextra -Iinclude src/core/*.cpp -o last_train

The program compiles with no warnings.

Run:
---

Run the game from the project folder, because the file paths are relative (data/..., out/...).

./last_train          # Linux / Mac / Git Bash.  Windows: last_train.exe

1. The game asks 1. New game   2. Load saved game. Choosing 2 loads out/savegame.txt. If no valid save exists, a new game starts.
2. For a new game, enter the starting floor and room.
3. Each turn, choose an action from the menu:

+--------+----------------+------------------------------------------+
| Choice | Action         | What it asks for                         |
+--------+----------------+------------------------------------------+
| 1      | Move           | target floor and room                    |
| 2      | Inspect        | nothing; reveals clue digits in the room |
| 3      | Collect        | the item symbol, e.g. <                  |
| 4      | Use item       | the item symbol, e.g. %                  |
| 5      | Unlock cabinet | the three code digits (in F5-R1)         |
| 6      | Objectives     | nothing; shows the checklist             |
| 7      | Save           | nothing; writes out/savegame.txt         |
| 0      | Save and quit  | nothing                                  |
+--------+----------------+------------------------------------------+

To win: rescue the passenger (use the Medical Kit % in F4-R1), secure the cat (use the Cat Carrier @ in F3-R3), unlock the cabinet with 427 in F5-R1 and collect the Train Key ^, then go to F5-R2 and use the Train Key.

Costs:
-----

+-------------------------------+--------+------+
| Action                        | Energy | Time |
+-------------------------------+--------+------+
| Move (door, stairs)           | -2     | -1   |
| Move (window)                 | -3     | -2   |
| Lift journey                  | -4     | -3   |
| Inspect, collect, use, unlock | -1     | -1   |
+-------------------------------+--------+------+

Energy Pack +25 Energy, Emergency Toolkit +15 Energy, Observation Token +15 Time. Energy stays between 0 and 100 and Time between 0 and 100. The player starts with Energy 100 and Time 50. A rejected action costs nothing.

Score (maximum 520):
-------------------

Master Key 10, three clue digits 30, cabinet 30, Train Key 10, Fuse installed 20, Lift Pass 20, passenger 100, cat 100, train prepared 100, victory 100.

Sample run and determinism check:
--------------------------------

data/test_win.txt is a winning run that starts in F4-R2. The game reads its commands from the file instead of the keyboard. Expected result: Victory, Score 520 / 520, Energy 9, Time 3, 14 of 14 objectives. The output of this run is saved in out/run1.txt and the final report in out/game_summary.txt.

To check that the game is deterministic, play the same run twice and compare the results. On Linux / Mac / Git Bash:

./last_train < data/test_win.txt > out/run1.txt
./last_train < data/test_win.txt > out/run2.txt
diff out/run1.txt out/run2.txt

In Command Prompt (cmd):

last_train.exe < data\test_win.txt > out\run1.txt
last_train.exe < data\test_win.txt > out\run2.txt
fc out\run1.txt out\run2.txt

diff prints nothing and fc prints IDENTICAL, so the same commands always give the same output. (In PowerShell the < redirect does not work; use cmd or Get-Content data\test_win.txt | .\last_train.exe.)

Other test files: test_lose.txt (runs out of Time), test_bad_input.txt (every action is refused, Energy and Time unchanged), test_save.txt and test_load.txt (save a game, then load it).

Output files:
------------

  - out/savegame.txt - the saved game, overwritten each time the player saves
  - out/game_summary.txt - the final report (result, score, remaining Energy and Time, objective checklist), written when the game ends

Choices and assumptions:
-----------------------

  - Clue digits are not picked up; they are revealed by Inspect, once each.
  - Energy Packs, the Toolkit and the Token are used immediately when collected. The normal pickup cost applies first.
  - The Train Key is locked in the cabinet until the code 427 is entered.
  - Lift 2 works after the Fuse is installed in F3-R4 and the Lift Pass is collected. Before that, the Emergency Access Card gives 3 trips.
  - There is no direct door between rooms 2 and 3 on Floors 1 and 2; the player crosses using Lift 1.
  - Floors and rooms are read as single digits, so input errors (letters, empty input) can never crash the game; they are rejected with a message.
  - The config file lists a Time maximum of 50, but the project allows Time up to 100, so physics.cpp caps Time at 100.
  - Known limit: the summary report does not list the last room or the number of moves.
 
