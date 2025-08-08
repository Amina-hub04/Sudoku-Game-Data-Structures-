#include <iostream>
#include <stack>
using namespace std;

struct BoardState {
    int board[9][9];
};

class Sudoku {
private:
    int board[9][9]; // Fixed-size 2D array for the Sudoku board
    stack<BoardState> states; // Stack to hold previous board states for undo

    // Amina: Validation of Moves
    bool isValidMove(int row, int col, int num) {
        // Check the row and column
        for (int i = 0; i < 9; i++) {
            if (board[row][i] == num || board[i][col] == num)
                return false;
        }

        // Check the 3x3 subgrid
        int startRow = row - row % 3, startCol = col - col % 3;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[startRow + i][startCol + j] == num)
                    return false;
            }
        }
        return true;
    }

public:
    // Sidra (Team Leader): Overall Coordination and Game Logic & Flow
    Sudoku() {
        for (int i = 0; i < 9; i++) {
            for (int j = 0; j < 9; j++) {
                board[i][j] = 0; // Initialize board with zeros
            }
        }
    }

    // Anzila: Sudoku Board Module and Print Board Function
    void initializeBoard(int puzzle[9][9]) {
        for (int i = 0; i < 9; i++) {
            for (int j = 0; j < 9; j++) {
                board[i][j] = puzzle[i][j];
            }
        }
    }

    // Anzila: Print Board Function
    void printBoard() {
        cout << "\nSudoku Board:\n";
        for (int i = 0; i < 9; i++) {
            for (int j = 0; j < 9; j++) {
                if (board[i][j] == 0)
                    cout << ". ";
                else
                    cout << board[i][j] << " ";
            }
            cout << endl;
        }
    }

    // Sidra (Team Leader): Game Logic & Flow
    void placeNumber(int row, int col, int num) {
        if (row < 0 || row >= 9 || col < 0 || col >= 9) {
            cout << "Invalid cell position! Try again.\n";
            return;
        }
        if (board[row][col] != 0) {
            cout << "Cell is already filled! Choose another cell.\n";
            return;
        }
        if (isValidMove(row, col, num)) {
            BoardState state;
            // Save the current board state
            for (int i = 0; i < 9; i++) {
                for (int j = 0; j < 9; j++) {
                    state.board[i][j] = board[i][j];
                }
            }
            states.push(state);
            board[row][col] = num; // Place the number
        } else {
            cout << "Invalid move! The number conflicts with existing numbers.\n";
        }
    }

    // Abeeha: Stack Management Module and Undo Move Functionality
    void undoMove() {
        if (!states.empty()) {
            BoardState state = states.top();
            states.pop();
            // Restore the previous board state
            for (int i = 0; i < 9; i++) {
                for (int j = 0; j < 9; j++) {
                    board[i][j] = state.board[i][j];
                }
            }
            cout << "Last move undone!\n";
        } else {
            cout << "No moves to undo!\n";
        }
    }

    // Abeer: Sudoku Solver Module and Check Puzzle Solved
    bool checkPuzzleSolved() {
        for (int row = 0; row < 9; row++) {
            for (int col = 0; col < 9; col++) {
                if (board[row][col] == 0 || !isValidMove(row, col, board[row][col]))
                    return false;
            }
        }
        return true;
    }
};

int main() {
    Sudoku game;

    int puzzle[9][9] = {
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 5},
        {0, 0, 0, 0, 8, 0, 0, 7, 9}
    };

    game.initializeBoard(puzzle);
    cout << "Welcome to Sudoku Game!\n";

    while (true) {
        game.printBoard();
        cout << "\nOptions:\n";
        cout << "1. Place a number\n";
        cout << "2. Undo last move\n";
        cout << "3. Check if solved\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        int choice;
        cin >> choice;

        if (choice == 1) {
            int row, col, num;
            cout << "Enter row (0-8): ";
            cin >> row;
            cout << "Enter column (0-8): ";
            cin >> col;
            cout << "Enter number (1-9): ";
            cin >> num;
            game.placeNumber(row, col, num);
        } else if (choice == 2) {
            game.undoMove();
        } else if (choice == 3) {
            if (game.checkPuzzleSolved()) {
                cout << "Congratulations! You have solved the Sudoku puzzle!\n";
                break;
            } else {
                cout << "The puzzle is not yet solved. Keep going!\n";
            }
        } else if (choice == 4) {
            cout << "Exiting the game. Goodbye!\n";
            break;
        } else {
            cout << "Invalid choice! Try again.\n";
        }
    }

    return 0;
}

