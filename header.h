#ifndef TIC_TAC_TOE
#define TIC_TAC_TOE

#include <stdbool.h>

bool checkWin(int claimedSquares[5]);

void printBoard(char gridBoard[3][3]);

void saveScore(int player1Score, int player2Score, char filename[]);

#endif