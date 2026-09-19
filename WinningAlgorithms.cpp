#include "WinningAlgorithms.hpp"

int max(int a, int b) {
    return (a > b) ? a : b;
}


int min(int a, int b) {
    return (a < b) ? a : b;
}


int evaluateMaxMove(const Board& board, int winnerCheckLevel, int level, unsigned char maximizingPlayer, unsigned char player, int alpha, int beta) {
    int maxEvaluation = INIT_MAX_EVAL;
    Board newBoard = board;
    for (int r = 0; r < boardSize; ++r) {
        for (int c = 0; c < boardSize; ++c) {
            if (board.get(r, c) == EMPTY)  {
                newBoard.set(r, c, player);
                int const EVALUATION = minMaxPerfect(newBoard, winnerCheckLevel, level + 1, maximizingPlayer, (player == RED) ? BLUE : RED, alpha, beta);
                newBoard.set(r, c, EMPTY);
                maxEvaluation = max(maxEvaluation, EVALUATION);
                alpha = max(alpha, maxEvaluation);
                if (beta <= alpha)
                    return maxEvaluation;
            }
        }
    }
    return maxEvaluation;
}


int evaluateMinMove(const Board& board, int winnerCheckLevel, int level, unsigned char maximizingPlayer, unsigned char player, int alpha, int beta) {
    int minEvaluation = INIT_MIN_EVAL;
    Board newBoard = board;
    for (int r = 0; r < boardSize; ++r) {
        for (int c = 0; c < boardSize; ++c) {
            if (board.get(r, c) == EMPTY)  {
                newBoard.set(r, c, player);
                int const EVALUATION = minMaxPerfect(newBoard, winnerCheckLevel, level + 1, maximizingPlayer, (player == RED) ? BLUE : RED, alpha, beta);
                newBoard.set(r, c, EMPTY);
                minEvaluation = min(minEvaluation, EVALUATION);
                beta = min(beta, minEvaluation);
                if (beta <= alpha)
                    return minEvaluation;
            }
        }
    }
    return minEvaluation;
}

int minMaxPerfect(Board const& board, int winnerCheckLevel, int level, unsigned char maximizingPlayer, unsigned char player, int alpha, int beta) {
    if (level == winnerCheckLevel) {
        if (maximizingPlayer == RED) {
            if (redConnected(board))
                return ACTIVE_PLAYER_WINS;
            else if (blueConnected(board))
                return OPPONENT_WINS;
            else
                return TIE;
        } 
        else if (maximizingPlayer == BLUE) {
            if (blueConnected(board))
                return ACTIVE_PLAYER_WINS;
            else if (redConnected(board))
                return OPPONENT_WINS;
            else
                return TIE;
        }
    }
    if (redConnected(board) || blueConnected(board))
        return OPPONENT_WINS;
    if (player == maximizingPlayer)
        return evaluateMaxMove(board, winnerCheckLevel, level, maximizingPlayer, player, alpha, beta);
    else
        return evaluateMinMove(board, winnerCheckLevel, level, maximizingPlayer, player, alpha, beta);
}


void redWinBluePerfect(Board const& board, int moves) {
    int const PAWN_DIFF = redCount - blueCount;
    if (PAWN_DIFF != BALANCE && PAWN_DIFF != PAWN_ADV) {
        cout << "NO\n";
        return;
    }
    
    int winnerCheckLevel = 0;
    if (moves == MOVE && PAWN_DIFF == BALANCE)
        winnerCheckLevel = LEVEL_1;
    else if (moves == MOVE && PAWN_DIFF == PAWN_ADV)
        winnerCheckLevel = LEVEL_2;
    else if (moves == (MOVE + MOVE) && PAWN_DIFF == BALANCE)
        winnerCheckLevel = LEVEL_3;
    else if (moves == (MOVE + MOVE) && PAWN_DIFF == PAWN_ADV)
        winnerCheckLevel = LEVEL_4;
    
    if (ACTIVE_PLAYER_WINS == minMaxPerfect(board, winnerCheckLevel, 0, RED, (PAWN_DIFF==BALANCE) ? RED : BLUE, INIT_MAX_EVAL, INIT_MIN_EVAL))
        cout << "YES\n";
    else
        cout << "NO\n";
}


void blueWinRedPerfect(Board const& board,  int moves) {
    int const PAWN_DIFF = redCount - blueCount;
    if (PAWN_DIFF != BALANCE && PAWN_DIFF != PAWN_ADV) {
        cout << "NO\n";
        return;
    }

    int winnerCheckLevel = 0;
    if (moves == MOVE && PAWN_DIFF == BALANCE)
        winnerCheckLevel = LEVEL_2;
    else if (moves == MOVE && PAWN_DIFF == PAWN_ADV)
        winnerCheckLevel = LEVEL_1;
    else if (moves == (MOVE + MOVE) && PAWN_DIFF == BALANCE)
        winnerCheckLevel = LEVEL_4;
    else if (moves == (MOVE + MOVE) && PAWN_DIFF == PAWN_ADV)
        winnerCheckLevel = LEVEL_3;

    if (ACTIVE_PLAYER_WINS == minMaxPerfect(board, winnerCheckLevel, 0, BLUE, (PAWN_DIFF == BALANCE) ? RED : BLUE, INIT_MAX_EVAL, INIT_MIN_EVAL))
        cout << "YES\n";
    else
        cout << "NO\n";
}


