/*
Navon Moreland-Bell
 C++ 2025
 Due: 12/18/2025
 Lab Name: Lab 7 Battleship
 Desription: For this lab you will make a simple battleship game. If you’re not familiar
 with the game, some quick internet searches should help. For this lab, you will need four
 10 x 10 grids (two for the user and two for the computer). The program will begin with
 setup. The program will need to randomly place the computers 5 ships, making sure the
 ships do not overlap or go off board.


main.cpp
//  Final Project
//  Lab 7 – Battleship
//  Created by Navon M on 12/8/25.*/


#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

// CONSTANTS
const int SIZE = 10;
const char WATER = '~';
const char SHIP = '#';
const char HIT = 'H';
const char MISS = 'M';

// Ship sizes
const int CARRIER = 5;
const int BATTLESHIP = 4;
const int CRUISER = 3;
const int SUBMARINE = 3;
const int DESTROYER = 2;

// ===================== FUNCTION PROTOTYPES =====================
// PRE: board is a 10x10 char array.
// POST: fills the board with '~'.
void initBoard(char board[SIZE][SIZE]);

// PRE: board is initialized.
// POST: board is printed to the screen with axis labels.
void printBoard(const char board[SIZE][SIZE]);

// PRE: board exists.
// POST: returns true if ship fits and does not overlap.
bool validPlacement(char board[SIZE][SIZE], int x, int y, int size, char dir);

// PRE: placement is valid.
// POST: ship is placed on board using '#'.
void placeShip(char board[SIZE][SIZE], int x, int y, int size, char dir);

// PRE: board exists.
// POST: randomly places all 5 computer ships.
void placeComputerShips(char board[SIZE][SIZE]);

// PRE: board exists.
// POST: user places one ship with input validation.
void placeUserShip(char board[SIZE][SIZE], int size, string name);

// PRE: boards exist.
// POST: handles user firing turn and returns true if hit.
bool userFire(char compShips[SIZE][SIZE], char userGuess[SIZE][SIZE]);

// PRE: boards exist.
// POST: computer fires at random unused spot and marks hit or miss.
void computerFire(char userShips[SIZE][SIZE], char compGuess[SIZE][SIZE]);

// PRE: board exists.
// POST: returns true if all ships (#) are destroyed.
bool fleetDestroyed(const char board[SIZE][SIZE]);

// ===================== MAIN =====================
int main() {
    srand((unsigned int) time(0));

    char userShips[SIZE][SIZE];
    char compShips[SIZE][SIZE];
    char userGuess[SIZE][SIZE];
    char compGuess[SIZE][SIZE];

    int wins = 0, losses = 0;
    char again = 'Y';

    while (again == 'Y' || again == 'y') {
        initBoard(userShips);
        initBoard(compShips);
        initBoard(userGuess);
        initBoard(compGuess);

        cout << " === Place Your Ships === ";
        placeUserShip(userShips, CARRIER, "Carrier");
        placeUserShip(userShips, BATTLESHIP, "Battleship");
        placeUserShip(userShips, CRUISER, "Cruiser");
        placeUserShip(userShips, SUBMARINE, "Submarine");
        placeUserShip(userShips, DESTROYER, "Destroyer");

        placeComputerShips(compShips);

        bool gameOver = false;
        while (!gameOver) {
            cout << "1. FIRE";
            cout << "2. View My Ships";
            cout << "3. Surrender";
            cout << "Choice: ";
            int choice;
            cin >> choice;

            if (choice == 1) {
                userFire(compShips, userGuess);
                if (fleetDestroyed(compShips)) {
                    cout << "You WIN! All enemy ships destroyed!";
                    wins++;
                    gameOver = true;
                }
                if (!gameOver) {
                    computerFire(userShips, compGuess);
                    if (fleetDestroyed(userShips)) {
                        cout << "You LOSE! Your fleet has been destroyed!";
                        losses++;
                        gameOver = true;
                    }
                }

            } else if (choice == 2) {
                printBoard(userShips);
            } else if (choice == 3) {
                cout << "You surrendered.";
                losses++;
                gameOver = true;
            } else {
                cout << "Invalid choice. Try again.";
            }
        }

        cout << "Wins: " << wins << "  Losses: " << losses;
        cout << "Play again? (Y/N): ";
        cin >> again;
    }

    return 0;
}

