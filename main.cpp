#include <iostream>
#include <vector>
#include <limits>
#include <algorithm>

using namespace std;

const int HUMAN = 'X';
const int AI = 'O';
const int EMPTY = ' ';

// 勝敗判定
int evaluate(const vector<char>& board) {
    const int lines[8][3] = {
        {0, 1, 2},
        {3, 4, 5},
        {6, 7, 8},
        {0, 3, 6},
        {1, 4, 7},
        {2, 5, 8},
        {0, 4, 8},
        {2, 4, 6}
    };

    for (const auto& line : lines) {
        if (board[line[0]] != EMPTY &&
            board[line[0]] == board[line[1]] &&
            board[line[1]] == board[line[2]]) {

            if (board[line[0]] == AI)
                return 10;

            return -10;
        }
    }

    return 0;
}

// 空きマスがあるか
bool movesLeft(const vector<char>& board) {
    for (char cell : board) {
        if (cell == EMPTY)
            return true;
    }

    return false;
}

// ミニマックス
int minimax(vector<char>& board, int depth, bool maximizing) {
    int score = evaluate(board);

    // AIの勝利
    if (score == 10)
        return score - depth;

    // 人間の勝利
    if (score == -10)
        return score + depth;

    // 引き分け
    if (!movesLeft(board))
        return 0;

    if (maximizing) {
        int best = numeric_limits<int>::min();

        for (int i = 0; i < 9; ++i) {
            if (board[i] == EMPTY) {
                board[i] = AI;

                best = max(
                    best,
                    minimax(board, depth + 1, false)
                );

                board[i] = EMPTY;
            }
        }

        return best;
    }

    else {
        int best = numeric_limits<int>::max();

        for (int i = 0; i < 9; ++i) {
            if (board[i] == EMPTY) {
                board[i] = HUMAN;

                best = min(
                    best,
                    minimax(board, depth + 1, true)
                );

                board[i] = EMPTY;
            }
        }

        return best;
    }
}

// 最善手を探す
int findBestMove(vector<char>& board) {
    int bestValue = numeric_limits<int>::min();
    int bestMove = -1;

    for (int i = 0; i < 9; ++i) {
        if (board[i] == EMPTY) {
            board[i] = AI;

            int moveValue = minimax(board, 0, false);

            board[i] = EMPTY;

            if (moveValue > bestValue) {
                bestValue = moveValue;
                bestMove = i;
            }
        }
    }

    return bestMove;
}

// 盤面表示
void printBoard(const vector<char>& board) {
    cout << '\n';

    for (int i = 0; i < 9; ++i) {
        cout << ' ' << board[i] << ' ';

        if (i % 3 != 2)
            cout << '|';

        if (i % 3 == 2 && i != 8)
            cout << "\n---+---+---\n";
    }

    cout << "\n\n";
}

int main() {
    vector<char> board(9, EMPTY);

    cout << "Tic-Tac-Toe\n";
    cout << "You are X. AI is O.\n";

    while (true) {
        printBoard(board);

        // 人間の手
        int move;

        cout << "Your move (1-9): ";
        cin >> move;

        --move;

        if (move < 0 || move >= 9 || board[move] != EMPTY) {
            cout << "Invalid move.\n";
            continue;
        }

        board[move] = HUMAN;

        if (evaluate(board) == -10) {
            printBoard(board);
            cout << "You win!\n";
            break;
        }

        if (!movesLeft(board)) {
            printBoard(board);
            cout << "Draw!\n";
            break;
        }

        // AIの手
        int aiMove = findBestMove(board);
        board[aiMove] = AI;

        cout << "AI chooses: " << aiMove + 1 << '\n';

        if (evaluate(board) == 10) {
            printBoard(board);
            cout << "AI wins!\n";
            break;
        }

        if (!movesLeft(board)) {
            printBoard(board);
            cout << "Draw!\n";
            break;
        }
    }

    return 0;
}

