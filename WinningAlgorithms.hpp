#ifndef WinningAlgorithms_hpp
#define WinningAlgorithms_hpp

#include <stdio.h>
#include "Board.hpp"
#include "GameFunctions.hpp"
#define ACTIVE_PLAYER_WINS 1
#define TIE 0
#define OPPONENT_WINS -1
#define INIT_MAX_EVAL -2
#define INIT_MIN_EVAL 2
#define MOVE 1
#define LEVEL_1 1
#define LEVEL_2 2
#define LEVEL_3 3
#define LEVEL_4 4
#define EMPTY_CELLS_1 1
#define EMPTY_CELLS_2 2
#define EMPTY_CELLS_3 3
#define EMPTY_CELLS_4 4

int max(int a, int b);
int min(int a, int b);
int evaluateMaxMove(const Board& board, int winnerCheckLevel, int level, unsigned char maximizingPlayer, unsigned char player, int alpha, int beta);
int evaluateMinMove(const Board& board, int winnerCheckLevel, int level, unsigned char maximizingPlayer, unsigned char player, int alpha, int beta);
int minMaxPerfect(Board const& board, int winnerCheckLevel, int level, unsigned char maximizingPlayer, unsigned char player, int alpha, int beta);
void redWinBluePerfect(Board const& board, int moves);
void blueWinRedPerfect(Board const& board,  int moves);
void redWinBlueNaive(Board board,  int moves);
void blueWinRedNaive(Board board,  int moves);

#endif /* WinningAlgorithms_hpp */
