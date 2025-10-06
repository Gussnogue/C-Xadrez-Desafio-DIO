#include "chess.h"

// Inicializa o tabuleiro com as peças na posição inicial
void initializeBoard(ChessBoard *chess) {
    // Inicializa todas as posições como vazias
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            chess->board[i][j].type = EMPTY;
            chess->board[i][j].color = NONE;
            chess->board[i][j].hasMoved = 0;
        }
    }

    // Peças vermelhas (jogador) - parte inferior
    // Peões
    for (int i = 0; i < BOARD_SIZE; i++) {
        chess->board[1][i].type = PAWN;
        chess->board[1][i].color = PLAYER_RED;
    }
    
    // Torres
    chess->board[0][0].type = ROOK;
    chess->board[0][0].color = PLAYER_RED;
    chess->board[0][7].type = ROOK;
    chess->board[0][7].color = PLAYER_RED;
    
    // Cavalos
    chess->board[0][1].type = KNIGHT;
    chess->board[0][1].color = PLAYER_RED;
    chess->board[0][6].type = KNIGHT;
    chess->board[0][6].color = PLAYER_RED;
    
    // Bispos
    chess->board[0][2].type = BISHOP;
    chess->board[0][2].color = PLAYER_RED;
    chess->board[0][5].type = BISHOP;
    chess->board[0][5].color = PLAYER_RED;
    
    // Rainha e Rei
    chess->board[0][3].type = QUEEN;
    chess->board[0][3].color = PLAYER_RED;
    chess->board[0][4].type = KING;
    chess->board[0][4].color = PLAYER_RED;

    // Peças azuis (adversário) - parte superior
    // Peões
    for (int i = 0; i < BOARD_SIZE; i++) {
        chess->board[6][i].type = PAWN;
        chess->board[6][i].color = PLAYER_BLUE;
    }
    
    // Torres
    chess->board[7][0].type = ROOK;
    chess->board[7][0].color = PLAYER_BLUE;
    chess->board[7][7].type = ROOK;
    chess->board[7][7].color = PLAYER_BLUE;
    
    // Cavalos
    chess->board[7][1].type = KNIGHT;
    chess->board[7][1].color = PLAYER_BLUE;
    chess->board[7][6].type = KNIGHT;
    chess->board[7][6].color = PLAYER_BLUE;
    
    // Bispos
    chess->board[7][2].type = BISHOP;
    chess->board[7][2].color = PLAYER_BLUE;
    chess->board[7][5].type = BISHOP;
    chess->board[7][5].color = PLAYER_BLUE;
    
    // Rainha e Rei
    chess->board[7][3].type = QUEEN;
    chess->board[7][3].color = PLAYER_BLUE;
    chess->board[7][4].type = KING;
    chess->board[7][4].color = PLAYER_BLUE;

    chess->currentPlayer = PLAYER_RED;
    chess->gameOver = 0;
    chess->check = 0;
}

// Retorna o símbolo da peça
char* getPieceSymbol(Piece piece) {
    if (piece.color == NONE) return " ";
    
    switch(piece.type) {
        case KING:   return "K";
        case QUEEN:  return "Q";
        case ROOK:   return "R";
        case BISHOP: return "B";
        case KNIGHT: return "N";
        case PAWN:   return "P";
        default:     return " ";
    }
}

// Imprime o tabuleiro com cores
void printBoard(const ChessBoard *chess) {
    printf("\n    a   b   c   d   e   f   g   h\n");
    printf("  +---+---+---+---+---+---+---+---+\n");
    
    for (int i = BOARD_SIZE - 1; i >= 0; i--) {
        printf("%d |", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            Piece piece = chess->board[i][j];
            
            // Define cor do fundo (tabuleiro xadrez)
            if ((i + j) % 2 == 0) {
                printf(WHITE);
            } else {
                printf(BLACK);
            }
            
            // Define cor da peça
            if (piece.color == PLAYER_RED) {
                printf(RED);
            } else if (piece.color == PLAYER_BLUE) {
                printf(BLUE);
            }
            
            printf(" %s " RESET "|", getPieceSymbol(piece));
        }
        printf(" %d\n", i + 1);
        printf("  +---+---+---+---+---+---+---+---+\n");
    }
    printf("    a   b   c   d   e   f   g   h\n\n");
    
    // Informações do jogo
    if (chess->check) {
        printf("XEQUE! ");
    }
    
    if (chess->currentPlayer == PLAYER_RED) {
        printf(RED "Sua vez (Vermelho)\n" RESET);
    } else {
        printf(BLUE "Vez do adversário (Azul)\n" RESET);
    }
}

