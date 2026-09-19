#include "Board.hpp"

Board::Board(int size) {
       for (int i = 0; i < size; ++i) {
           for (int j = 0; j < size; ++j)
            cells[i][j] = EMPTY;
       }
}

unsigned char Board::get(int row, int column) const {
    return cells[row][column];
}

void Board::set(int row, int column, unsigned char symbol) {
        cells[row][column] = symbol;
}

