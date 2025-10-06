#ifndef CHESS_H
#define CHESS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BOARD_SIZE 8
#define EMPTY 0

// Códigos de cores (para terminal que suporta cores)
#define RED "\033[1;31m"
#define BLUE "\033[1;34m"
#define WHITE "\033[1;37m"
#define BLACK "\033[1;30m"
#define RESET "\033[0m"

// Tipos de peças
typedef enum {
    KING = 1,
    QUEEN,
    ROOK,
    BISHOP,
    KNIGHT,
    PAWN
} PieceType;

// Cores das peças
typedef enum {
    NONE = 0,
    PLAYER_RED,
    PLAYER_BLUE
} PlayerColor;

// Estrutura da peça
typedef struct {
    PieceType type;
    PlayerColor color;
    int hasMoved; // Para roque e movimento inicial do peão
} Piece;

// Estrutura do tabuleiro
typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
    PlayerColor currentPlayer;
    int gameOver;
    int check;
} ChessBoard;

// Estrutura para movimento
typedef struct {
    int fromRow;
    int fromCol;
    int toRow;
    int toCol;
} Move;

// Funções principais
void initializeBoard(ChessBoard *chess);
void printBoard(const ChessBoard *chess);
int isValidMove(ChessBoard *chess, int fromRow, int fromCol, int toRow, int toCol);
int makeMove(ChessBoard *chess, int fromRow, int fromCol, int toRow, int toCol);
int isCheck(ChessBoard *chess, PlayerColor color);
int isCheckmate(ChessBoard *chess, PlayerColor color);
void getPlayerInput(int *fromRow, int *fromCol, int *toRow, int *toCol);
char* getPieceSymbol(Piece piece);

// Funções de validação de movimento
int isValidPawnMove(ChessBoard *chess, int fromRow, int fromCol, int toRow, int toCol);
int isValidRookMove(ChessBoard *chess, int fromRow, int fromCol, int toRow, int toCol);
int isValidKnightMove(int fromRow, int fromCol, int toRow, int toCol);
int isValidBishopMove(ChessBoard *chess, int fromRow, int fromCol, int toRow, int toCol);
int isValidQueenMove(ChessBoard *chess, int fromRow, int fromCol, int toRow, int toCol);
int isValidKingMove(ChessBoard *chess, int fromRow, int fromCol, int toRow, int toCol);

#endif