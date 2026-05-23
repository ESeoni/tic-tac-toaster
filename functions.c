#include <stdio.h>
#include <stdbool.h>
#include "header.h"


//claimedSquares array should use a value less than or equal to 0 for squares with unused moves.
bool checkWin(int claimedSquares[5]){

        /*Win condition is checked using prime factors. Each square on the board is assigned a unique
          prime number greater than 2. Winning combinations are calculated by multiplying the prime numbers
          assigned to each square in a winning set of 3 squares together. Function takes an array of size 5
          containing claimed squares numbered 1 - 9. All combinations of this array are multiplied
          and checked, their prime numbers grabbed and multiplied, and the result checked against the array
          of known winning values.
        */

        const int winArray[8] = {105, 627, 1131, 1495, 1729, 2431, 3451, 12673};
        const int primes[10] = {0, 3, 5, 7, 11, 13, 17, 19, 23, 29};
        bool win = false;
        bool searching = false;
        int primeMultiple = 0;
        int j = 0;
        int jSquare = 0;
        int jPrime = 0;
        int k = 0;
        int kSquare = 0;
        int kPrime = 0;
        int q = 0;
        int qSquare = 0;
        int qPrime = 0;
        int high = 0;
        int low = 7;
        int mid =4;

        //Fill combinations

        //printf("Started checkWin\n");

        for(j = 0; j <= 2; j++) {

                //printf("j: %d\n", j);

                jSquare = claimedSquares[j];
                jPrime = primes[jSquare];

                //printf("jPrime: %d\n", jPrime);
                //printf("jSquare: %d\n", jSquare);

                for(k = j + 1; k <= 3; k++) {

                        //printf("k: %d\n", j);

                        kSquare = claimedSquares[k];
                        kPrime = primes[kSquare];

                        //printf("kPrime: %d\n", kPrime);
                        //printf("kSquare: %d\n", kSquare);


                        for(q = k + 1; q <= 4; q++) {

                                //printf("q: %d\n", q);

                                qSquare = claimedSquares[q];
                                qPrime = primes[qSquare];

                                //printf("qPrime: %d\n", qPrime);
                                //printf("qSquare: %d\n", qSquare);

                                primeMultiple = jPrime * kPrime * qPrime;
                                //printf("Got prime multiple %d\n\n", primeMultiple);

                                /*Values less than or equal to 0 are used for untaken moves.
                                  primeMultiple will be negative or zero and the next iteration of the loop
                  should be checked.
                                */
                                if (primeMultiple <= 0){

                                        continue;

                                }

                                high = 7;
                                low = 0;

                                searching = true;

                                while(high >= low){

                                        mid = (high + low + 1) / 2;

                                        if(winArray[mid] == primeMultiple) {

                                                //A match was found for the prime factors. A win condition was satisfied.
                                                win = true;
                                                return win;

                                        }else if (winArray[mid] > primeMultiple){

                                                high = mid - 1;

                                        }else if (winArray[mid] < primeMultiple) {

                                                low = mid + 1;

                                        }

                                }


                        }

                }

        }

        //No match was found. The win condition has not been met.
        return win;

}

void printBoard(char gridBoard[3][3]){

        printf("\n\n   |   |\n");
        printf(" %c | %c | %c\n", gridBoard[0][0], gridBoard[0][1], gridBoard[0][2]);
        printf("   |   |\n");
        printf("------------\n");
        printf("   |   |\n");
        printf(" %c | %c | %c\n", gridBoard[1][0], gridBoard[1][1], gridBoard[1][2]);
        printf("   |   |\n");
        printf("------------\n");
        printf("   |   |\n");
        printf(" %c | %c | %c\n", gridBoard[2][0], gridBoard[2][1], gridBoard[2][2]);
        printf("   |   |\n\n\n");

        return;
}

void saveScore(int player1Score, int player2Score, char filename[]){

        FILE *fp;
        fp = fopen(filename, "w");
        fprintf(fp, "Player 1 Score: %d\nPlayer 2 Score: %d\n", player1Score, player2Score);

        return;

}