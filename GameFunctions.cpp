#include "GameFunctions.hpp"

int boardSize;
int redCount;
int blueCount;
const int NEIGHBOURS[NEIGHBORS_NUM][SPACE] = {{0,-1}, {0,1}, {-1,0}, {1,0}, {-1,-1}, {1,1}};


bool startsWith3Dashes(string const& str) {
    return (str[0] == '-' && str[1] == '-' && str[2] == '-' );
}


Board readBoardFromStdin() {
    boardSize = redCount = blueCount = 0;
    Board board (SPACE);
    int rowOffset=0;

    for (string line;  getline(cin>>std::ws, line) && !startsWith3Dashes(line);) {
        if (rowOffset == 0) {
            int row=boardSize, col=0;
            for (char c : line)
                if (c == '>') {
                    --row;
                    ++col;
                }
                else if (c == 'r') {
                    ++redCount;
                    board.set(row, col, RED);
                }
                else if (c == 'b') {
                    ++blueCount;
                    board.set(row, col, BLUE);
                }
            
            if ('<' == line[0])
                rowOffset = 1;
            ++boardSize;
        }
        else {
            int row=boardSize-1;
            int col=rowOffset;

            for (char c : line)
                if (c == '>') {
                    --row;
                    ++col;
                }
                else if (c == 'r') {
                    ++redCount;
                    board.set(row, col, RED);
                }
                else if (c == 'b') {
                    ++blueCount;
                    board.set(row, col, BLUE);
                }
            ++rowOffset;
        }
    }
    return board;
}


bool redConnected(const Board& board) {
    bool visited[SPACE][SPACE] = {false};
    int queue[SPACE * SPACE];
    int front = 0, rear = 0;

    for (int r = 0; r < boardSize; ++r) {
        if (board.get(r, 0) == RED) {
            visited[r][0] = true;
            queue[rear++] = r;
            queue[rear++] = 0;
        }
    }

    while (front < rear) {
        int row = queue[front++];
        int col = queue[front++];
        if (col == boardSize - 1)
            return true;
        for (int i = 0; i < NEIGHBORS_NUM; ++i) {
            int newRow = row + NEIGHBOURS[i][0];
            int newCol = col + NEIGHBOURS[i][1];
            if (newRow >= 0 && newRow < boardSize && newCol >= 0 && newCol < boardSize && !visited[newRow][newCol] && board.get(newRow, newCol) == RED) {
                visited[newRow][newCol] = true;
                queue[rear++] = newRow;
                queue[rear++] = newCol;
            }
        }
    }
    return false;
}


bool blueConnected(const Board& board) {
    bool visited[SPACE][SPACE] = {false};
    int queue[SPACE * SPACE];
    int front = 0, rear = 0;

    for (int c = 0; c < boardSize; ++c) {
        if (board.get(0, c) == BLUE) {
            visited[0][c] = true;
            queue[rear++] = 0;
            queue[rear++] = c;
        }
    }

    while (front < rear) {
        int row = queue[front++];
        int col = queue[front++];
        if (row == boardSize - 1)
            return true;
        for (int i = 0; i < NEIGHBORS_NUM; ++i) {
            int newRow = row + NEIGHBOURS[i][0];
            int newCol = col + NEIGHBOURS[i][1];
            if (newRow >= 0 && newRow < boardSize && newCol >= 0 && newCol < boardSize && !visited[newRow][newCol] && board.get(newRow, newCol) == BLUE) {
                visited[newRow][newCol] = true;
                queue[rear++] = newRow;
                queue[rear++] = newCol;
            }
        }
    }
    return false;
}


void isGameOver(Board const& board) {
    int const DIFF = redCount-blueCount;
    if (DIFF != BALANCE && DIFF != PAWN_ADV) {
        cout << "NO\n";
        return;
    }
    if (redConnected(board)) {
        cout << "YES RED\n";
        return;
    }
    if (blueConnected(board)) {
        cout << "YES BLUE\n";
        return;
    }
    cout << "NO\n";
}


void isBoardPossible(Board& board) {
    int const PAWN_DIFF = redCount-blueCount;
    bool red = redConnected(board);
    bool blue = blueConnected(board);

    if (!red && !blue)
        cout << ((PAWN_DIFF == BALANCE || PAWN_DIFF == PAWN_ADV) ? "YES\n" : "NO\n");
    else if (red) {
        if (PAWN_DIFF != PAWN_ADV) {
            cout << "NO\n";
            return;
        }

        for (int r=0; r<boardSize; ++r)
        for (int c=0; c<boardSize; ++c) {
            if (board.get(r, c) != RED)
                continue;
            board.set(r, c, EMPTY);
            bool const POSSIBLE = !redConnected(board);
            board.set(r, c, RED);
            if (POSSIBLE) {
                cout << "YES\n";
                return;
            }
        }
        cout << "NO\n";
    } else  {
        if (PAWN_DIFF != BALANCE) {
            cout << "NO\n";
            return;
        }
        for (int r=0; r<boardSize; ++r)
        for (int c=0; c<boardSize; ++c) {
            if (board.get(r, c) != BLUE)
                continue;
            board.set(r, c, EMPTY);
            bool const POSSIBLE = !blueConnected(board);
            board.set(r, c, BLUE);
            if (POSSIBLE) {
                cout << "YES\n";
                return;
            }
        }
        cout << "NO\n";
    }
}

