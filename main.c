#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include "header.h"

int main()
{
        const int gridNums[3][3] = {{1,2,3}, {4,5,6}, {7,8,9}}; //Array to show the users which number to enter to choose a spot
        int row = 0;
        int col = 0;
        int i;
        bool validInput = true;
        char gridBoard[3][3] = {{'1','2','3'}, {'4','5','6'}, {'7','8','9'}};
        const char blankBoard[3] = {'-','-','-'};
        const int blankClaim[5] = {0,0,0,0,0};
        char board[3][3];       //Array to save X & O placements as the game progresses
        int player1Score = 0;   //Track player 1's wins
        char player1Token = 'O';
        int player1ClaimedSquares[5] = {0,0,0,0,0};
        int player2Score = 0;   //Track player 2's wins
        char player2Token = 'X';
        int player2ClaimedSquares[5] = {0,0,0,0,0};
        int input;      //User input
        char rematch; //Input for rematch
        int victor = 0;
        int round = 0;

        printf("-----------------------\n");
        printf("----  Tic-Tac-Toe  ----\n");
        printf("-----------------------\n\n\n");
        do{

                //Print the grid numbers before the game starts (call function)
                ////Only print once at the beginning of each game
                printBoard(gridBoard);
                printf("\n\n\n");

                //Fill board with dashes
                memcpy(gridBoard[0], blankBoard, 3);
                memcpy(gridBoard[1], blankBoard, 3);
                memcpy(gridBoard[2], blankBoard, 3);



                //Game Logic

                round = 0;
                victor = 0;

                for(i=0; i < 5; i++){

                        player1ClaimedSquares[i] = 0;
                        player2ClaimedSquares[i] = 0;

                }

                //memcpy(player1ClaimedSquares, blankClaim, 5);
                //memcpy(player2ClaimedSquares, blankClaim, 5);

                do{

                        printBoard(gridBoard);
                        printf("\n\n\n");


                        //Prompt players for spots and save

                        printf("\n---- Player 1 ----\n");
                        printf("Enter a space number to place your token: ");
                        scanf(" %d", &input);
                        validInput = true;

                        //printf("Got input: %d\n");

                        if(input > 9 || input < 1){

                                validInput = false;
                                printf("Only input values between 1 and 9!\n");

                        }


                        for(i = 0; i <= 5; i++) {

                                if (player1ClaimedSquares[i] == input || player2ClaimedSquares[i] == input){

                                        validInput = false;
                                        printf("That square is already claimed! pick another square!\n");

                                }

                        }

                        //printf("Made it to line 83");

                        while(!validInput){

                                validInput = true;

                                printf("Enter a space number to place your token: ");
                                scanf(" %d", &input);

                                if(input > 9 || input < 1){

                                        validInput = false;
                                        printf("Only input values between 1 and 9!\n");

                                }


                                for(i = 0; i <= 5; i++) {

                                        if (player1ClaimedSquares[i] == input || player2ClaimedSquares[i] == input){

                                                validInput = false;
                                                printf("That square is already claimed! pick another square!\n");

                                        }

                                }

                        }


                        col = (input - 1) % 3;
                        row = (input - 1 - col) / 3;

                        gridBoard[row][col] = player1Token;

                        printBoard(gridBoard);

                        player1ClaimedSquares[round] = input;

                        //printf("Claimed Squares: %d, %d, %d, %d, %d", player1ClaimedSquares[0], player1ClaimedSquares[1], player1ClaimedSquares[2], player1ClaimedSquares[3], player1ClaimedSquares[4]);


                        if(checkWin(player1ClaimedSquares)) {

                                victor = 1;
                                player1Score++;

                        }

                        if(victor <= 0 && round < 4) {

                        printf("\n---- Player 2 ----\n");
                        printf("Enter a space number to place your token: ");
                        scanf(" %d", &input);
                                validInput = true;

                                if(input > 9 || input < 1){

                                        validInput = false;
                                        printf("Only input values between 1 and 9!\n");

                                }

                                for(i = 0; i <= 5; i++) {

                                        if (player1ClaimedSquares[i] == input || player2ClaimedSquares[i] == input){

                                                validInput = false;
                                                printf("That square is already claimed! pick another square!\n");

                                        }

                                }

                                while(!validInput){

                                        validInput = true;

                                        printf("Enter a space number to place your token: ");
                                        scanf(" %d", &input);

                                        if(input > 9 || input < 1){

                                                validInput = false;
                                                printf("Only input values between 1 and 9!\n");

                                        }


                                        for(i = 0; i <= 5; i++) {

                                                if (player1ClaimedSquares[i] == input || player2ClaimedSquares[i] == input){

                                                        validInput = false;
                                                        printf("That square is already claimed! pick another square!\n");

                                                }

                                        }


                                }

                        col = (input - 1) % 3;
                        row = (input - 1 - col) / 3;

                        gridBoard[row][col] = player2Token;

                                printBoard(gridBoard);

                                player2ClaimedSquares[round] = input;
                                //printf("Claimed Squares: %d, %d, %d, %d, %d", player2ClaimedSquares[0], player2ClaimedSquares[1], player2ClaimedSquares[2], player2ClaimedSquares[3], player2ClaimedSquares[4]);

                                if(checkWin(player2ClaimedSquares)) {

                                        victor = 2;
                                        player2Score++;

                                }

                        }

                        round++;


                }while(victor <= 0 && round < 5);

                if(victor == 0){

                        printf("It's a draw!\n\n");

                }else{

                        printf("Victory to Player %d!\n\n", victor);

                }

                //Ask to play again
                printf("Rematch? (y/n): ");
                scanf(" %c", &rematch);

        }while(rematch == 'y' || rematch == 'Y');

        saveScore(player1Score, player2Score, "results.txt");
        printf("Thanks for playing! Results are saved in results.txt\n\n");

        return 0;
}