// Converte coordenadas de letra para número
int charToCol(char c) {
    c = tolower(c);
    return c - 'a';
}

// Obtém entrada do jogador
void getPlayerInput(int *fromRow, int *fromCol, int *toRow, int *toCol) {
    char from[3], to[3];
    
    printf("Digite a posição de origem (ex: a2): ");
    scanf("%2s", from);
    printf("Digite a posição de destino (ex: a4): ");
    scanf("%2s", to);
    
    *fromCol = charToCol(from[0]);
    *fromRow = from[1] - '1';
    *toCol = charToCol(to[0]);
    *toRow = to[1] - '1';
}

// Valida movimento do peão
int isValidPawnMove(ChessBoard *chess, int fromRow, int fromCol, int toRow, int toCol) {
    Piece pawn = chess->board[fromRow][fromCol];
    int direction = (pawn.color == PLAYER_RED) ? 1 : -1;
    int startRow = (pawn.color == PLAYER_RED) ? 1 : 6;
    
    // Movimento para frente
    if (fromCol == toCol && chess->board[toRow][toCol].color == NONE) {
        // Movimento simples
        if (toRow == fromRow + direction) return 1;
        // Movimento duplo do início
        if (fromRow == startRow && toRow == fromRow + 2 * direction && 
            chess->board[fromRow + direction][fromCol].color == NONE) return 1;
    }
    
    // Captura na diagonal
    if (abs(fromCol - toCol) == 1 && toRow == fromRow + direction) {
        if (chess->board[toRow][toCol].color != NONE && 
            chess->board[toRow][toCol].color != pawn.color) return 1;
    }
    
    return 0;
}

// Valida movimento da torre
int isValidRookMove(ChessBoard *chess, int fromRow, int fromCol, int toRow, int toCol) {
    if (fromRow != toRow && fromCol != toCol) return 0;
    
    // Verifica se há peças no caminho
    if (fromRow == toRow) {
        int step = (toCol > fromCol) ? 1 : -1;
        for (int col = fromCol + step; col != toCol; col += step) {
            if (chess->board[fromRow][col].color != NONE) return 0;
        }
    } else {
        int step = (toRow > fromRow) ? 1 : -1;
        for (int row = fromRow + step; row != toRow; row += step) {
            if (chess->board[row][fromCol].color != NONE) return 0;
        }
    }
    
    return 1;
}

// Valida movimento do cavalo
int isValidKnightMove(int fromRow, int fromCol, int toRow, int toCol) {
    int rowDiff = abs(fromRow - toRow);
    int colDiff = abs(fromCol - toCol);
    return (rowDiff == 2 && colDiff == 1) || (rowDiff == 1 && colDiff == 2);
}

// Valida movimento do bispo
int isValidBishopMove(ChessBoard *chess, int fromRow, int fromCol, int toRow, int toCol) {
    if (abs(fromRow - toRow) != abs(fromCol - toCol)) return 0;
    
    int rowStep = (toRow > fromRow) ? 1 : -1;
    int colStep = (toCol > fromCol) ? 1 : -1;
    
    int row = fromRow + rowStep;
    int col = fromCol + colStep;
    
    while (row != toRow && col != toCol) {
        if (chess->board[row][col].color != NONE) return 0;
        row += rowStep;
        col += colStep;
    }
    
    return 1;
}

// Valida movimento da rainha
int isValidQueenMove(ChessBoard *chess, int fromRow, int fromCol, int toRow, int toCol) {
    return isValidRookMove(chess, fromRow, fromCol, toRow, toCol) || 
           isValidBishopMove(chess, fromRow, fromCol, toRow, toCol);
}

