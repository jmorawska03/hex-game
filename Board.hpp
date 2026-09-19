
#ifndef Board_hpp
#define Board_hpp

#include <stdio.h>
#define DIMENSIONS 11
#define EMPTY 0
#define RED 1
#define BLUE 2

class Board {
private:
    unsigned char cells[DIMENSIONS][DIMENSIONS];
public:
    Board(int size);
    unsigned char get(int row, int column) const;
    void set(int row, int column, unsigned char symbol);
};

#endif
