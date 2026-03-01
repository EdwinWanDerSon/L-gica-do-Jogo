#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>   // <<< FALTAVA ISSO

char tabuleiro[8][8] = {
    {'T','C','B','D','R','B','C','T'},
    {'P','P','P','P','P','P','P','P'},
    {' ',' ',' ',' ',' ',' ',' ',' '},
    {' ',' ',' ',' ',' ',' ',' ',' '},
    {' ',' ',' ',' ',' ',' ',' ',' '},
    {' ',' ',' ',' ',' ',' ',' ',' '},
    {'p','p','p','p','p','p','p','p'},
    {'t','c','b','d','r','b','c','t'}
};

int turnoBrancas = 1;

void exibirTabuleiro() {
    printf("\n  0 1 2 3 4 5 6 7\n");
    for(int i = 0; i < 8; i++) {
        printf("%d ", i);
        for(int j = 0; j < 8; j++) {
            printf("%c ", tabuleiro[i][j]);
        }
        printf("\n");
    }
}

int mesmaCor(char p1, char p2) {
    if(p1 == ' ' || p2 == ' ') return 0;
    if(isupper(p1) && isupper(p2)) return 1;
    if(islower(p1) && islower(p2)) return 1;
    return 0;
}

int movimentoValido(int li, int ci, int lf, int cf) {

    if(li < 0 || li > 7 || ci < 0 || ci > 7 ||
       lf < 0 || lf > 7 || cf < 0 || cf > 7)
        return 0;

    char peca = tabuleiro[li][ci];
    char destino = tabuleiro[lf][cf];

    if(peca == ' ')
        return 0;

    if(turnoBrancas && !isupper(peca))
        return 0;

    if(!turnoBrancas && !islower(peca))
        return 0;

    if(mesmaCor(peca, destino))
        return 0;

    int dx = lf - li;
    int dy = cf - ci;

    switch(toupper(peca)) {

        case 'P':
            if(isupper(peca)) {
                if(dx == 1 && dy == 0 && destino == ' ')
                    return 1;
            } else {
                if(dx == -1 && dy == 0 && destino == ' ')
                    return 1;
            }
            break;

        case 'T':
            if(dx == 0 || dy == 0)
                return 1;
            break;

        case 'B':
            if(abs(dx) == abs(dy))
                return 1;
            break;

        case 'C':
            if((abs(dx) == 2 && abs(dy) == 1) ||
               (abs(dx) == 1 && abs(dy) == 2))
                return 1;
            break;

        case 'D':
            if(dx == 0 || dy == 0 || abs(dx) == abs(dy))
                return 1;
            break;

        case 'R':
            if(abs(dx) <= 1 && abs(dy) <= 1)
                return 1;
            break;
    }

    return 0;
}

void moverPeca(int li, int ci, int lf, int cf) {
    tabuleiro[lf][cf] = tabuleiro[li][ci];
    tabuleiro[li][ci] = ' ';
}

int main() {

    int li, ci, lf, cf;
    char entrada[20];

    while(1) {

        exibirTabuleiro();

        if(turnoBrancas)
            printf("\nTurno: Brancas\n");
        else
            printf("\nTurno: Pretas\n");

        printf("Digite movimento (ex: 1020): ");

        scanf("%s", entrada);

        if(strlen(entrada) == 4 &&
           isdigit(entrada[0]) &&
           isdigit(entrada[1]) &&
           isdigit(entrada[2]) &&
           isdigit(entrada[3])) {

            li = entrada[0] - '0';
            ci = entrada[1] - '0';
            lf = entrada[2] - '0';
            cf = entrada[3] - '0';

        } else {
            printf("Entrada invalida!\n");
            continue;
        }

        if(movimentoValido(li, ci, lf, cf)) {
            moverPeca(li, ci, lf, cf);
            turnoBrancas = !turnoBrancas;
        } else {
            printf("Movimento invalido!\n");
        }
    }

    return 0;
}
