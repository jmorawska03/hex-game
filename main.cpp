#include <iostream>
#include "Board.hpp"
#include "GameFunctions.hpp"
#include "WinningAlgorithms.hpp"

#define BOARD_TYPE 9
#define GAME_OVER 3
#define PAWN_COLOR 4
#define MOVE_TYPE 15
#define OPPONENT_TYPE 28


int main(int argc, const char * argv[]) {
    string line;
    getline(cin, line);

    while (cin) {
        Board board = readBoardFromStdin();
        cout << '\n';
        while (getline(cin >> ws, line) && !startsWith3Dashes(line)) {
            if (line[0] == 'B')
                cout << boardSize << '\n';
            else if (line[0] == 'P')
                cout << (redCount + blueCount) << '\n';
            else if (line[0] == 'I' && line[BOARD_TYPE] == 'C') {
                int const PAWN_DIFF = redCount - blueCount;
                cout << ((PAWN_DIFF == BALANCE || PAWN_DIFF == PAWN_ADV) ? "YES" : "NO") << '\n';
            } 
            //IS_GAME_OVER
            else if (line[0] == 'I' && line[GAME_OVER] == 'G')
                isGameOver(board);
            //IS_BOARD_POSSIBLE
            else if (line[0]=='I' && line[BOARD_TYPE] == 'P')
                isBoardPossible(board);
            //CAN_RED_WIN_IN_1_MOVE_WITH_PERFECT_OPPONENT
            else if (line[0]=='C' && line[PAWN_COLOR] == 'R' && line[MOVE_TYPE] == '1' && line[OPPONENT_TYPE - 1]=='P')
                redWinBluePerfect(board, MOVE);
            //CAN_RED_WIN_IN_2_MOVES_WITH_PERFECT_OPPONENT
            else if (line[0]=='C' && line[PAWN_COLOR] == 'R' && line[MOVE_TYPE] == '2' && line[OPPONENT_TYPE] == 'P')
                redWinBluePerfect(board, MOVE + MOVE);
            //CAN_BLUE_WIN_IN_1_MOVE_WITH_PERFECT_OPPONENT
            else if (line[0]=='C' && line[PAWN_COLOR] == 'B' && line[MOVE_TYPE + 1] == '1' && line[OPPONENT_TYPE] == 'P')
                blueWinRedPerfect(board, MOVE);
            //CAN_BLUE_WIN_IN_2_MOVES_WITH_PERFECT_OPPONENT
            else if (line[0]=='C' && line[PAWN_COLOR] == 'B' && line[MOVE_TYPE + 1] == '2' && line[OPPONENT_TYPE + 1] == 'P')
                blueWinRedPerfect(board, MOVE + MOVE);
            //CAN_RED_WIN_IN_1_MOVE_WITH_NAIVE_OPPONENT
            else if (line[0]=='C' && line[PAWN_COLOR]=='R' && line[MOVE_TYPE]=='1' && line[OPPONENT_TYPE - 1]=='N')
                redWinBlueNaive(board, MOVE);
            //CAN_RED_WIN_IN_2_MOVES_WITH_NAIVE_OPPONENT
            else if (line[0]=='C' && line[PAWN_COLOR]=='R' && line[MOVE_TYPE]=='2' && line[OPPONENT_TYPE]=='N')
                redWinBlueNaive(board, MOVE + MOVE);
            //CAN_BLUE_WIN_IN_1_MOVE_WITH_NAIVE_OPPONENT
            else if (line[0]=='C' && line[PAWN_COLOR]=='B' && line[MOVE_TYPE + 1]=='1' && line[OPPONENT_TYPE]=='N')
                blueWinRedNaive(board, MOVE);
            //CAN_BLUE_WIN_IN_2_MOVES_WITH_NAIVE_OPPONENT
            else if (line[0]=='C' && line[PAWN_COLOR]=='B' && line[MOVE_TYPE + 1]=='2' && line[OPPONENT_TYPE + 1]=='N')
                blueWinRedNaive(board, MOVE + MOVE);
             
        }
    }
    return 0;
}
