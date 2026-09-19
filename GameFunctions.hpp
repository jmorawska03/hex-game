#ifndef GameFunctions_hpp
#define GameFunctions_hpp

#include <iostream>
#include <string>
#include "Board.hpp"
#define NEIGHBORS_NUM 6
#define SPACE 2
#define BALANCE 0
#define PAWN_ADV 1

using namespace std;
extern int boardSize;
extern int redCount;
extern int blueCount;

bool startsWith3Dashes(const string& str);
Board readBoardFromStdin();
bool redConnected(const Board& board);
bool blueConnected(const Board& board);
void isGameOver(const Board& board);
void isBoardPossible(Board& board);

#endif
