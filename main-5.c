#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Defining structure for holding riddles
struct Riddle {
    int operand1;
    int operand2;
    char operator;
    int answer;
};

// Deciding maze sizes for the levels
#define LEVELS 3
#define ROWS 10
#define COLS 11 // Had to increase COLS SIZE by 1 because there will be a null terminator

// Defining maze boards for each individual level
char mazes[LEVELS][ROWS][COLS] = {
    {
        {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
        {'#', ' ', ' ', ' ', '#', ' ', ' ', ' ', ' ', '#'},
        {'#', ' ', '#', ' ', '#', ' ', '#', '#', ' ', '#'},
        {'#', ' ', '#', ' ', ' ', ' ', ' ', '#', ' ', '#'},
        {'#', ' ', '#', '#', '#', '#', ' ', '#', '#', '#'},
        {'#', ' ', ' ', ' ', '#', ' ', ' ', ' ', ' ', '#'},
        {'#', ' ', '#', ' ', '#', '#', ' ', '#', ' ', '#'},
        {'#', '#', '#', ' ', ' ', ' ', ' ', '#', '#', '#'},
        {'#', ' ', ' ', ' ', '#', ' ', ' ', ' ', ' ', '#'},
        {'#', '#', '#', '#', '#', '#', '#', '#', 'E', '#'}
    },
    {
        {'#', '#', '#', '#', '#', '#', '#', '#', 'E', '#'},
        {'#', ' ', ' ', '#', ' ', ' ', ' ', '#', ' ', '#'},
        {'#', ' ', ' ', '#', ' ', '#', ' ', '#', ' ', '#'},
        {'#', '#', ' ', '#', ' ', '#', ' ', '#', ' ', '#'},
        {'#', ' ', ' ', '#', ' ', '#', ' ', '#', ' ', '#'},
        {'#', ' ', '#', '#', ' ', '#', ' ', '#', ' ', '#'},
        {'#', ' ', ' ', '#', ' ', '#', ' ', '#', ' ', '#'},
        {'#', '#', ' ', '#', ' ', '#', ' ', '#', ' ', '#'},
        {'#', ' ', ' ', ' ', ' ', '#', ' ', ' ', ' ', '#'},
        {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'}
    },
    {
        {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
        {'#', ' ', '#', ' ', '#', ' ', ' ', ' ', ' ', '#'},
        {'#', ' ', ' ', ' ', '#', '#', '#', '#', ' ', '#'},
        {'#', ' ', '#', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
        {'#', ' ', '#', '#', '#', '#', ' ', '#', '#', '#'},
        {'#', ' ', ' ', ' ', '#', ' ', ' ', '#', ' ', 'E'},
        {'#', ' ', '#', '#', '#', '#', ' ', '#', ' ', '#'},
        {'#', ' ', '#', ' ', ' ', ' ', ' ', '#', ' ', '#'},
        {'#', ' ', ' ', ' ', ' ', '#', ' ', ' ', ' ', '#'},
        {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'}
    }
};

// Function to display the maze board
void displayMaze(char maze[ROWS][COLS], int playerX, int playerY) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (i == playerY && j == playerX) {
                printf("X ");
            } else {
                printf("%c ", maze[i][j]);
            }
        }
        printf("\n");
    }
}

// Function to generate random coordinates for riddles throughout the maze
void generateRandomCoordinates(int coordinates[][2], int num, char maze[ROWS][COLS]) {
    int count = 0;
    while (count < num) {
        int row = rand() % (ROWS - 2) + 1;
        int col = rand() % (COLS - 2) + 1;
        if (maze[row][col] == ' ') {
            coordinates[count][0] = row;
            coordinates[count][1] = col;
            count++;
        }
    }
}

int main() {
    int score = 0; // Initializing the player's score

    // Possible riddles to occur: 4 on each level
    struct Riddle riddles[12];

    // Generating random addition and subtraction riddles
    for (int i = 0; i < 12; i++) {
        riddles[i].operand1 = rand() % 10 + 1; // Random number between 1 and 10
        riddles[i].operand2 = rand() % 10 + 1; // Random number between 1 and 10
        if (rand() % 2 == 0) { // Randomly choosing addition or subtraction
            riddles[i].operator = '+';
            riddles[i].answer = riddles[i].operand1 + riddles[i].operand2;
        } else {
            riddles[i].operator = '-';
            riddles[i].answer = riddles[i].operand1 - riddles[i].operand2;
        }
    }

    // Printing the board for the maze + starting the game
    printf("Welcome to Escape the Maze!\n1)'X' is your player's position\n2)'R' is a riddle you must solve correctly for +10 points\n3)If you solve the riddle incorrectly you lose 10 points\n4)Please have your caps lock off\n5)'E' is the exit\nGood luck.\n\n");

    // Loop for the different levels
    for (int level = 0; level < LEVELS; level++) {
        char maze[ROWS][COLS];
        memcpy(maze, mazes[level], sizeof(maze[0][0]) * ROWS * COLS);

        int playerX = 1, playerY = 1; // The initial position of the player

        // Placing riddles randomly in the maze: not on the walls, but only 4 on each level
        int riddleCoordinates[4][2];
        generateRandomCoordinates(riddleCoordinates, 4, maze);
        for (int i = 0; i < 4; i++) {
            maze[riddleCoordinates[i][0]][riddleCoordinates[i][1]] = 'R';
        }

        // Setting the exit for the player
        while (maze[playerY][playerX] != 'E') {
            displayMaze(maze, playerX, playerY);

            // Prompting the player to move
            char move;
            printf("\nPlease enter your move (w/a/s/d): ");
            scanf(" %c", &move);
            // Function to move the player. Note: WASD keys must be lowercase
            switch(move) {
                case 'w':
                    if (maze[playerY - 1][playerX] != '#')
                        playerY--;
                    break;
                case 'a':
                    if (maze[playerY][playerX - 1] != '#')
                        playerX--;
                    break;
                case 's':
                    if (maze[playerY + 1][playerX] != '#')
                        playerY++;
                    break;
                case 'd':
                    if (maze[playerY][playerX + 1] != '#')
                        playerX++;
                    break;
                default:
                    printf("Invalid move. Try again.\n");
            }

            // Checking if player lands on a riddle
            if (maze[playerY][playerX] == 'R') {
                // Displaying the riddle
                printf("\nSolve this riddle to move further.\n");
                int riddleIndex = rand() % (sizeof(riddles) / sizeof(riddles[0]));
                printf("%d %c %d = ?\n", riddles[riddleIndex].operand1, riddles[riddleIndex].operator, riddles[riddleIndex].operand2);

                // Asking for the player's answer
                int answer;
                printf("\nWhat is the answer? ");
                scanf("%d", &answer);

                // Checking if riddle answer is correct
                if (answer == riddles[riddleIndex].answer) {
                    printf("\nCorrect answer! You can move on.\n");
                    maze[playerY][playerX] = ' '; // Removing the riddle from the maze board once answered
                    score += 10; // Increasing the score by 10 for answering correctly
                    printf("Your current score: %d\n", score);
                } else {
                    printf("\nWrong answer! You lost 10 points.\n");
                    maze[playerY][playerX] = ' '; // Removing the riddle from the maze board once answered
                    score -= 10; // Decreasing the score by 10 for answering incorrectly
                    printf("Your current score: %d\n", score);
                }
            }
        }
        printf("\n\nCongratulations! You have reached the end of level %d.\n", level + 1); // Changing the level once completed
        if (level < LEVELS - 1) {
            printf("Welcome to the next level...\n\n");
        }
    }
    printf("Congratulations! You have completed all levels.\n"); // Prompt for completing all three levels
    printf("Your final score: %d\n", score); // Displaying the final score for the player
    return 0;
}


// https://lazyfoo.net/tutorials/SDL/04_key_presses/index.php
// https://forum.processing.org/one/topic/objet-movement-with-wasd-and-arrow-keys.html

