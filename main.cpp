#include <iostream>
#include <cmath>
#include <limits>
#include "Random.h"


constexpr double PI = 3.141592653589793;
constexpr int WORLD_MIN = -10;
constexpr int WORLD_MAX = 10;
constexpr int START_ENERGY = 20;
constexpr double SIGMA = 2.0;

struct GameState {
    int playerPosition;
    int energy;
    int finalPosition;
};

void displayPosition(int pos) {
    //display position on terminal
    std::string post;
    post.reserve(WORLD_MAX - WORLD_MIN + 3);
    for (int i = WORLD_MIN - 1; i <= WORLD_MAX + 1; ++i) {
        if (i == pos) {
            post.push_back('P');
        } else if (i == WORLD_MIN - 1 || i == WORLD_MAX + 1) {
            post.push_back('X');
        }
        else {
            post.push_back('.');
        }
    }
    std::cout << post << std::endl;
}

void clearInputLine() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

bool readMoveChar(char& response) {
    if (std::cin >> response) {
        return true;
    }
    clearInputLine();
    return false;
}

int checked(int curr_pos, int min, int max) {
    int move = Random::get(min, max);
    while (WORLD_MIN > (curr_pos + move) || (curr_pos + move) > WORLD_MAX) {
        move = Random::get(min, max);
    }
    return move;
}
int getMove(int pos) {
    char response{};
    do {
        std::cout << "Enter your move (L, R, S): ";
        if (!readMoveChar(response)) {
            std::cout << "Invalid input, try again" << std::endl;
            continue;
        }
        switch (response) {
            case 'L':
            case 'l':
                if (pos == WORLD_MIN) {
                    std::cout << "You are at the leftmost position, cannot move left" << std::endl;
                    continue;
                }
                return checked(pos, -4, -1);
            case 'R':
            case 'r':
                if (pos == WORLD_MAX) {
                    std::cout << "You are at the rightmost position, cannot move right" << std::endl;
                    continue;
                }
                return checked(pos, 1, 4);
            case 'S':
            case 's':
                return 0; 
        default:
            std::cout << "Invalid input, try again" << std::endl;
            continue;
        }
    } while (true);
}

double gaussianPDF(int x, int mu) {
    return (1 / (SIGMA * sqrt(2 * PI))) * exp(-0.5 * pow((x - mu) / SIGMA, 2));
}

void playGame() {
    //1.) Intalize exit position and player position (at middle)
    GameState gameState{0, START_ENERGY, Random::get(WORLD_MIN, WORLD_MAX)};

    while (gameState.finalPosition == gameState.playerPosition) {
        gameState.finalPosition = Random::get(WORLD_MIN, WORLD_MAX);
    }
    int move{};
    while (gameState.playerPosition != gameState.finalPosition && gameState.energy > 0) {
        //2.) Ask user for moves "L", "R", "S"
        std::cout << "-----------------------" << std::endl;
        std::cout << "You are currently at position: " << gameState.playerPosition << std::endl;
        displayPosition(gameState.playerPosition);
        move = getMove(gameState.playerPosition);

        //3.) update the game state 
        gameState.playerPosition += move;
        gameState.energy -= 1;
        std::cout << "You moved " << move << " steps, with " << gameState.energy << " energy remaining" << std::endl;
        std::cout << "Radar reading: " << gaussianPDF(gameState.playerPosition, gameState.finalPosition) * 100 << std::endl;
    }
    if (gameState.playerPosition == gameState.finalPosition) {
        std::cout << "You reached the exit position! You win!" << std::endl;
    } else {
        std::cout << "You ran out of energy! You lose!" << std::endl;
    }
}

// main game loop
int main() {
    playGame();
    return 0;
}
