#include "chess.h"

int main() {
    ChessBoard chess;
    int fromRow, fromCol, toRow, toCol;
    
    printf("=== JOGO DE XADREZ ===\n");
    printf("Você joga com as peças " RED "Vermelhas\n" RESET);
    printf("O adversário joga com as peças " BLUE "Azuis\n\n" RESET);
    
    initializeBoard(&chess);
    
    while (!chess.gameOver) {
        printBoard(&chess);
        
        if (chess.currentPlayer == PLAYER_RED) {
            printf("Sua vez (Vermelho):\n");
            getPlayerInput(&fromRow, &fromCol, &toRow, &toCol);
            
            if (makeMove(&chess, fromRow, fromCol, toRow, toCol)) {
                printf("Movimento válido!\n");
            } else {
                printf("Movimento inválido! Tente novamente.\n");
            }
        } else {
            printf("Vez do adversário (Azul)...\n");
            // Aqui poderia ser implementada uma IA simples
            // Por enquanto, vamos permitir que o jogador mova as duas cores
            getPlayerInput(&fromRow, &fromCol, &toRow, &toCol);
            
            if (makeMove(&chess, fromRow, fromCol, toRow, toCol)) {
                printf("Movimento válido!\n");
            } else {
                printf("Movimento inválido! Tente novamente.\n");
            }
        }
        
        // Verifica xeque-mate (implementação básica)
        if (isCheck(&chess, chess.currentPlayer)) {
            printf("XEQUE!\n");
        }
        
        printf("\nPressione Enter para continuar...");
        getchar(); // Limpa o buffer
        getchar(); // Espera Enter
        system("clear"); // Limpa a tela (Linux/Mac)
        // system("cls"); // Para Windows
    }
    
    printf("Fim do jogo!\n");
    return 0;
}