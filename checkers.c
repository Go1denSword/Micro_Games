
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define SIZE 8
#define EMPTY '.'
#define RED 'r'
#define BLACK 'b'
#define RED_KING 'R'
#define BLACK_KING 'B'

char board[SIZE][SIZE];
char currentPlayer = RED;

/* Initialize the board */
void initializeBoard()
{
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            board[i][j] = EMPTY;

            if ((i + j) % 2 == 1)
            {
                if (i < 3)
                    board[i][j] = BLACK;

                else if (i > 4)
                    board[i][j] = RED;
            }
        }
    }
}

/* Display the board */
void displayBoard()
{
    printf("\n    0 1 2 3 4 5 6 7\n");
    printf("   -----------------\n");

    for (int i = 0; i < SIZE; i++)
    {
        printf("%d | ", i);

        for (int j = 0; j < SIZE; j++)
        {
            printf("%c ", board[i][j]);
        }

        printf("|\n");
    }

    printf("   -----------------\n");
    printf("\nRed: r / R (King)");
    printf("\nBlack: b / B (King)\n");
}

/* Check if a piece belongs to current player */
int isOwnPiece(char piece)
{
    if (currentPlayer == RED)
        return piece == RED || piece == RED_KING;

    return piece == BLACK || piece == BLACK_KING;
}

/* Check if a piece belongs to opponent */
int isOpponent(char piece)
{
    if (currentPlayer == RED)
        return piece == BLACK || piece == BLACK_KING;

    return piece == RED || piece == RED_KING;
}

/* Check if destination is inside board */
int isValidPosition(int r, int c)
{
    return r >= 0 && r < SIZE && c >= 0 && c < SIZE;
}

/* Check if piece can move in a particular direction */
int canMoveDirection(char piece, int dr)
{
    if (piece == RED)
        return dr == -1;

    if (piece == BLACK)
        return dr == 1;

    return 1; // Kings move in both directions
}

/* Check whether a move is legal */
int isValidMove(int sr, int sc, int er, int ec)
{
    if (!isValidPosition(sr, sc) ||
        !isValidPosition(er, ec))
        return 0;

    char piece = board[sr][sc];

    if (!isOwnPiece(piece) || board[er][ec] != EMPTY)
        return 0;

    int dr = er - sr;
    int dc = ec - sc;

    if (abs(dr) != abs(dc))
        return 0;

    if (!canMoveDirection(piece, dr > 0 ? 1 : -1))
        return 0;

    /* Normal movement */
    if (abs(dr) == 1)
        return 1;

    /* Capture movement */
    if (abs(dr) == 2)
    {
        int mr = (sr + er) / 2;
        int mc = (sc + ec) / 2;

        return isOpponent(board[mr][mc]);
    }

    return 0;
}

/* Promote piece to king */
void promotePiece(int r, int c)
{
    if (board[r][c] == RED && r == 0)
        board[r][c] = RED_KING;

    else if (board[r][c] == BLACK && r == 7)
        board[r][c] = BLACK_KING;
}

/* Execute a move */
int makeMove(int sr, int sc, int er, int ec)
{
    if (!isValidMove(sr, sc, er, ec))
        return 0;

    char piece = board[sr][sc];

    board[sr][sc] = EMPTY;
    board[er][ec] = piece;

    int capture = abs(er - sr) == 2;

    if (capture)
    {
        int mr = (sr + er) / 2;
        int mc = (sc + ec) / 2;

        board[mr][mc] = EMPTY;
    }

    promotePiece(er, ec);

    return capture;
}

/* Check if player has any pieces */
int hasPieces(char player)
{
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            char p = board[i][j];

            if (player == RED &&
                (p == RED || p == RED_KING))
                return 1;

            if (player == BLACK &&
                (p == BLACK || p == BLACK_KING))
                return 1;
        }
    }

    return 0;
}

/* Check if player has any legal moves */
int hasLegalMoves()
{
    for (int r = 0; r < SIZE; r++)
    {
        for (int c = 0; c < SIZE; c++)
        {
            if (!isOwnPiece(board[r][c]))
                continue;

            for (int dr = -2; dr <= 2; dr++)
            {
                for (int dc = -2; dc <= 2; dc++)
                {
                    if (abs(dr) != abs(dc) || dr == 0)
                        continue;

                    if (isValidMove(r, c, r + dr, c + dc))
                        return 1;
                }
            }
        }
    }

    return 0;
}

/* Check for another capture with the same piece */
int canCaptureAgain(int r, int c)
{
    for (int dr = -2; dr <= 2; dr += 4)
    {
        for (int dc = -2; dc <= 2; dc += 4)
        {
            if (isValidMove(r, c, r + dr, c + dc))
                return 1;
        }
    }

    return 0;
}

/* Main game */
int main()
{
    int sr, sc, er, ec;
    int capture;
    int forceCapture = 0;
    int forcedR = -1, forcedC = -1;

    initializeBoard();

    printf("========== CHECKERS GAME ==========\n");

    while (1)
    {
        displayBoard();

        if (!hasPieces(currentPlayer) || !hasLegalMoves())
        {
            printf("\nPlayer %s WINS!\n",
                   currentPlayer == RED ? "BLACK" : "RED");
            break;
        }

        printf("\n%s player's turn\n",
               currentPlayer == RED ? "RED" : "BLACK");

        if (forceCapture)
        {
            printf("You must continue capturing with (%d,%d).\n",
                   forcedR, forcedC);

            sr = forcedR;
            sc = forcedC;
        }
        else
        {
            printf("Enter source row and column: ");
            if (scanf("%d %d", &sr, &sc) != 2)
                break;
        }

        printf("Enter destination row and column: ");

        if (scanf("%d %d", &er, &ec) != 2)
            break;

        if (!isValidPosition(sr, sc) ||
            !isValidPosition(er, ec))
        {
            printf("Invalid coordinates!\n");
            continue;
        }

        if (forceCapture && (sr != forcedR || sc != forcedC))
        {
            printf("You must move the same piece!\n");
            continue;
        }

        capture = makeMove(sr, sc, er, ec);

        if (!capture && board[er][ec] != EMPTY)
        {
            printf("Invalid move!\n");
            continue;
        }

        if (capture && canCaptureAgain(er, ec))
        {
            forceCapture = 1;
            forcedR = er;
            forcedC = ec;
        }
        else
        {
            forceCapture = 0;
            forcedR = forcedC = -1;

            currentPlayer =
                (currentPlayer == RED) ? BLACK : RED;
        }
    }

    printf("\nThanks for playing!\n");

    return 0;
}