void redWinBlueNaive(Board board,  int moves) {
    int const PAWN_DIFF = redCount-blueCount;
    if (redConnected(board) || blueConnected(board) || (PAWN_DIFF != BALANCE && PAWN_DIFF != PAWN_ADV)) {
        cout << "NO\n";
        return;
    }
    int emptyCells=0, requiredCells=0;
    if (moves == MOVE && PAWN_DIFF == BALANCE)
        requiredCells = EMPTY_CELLS_1;
    else if (moves == MOVE && PAWN_DIFF == PAWN_ADV)
        requiredCells = EMPTY_CELLS_2;
    else if (moves == (MOVE + MOVE) && PAWN_DIFF == BALANCE)
        requiredCells = EMPTY_CELLS_3;
    else if (moves == (MOVE + MOVE) && PAWN_DIFF == PAWN_ADV)
        requiredCells = EMPTY_CELLS_4;
    
    for (int r=0; r<boardSize; ++r)
    for (int c=0; c<boardSize; ++c)
        if (board.get(r, c) == EMPTY)
            ++emptyCells;
    if (emptyCells < requiredCells) {
        cout << "NO\n";
        return;
    }

    if (moves == MOVE) {
        for (int r=0; r<boardSize; ++r)
        for (int c=0; c<boardSize; ++c)
            if (board.get(r, c) == EMPTY) {
                board.set(r, c, RED);
                if (redConnected(board)) {
                    cout << "YES\n";
                    return;
                }
                board.set(r, c, EMPTY);
            }
    } 
    else if (moves == (MOVE + MOVE)) {
        for (int r1=0; r1<boardSize; ++r1)
        for (int c1=0; c1<boardSize; ++c1) {
            if (board.get(r1, c1) != EMPTY)
                continue;
            board.set(r1, c1, RED);
            if (redConnected(board)) {
                 board.set(r1, c1, EMPTY);
                 continue;
            }
            for (int r2=0; r2<boardSize; ++r2)
            for (int c2=0; c2<boardSize; ++c2) {
                if ((r1==r2 && c1==c2)  ||  board.get(r2, c2) != EMPTY)
                    continue;
                board.set(r2, c2, RED);
                if (redConnected(board)) {
                    cout << "YES\n";
                    return;
                }
                board.set(r2, c2, EMPTY);
            }
            board.set(r1, c1, EMPTY);
        }
    }
    cout << "NO\n";
}


void blueWinRedNaive(Board board,  int moves) {
    int const PAWN_DIFF = redCount-blueCount;
    if (redConnected(board) || blueConnected(board) || (PAWN_DIFF != BALANCE && PAWN_DIFF != PAWN_ADV)) {
        cout << "NO\n";
        return;
    }
    int emptyCells=0, requiredCells=0;
    if (moves == MOVE && PAWN_DIFF == BALANCE)
        requiredCells = EMPTY_CELLS_2;
    else if (moves == MOVE && PAWN_DIFF == PAWN_ADV)
        requiredCells = EMPTY_CELLS_1;
    else if (moves == (MOVE + MOVE) && PAWN_DIFF == BALANCE)
        requiredCells = EMPTY_CELLS_4;
    else if (moves == (MOVE + MOVE) && PAWN_DIFF == PAWN_ADV)
        requiredCells = EMPTY_CELLS_3;
    for (int r=0; r<boardSize; ++r)
    for (int c=0; c<boardSize; ++c)
        if (board.get(r, c) == EMPTY)
            ++emptyCells;
    if (emptyCells < requiredCells) {
        cout << "NO\n";
        return;
    }

    if (moves == MOVE) {
        for (int r=0; r<boardSize; ++r)
        for (int c=0; c<boardSize; ++c)
            if (board.get(r, c) == EMPTY) {
                board.set(r, c, BLUE);
                if (blueConnected(board)) {
                    cout << "YES\n";
                    return;
                }
                board.set(r, c, EMPTY);
            }
    } else if (moves == (MOVE + MOVE)) {
        for (int r1=0; r1<boardSize; ++r1)
        for (int c1=0; c1<boardSize; ++c1) {
            if (board.get(r1, c1) != EMPTY)
                continue;
            board.set(r1, c1, BLUE);
            if (blueConnected(board)) {
                board.set(r1, c1, EMPTY);
                continue;
            }
            for (int r2=0; r2<boardSize; ++r2)
            for (int c2=0; c2<boardSize; ++c2) {
                if ((r1==r2 && c1==c2)  ||  board.get(r2, c2) != EMPTY)
                    continue;
                board.set(r2, c2, BLUE);
                if (blueConnected(board)) {
                    cout << "YES\n";
                    return;
                }
                board.set(r2, c2, EMPTY);
            }
            board.set(r1, c1, EMPTY);
        }
    }
    cout << "NO\n";
}