// Valida movimento do rei
int isValidKingMove(ChessBoard *chess, int fromRow, int fromCol, int toRow, int toCol) {
    int rowDiff = abs(fromRow - toRow);
    int colDiff = abs(fromCol - toCol);
    return rowDiff <= 1 && colDiff <= 1;
}

// Verifica se o movimento é válido
int isValidMove(ChessBoard *chess, int fromRow, int fromCol, int toRow, int toCol) {
    // Verifica se as coordenadas estão dentro do tabuleiro
    if (fromRow < 0 || fromRow >= BOARD_SIZE || fromCol < 0 || fromCol >= BOARD_SIZE ||
        toRow < 0 || toRow >= BOARD_SIZE || toCol < 0 || toCol >= BOARD_SIZE) {
        return 0;
    }
    
    Piece fromPiece = chess->board[fromRow][fromCol];
    Piece toPiece = chess->board[toRow][toCol];
    
    // Verifica se há uma peça na posição de origem
    if (fromPiece.color == NONE) return 0;
    
    // Verifica se é a vez do jogador correto
    if (fromPiece.color != chess->currentPlayer) return 0;
    
    // Verifica se não está tentando capturar própria peça
    if (toPiece.color == fromPiece.color) return 0;
    
    // Verifica movimento específico da peça
    switch(fromPiece.type) {
        case PAWN:   return isValidPawnMove(chess, fromRow, fromCol, toRow, toCol);
        case ROOK:   return isValidRookMove(chess, fromRow, fromCol, toRow, toCol);
        case KNIGHT: return isValidKnightMove(fromRow, fromCol, toRow, toCol);
        case BISHOP: return isValidBishopMove(chess, fromRow, fromCol, toRow, toCol);
        case QUEEN:  return isValidQueenMove(chess, fromRow, fromCol, toRow, toCol);
        case KING:   return isValidKingMove(chess, fromRow, fromCol, toRow, toCol);
        default:     return 0;
    }
}

// Verifica se o rei está em xeque
int isCheck(ChessBoard *chess, PlayerColor color) {
    // Encontra a posição do rei
    int kingRow = -1, kingCol = -1;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (chess->board[i][j].type == KING && chess->board[i][j].color == color) {
                kingRow = i;
                kingCol = j;
                break;
            }
        }
        if (kingRow != -1) break;
    }
    
    if (kingRow == -1) return 0;
    
    // Verifica se alguma peça adversária pode capturar o rei
    PlayerColor opponent = (color == PLAYER_RED) ? PLAYER_BLUE : PLAYER_RED;
    
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (chess->board[i][j].color == opponent) {
                if (isValidMove(chess, i, j, kingRow, kingCol)) {
                    return 1;
                }
            }
        }
    }
    
    return 0;
}

// Executa o movimento
int makeMove(ChessBoard *chess, int fromRow, int fromCol, int toRow, int toCol) {
    if (!isValidMove(chess, fromRow, fromCol, toRow, toCol)) {
        return 0;
    }
    
    // Faz uma cópia do tabuleiro para verificar xeque
    ChessBoard tempBoard = *chess;
    
    // Executa o movimento na cópia
    tempBoard.board[toRow][toCol] = tempBoard.board[fromRow][fromCol];
    tempBoard.board[fromRow][fromCol].type = EMPTY;
    tempBoard.board[fromRow][fromCol].color = NONE;
    tempBoard.board[toRow][toCol].hasMoved = 1;
    
    // Verifica se o movimento deixa o próprio rei em xeque
    if (isCheck(&tempBoard, chess->currentPlayer)) {
        return 0;
    }
    
    // Executa o movimento no tabuleiro real
    chess->board[toRow][toCol] = chess->board[fromRow][fromCol];
    chess->board[fromRow][fromCol].type = EMPTY;
    chess->board[fromRow][fromCol].color = NONE;
    chess->board[toRow][toCol].hasMoved = 1;
    
    // Alterna o jogador
    chess->currentPlayer = (chess->currentPlayer == PLAYER_RED) ? PLAYER_BLUE : PLAYER_RED;
    
    // Verifica xeque para o próximo jogador
    chess->check = isCheck(chess, chess->currentPlayer);
    
    return 1;
}