// ===================== FUNCTION DEFINITIONS =====================
void initBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = WATER;
        }
    }
}

void printBoard(const char board[SIZE][SIZE]) {
    cout << "   ";
    for (int i = 0; i < SIZE; i++) cout << i << " ";
    cout << " ";

    for (int y = 0; y < SIZE; y++) {
        cout << y << "  ";
        for (int x = 0; x < SIZE; x++) {
            cout << board[y][x] << " ";
        }
        cout << " ";
    }
}

bool validPlacement(char board[SIZE][SIZE], int x, int y, int size, char dir) {
    if (dir == 'H') {
        if (x + size > SIZE) return false;
        for (int i = 0; i < size; i++) if (board[y][x + i] == SHIP) return false;
    } else if (dir == 'V') {
        if (y + size > SIZE) return false;
        for (int i = 0; i < size; i++) if (board[y + i][x] == SHIP) return false;
    }
    return true;
}

void placeShip(char board[SIZE][SIZE], int x, int y, int size, char dir) {
    if (dir == 'H') {
        for (int i = 0; i < size; i++) board[y][x + i] = SHIP;
    } else {
        for (int i = 0; i < size; i++) board[y + i][x] = SHIP;
    }
}

void placeComputerShips(char board[SIZE][SIZE]) {
    int sizes[5] = {CARRIER, BATTLESHIP, CRUISER, SUBMARINE, DESTROYER};

    for (int i = 0; i < 5; i++) {
        bool placed = false;
        while (!placed) {
            int x = rand() % SIZE;
            int y = rand() % SIZE;
            char d = (rand() % 2 == 0 ? 'H' : 'V');
            if (validPlacement(board, x, y, sizes[i], d)) {
                placeShip(board, x, y, sizes[i], d);
                placed = true;
            }
        }
    }
}

void placeUserShip(char board[SIZE][SIZE], int size, string name) {
    int x, y;
    char dir;
    bool ok = false;

    while (!ok) {
        cout << "Place " << name << " (size " << size << ")";
        cout << "Enter X Y and direction (H/V): ";
        cin >> x >> y >> dir;
        dir = toupper(dir);

        if (x < 0 || x >= SIZE || y < 0 || y >= SIZE) {
            cout << "Invalid coordinates. Try again.";
        } else if (dir != 'H' && dir != 'V') {
            cout << "Invalid direction. Try again.";
        } else if (!validPlacement(board, x, y, size, dir)) {
            cout << "Ship cannot be placed here. Try again.";
        } else {
            placeShip(board, x, y, size, dir);
            ok = true;
        }
    }
}

bool userFire(char compShips[SIZE][SIZE], char userGuess[SIZE][SIZE]) {
    printBoard(userGuess);
    int x, y;
    cout << "Enter coordinates to fire (X Y): ";
    cin >> x >> y;

    while (x < 0 || x >= SIZE || y < 0 || y >= SIZE || userGuess[y][x] != WATER) {
        cout << "Invalid or used location. Try again: ";
        cin >> x >> y;
    }

    if (compShips[y][x] == SHIP) {
        cout << "HIT!";
        userGuess[y][x] = HIT;
        compShips[y][x] = HIT;
        return true;
    } else {
        cout << "MISS.";
        userGuess[y][x] = MISS;
        compShips[y][x] = MISS;
        return false;
    }
}

void computerFire(char userShips[SIZE][SIZE], char compGuess[SIZE][SIZE]) {
    int x, y;
    do {
        x = rand() % SIZE;
        y = rand() % SIZE;
    } while (compGuess[y][x] != WATER);

    cout << "Computer fires at (" << x << ", " << y << ")";

    if (userShips[y][x] == SHIP) {
        cout << " - HIT!";
        userShips[y][x] = HIT;
        compGuess[y][x] = HIT;
    } else {
        cout << " - MISS.";
        if (userShips[y][x] == WATER) userShips[y][x] = MISS;
        compGuess[y][x] = MISS;
    }
}

bool fleetDestroyed(const char board[SIZE][SIZE]) {
    for (int y = 0; y < SIZE; y++) {
        for (int x = 0; x < SIZE; x++) {
            if (board[y][x] == SHIP) return false;
        }
    }
    return true;
}
