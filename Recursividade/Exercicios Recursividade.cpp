/* Exercicios Recursividade.c
   Programa com menu usando para testar exercícios de recursividade.
   Autor: desenvolvido por Joao Guilherme 
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <conio2.h>   
#include <ctype.h>

#define MAXV 100
#define MAX_WORDS 100
#define BOARD 8

/* ------------------ utilitarios de interface ------------------ */
void waitKey(){
    gotoxy(1,25);
    textcolor(WHITE);
    printf("Pressione qualquer tecla para voltar ao menu...");
    getch();
}
void clearScreen(){
    clrscr(); // conio2
}

/* ------------------ Exercicio 1: MDC (Euclides) - recursivo ------------------ */
int mdc_euclid(int x, int y){
    if(y == 0) return x;
    return mdc_euclid(y, x % y);
}

/* ------------------ Exercicio 2: x^y recursivo ------------------ */
long long pow_rec(long long x, long long y){
    if(y == 0) return 1;
    if(y % 2 == 0){
        long long half = pow_rec(x, y/2);
        return half * half;
    } else {
        return x * pow_rec(x, y-1);
    }
}

/* ------------------ Exercicio 3: função Rec dadas no enunciado ------------- */
long long rec_calls = 0;
int Rec_func(int n, int m){
    rec_calls++;
    if(n == m || n == 0) return 1;
    else return Rec_func(n-1, m) + Rec_func(n-1, m+1);
}

/* ------------------ Exercicio 4: inverter vetor ------------------ */
void imprimir_vetor_inverso(int vet[], int TL){
    for(int i = TL-1; i >= 0; --i){
        printf("%d  ", vet[i]);
    }
    printf("\n");
}

/* ------------------ Exercicio 5: MDC por regras (subtracoes) rec e iter -- */
int mdc_sub_rec(int x, int y){
    if(x == y) return y;
    if(x < y) return mdc_sub_rec(y, x);
    // x > y
    return mdc_sub_rec(x - y, y);
}
int mdc_sub_iter(int x, int y){
    while(x != y){
        if(x > y) x = x - y;
        else y = y - x;
    }
    return x;
}

/* ------------------ Exercicio 6: palavras em ordem reversa ------------------ */
void palavras_ordem_reversa(){
    char linha[500];
    int pos = 0;
    char *palavras[MAX_WORDS];
    int n = 0;

    clearScreen();
    gotoxy(1,1);
    printf("Digite uma linha (ate 499 chars):\n> ");
    fflush(stdin);
    fgets(linha, sizeof(linha), stdin);
    linha[strcspn(linha, "\n")] = 0;

    // tokenizar por espacos
    char *tok = strtok(linha, " ");
    while(tok && n < MAX_WORDS){
        palavras[n++] = strdup(tok);
        tok = strtok(NULL, " ");
    }
    // imprimir ao contrario
    printf("\nSaida:\n");
    for(int i = n-1; i >= 0; --i){
        printf("%s ", palavras[i]);
    }
    printf("\n");
    // liberar
    for(int i=0;i<n;i++) free(palavras[i]);
}

/* ------------------ Exercicio 7: Torre de Hanoi ------------------ */
void hanoi_movimentos(int n, char A, char B, char C){
    if(n == 1){
        printf("Mover disco 1 de %c para %c\n", A, C);
        return;
    }
    hanoi_movimentos(n-1, A, C, B);
    printf("Mover disco %d de %c para %c\n", n, A, C);
    hanoi_movimentos(n-1, B, A, C);
}

/* ------------------ Exercicio 8: Fibonacci recursivo e iterativo + comparacao de tempos ------------------ */
long long fib_rec(long long n){
    if(n == 0) return 0;
    if(n == 1) return 1;
    return fib_rec(n-1) + fib_rec(n-2);
}
long long fib_iter(long long n){
    if(n == 0) return 0;
    if(n == 1) return 1;
    long long a = 0, b = 1, c;
    for(long long i = 2; i <= n; ++i){
        c = a + b;
        a = b;
        b = c;
    }
    return b;
}

/* ------------------ Exercicio 9: resto por subtracoes ------------------ */
int resto_sub(int a, int b){
    if(b == 0) return -1; // indefinido
    if(a < b) return a;
    return resto_sub(a - b, b);
}

/* ------------------ Exercicio 10: multiplicacao por somas (recursiva) ------------------ */
long long mult_somas_rec(long long a, long long b){
    if(b == 0) return 0;
    if(b == 1) return a;
    return a + mult_somas_rec(a, b-1);
}

/* ------------------ Exercicio 11: soma dos quadrados (recursiva)  ------------------ */
int soma_quadrados_rec(int n) {
    if (n <= 1) return 1;
    return (n * n) + soma_quadrados_rec(n - 1);
}

/* ------------------ Exercicio 12: Torre/Knights/8 rainhas/labirinto (implementacoes práticas) ------------------ */

/* 8-rainhas: backtracking */
int coluna_usada[BOARD], diag1[2*BOARD], diag2[2*BOARD];
int sol_count = 0;
int queens_board[BOARD];

void backtrack_queens(int row){
    if(row == BOARD){
        sol_count++;
        // imprimir solução simples
        printf("Solucao %d:\n", sol_count);
        for(int r = 0; r < BOARD; ++r){
            for(int c = 0; c < BOARD; ++c){
                if(queens_board[r] == c) printf(" Q");
                else printf(" .");
            }
            printf("\n");
        }
        printf("\n");
        return;
    }
    for(int c = 0; c < BOARD; ++c){
        if(!coluna_usada[c] && !diag1[row + c] && !diag2[row - c + BOARD]){
            coluna_usada[c] = diag1[row + c] = diag2[row - c + BOARD] = 1;
            queens_board[row] = c;
            backtrack_queens(row + 1);
            coluna_usada[c] = diag1[row + c] = diag2[row - c + BOARD] = 0;
        }
    }
}

/* Labirinto: exemplo de DFS recursivo (matriz pequena input pelo usuario) */
int R, C;
#define MAXRC 50
char lab[MAXRC][MAXRC];
int visited[MAXRC][MAXRC];
int dr[4] = {-1,1,0,0};
int dc[4] = {0,0,-1,1};
int found_path = 0;

void dfs_lab(int r, int c){
    if(r < 0 || r >= R || c < 0 || c >= C) return;
    if(lab[r][c] == '#' || visited[r][c]) return;
    if(lab[r][c] == 'E'){ found_path = 1; return; }
    visited[r][c] = 1;
    for(int k=0;k<4;k++){
        dfs_lab(r+dr[k], c+dc[k]);
        if(found_path) return;
    }
}

/* Knight's tour: Warnsdorff heuristic (tentativa) */
int kt_board[BOARD][BOARD];
int movesX[8] = {2,1,-1,-2,-2,-1,1,2};
int movesY[8] = {1,2,2,1,-1,-2,-2,-1};

int isSafeKT(int x, int y){
    return (x>=0 && x<BOARD && y>=0 && y<BOARD && kt_board[x][y] == -1);
}
int getDeg(int x, int y){
    int count = 0;
    for(int k=0;k<8;k++){
        int nx = x + movesX[k], ny = y + movesY[k];
        if(isSafeKT(nx, ny)) count++;
    }
    return count;
}
int nextMoveWarnsdorff(int *nx, int *ny, int x, int y){
    int minDeg = 9, minIdx = -1;
    int sx = -1, sy = -1;
    for(int k=0;k<8;k++){
        int xx = x + movesX[k], yy = y + movesY[k];
        if(isSafeKT(xx, yy)){
            int deg = getDeg(xx, yy);
            if(deg < minDeg){
                minDeg = deg;
                sx = xx; sy = yy;
            }
        }
    }
    if(sx == -1) return 0;
    *nx = sx; *ny = sy;
    return 1;
}
int knights_tour(int startx, int starty){
    for(int i=0;i<BOARD;i++) for(int j=0;j<BOARD;j++) kt_board[i][j] = -1;
    int x = startx, y = starty;
    kt_board[x][y] = 0;
    for(int movei = 1; movei < BOARD*BOARD; ++movei){
        int nx, ny;
        if(!nextMoveWarnsdorff(&nx, &ny, x, y)) return 0;
        x = nx; y = ny;
        kt_board[x][y] = movei;
    }
    return 1;
}

/* ------------------ Menu e integração ------------------ */
void menu(){
    int escolha = -1;
    while(1){
        clearScreen();
        textcolor(LIGHTCYAN);
        gotoxy(10,2); printf("==============================================");
        gotoxy(12,3); printf("   EXERCICIOS DE RECURSIVIDADE - MENU ");
        gotoxy(10,4); printf("==============================================");
        textcolor(WHITE);
        gotoxy(5,6); printf("1  - MDC (Euclides, recursivo)");
        gotoxy(5,7); printf("2  - Calcular x^y (recursivo)");
        gotoxy(5,8); printf("3  - Valor de Rec(5,3) e contagem de chamadas");
        gotoxy(5,9); printf("4  - Inverter vetor (imprimir inverso)");
        gotoxy(5,10); printf("5  - MDC por subtracao (rec e iter)");
        gotoxy(5,11); printf("6  - Palavras em ordem reversa (linha)");
        gotoxy(5,12); printf("7  - Torre de Hanoi (listar movimentos)");
        gotoxy(5,13); printf("8  - Fibonacci (recursivo e iterativo + tempos)");
        gotoxy(5,14); printf("9  - Resto por subtracoes");
        gotoxy(5,15); printf("10 - Multiplicacao via somas (recursivo)");
        gotoxy(5,16); printf("11 - Soma dos Quadrados");
        gotoxy(5,17); printf("12 - Torre de Hanoi generica (pedir n)");
        gotoxy(5,18); printf("13 - Problema das 8 rainhas (todas solucoes)");
        gotoxy(5,19); printf("14 - Passeio do cavalo (Warnsdorff) (tentativa)");
        gotoxy(5,20); printf("15 - Labirinto (DFS) (entrada manual pequena)");
        gotoxy(5,21); printf("0  - Sair");
        gotoxy(5,22); printf("Escolha: ");
		scanf("%d", &escolha);
        getchar(); // consumir \n se houver

        clearScreen();
        switch(escolha){
            case 0:
                clearScreen();
                gotoxy(1,1);
                printf("Saindo...\n");
                return;
            case 1: {
                gotoxy(1,2);
                printf("MDC (Euclides) - entre dois inteiros positivos\n");
                int a,b;
                printf("a: "); scanf("%d", &a);
                printf("b: "); scanf("%d", &b);
                printf("MDC(%d,%d) = %d\n", a,b, mdc_euclid(abs(a), abs(b)));
                waitKey();
                break;
            }
            case 2: {
                gotoxy(1,2);
                printf("Calcular x^y (recursivo)\n");
                long long x,y;
                printf("x: "); scanf("%lld",&x);
                printf("y: "); scanf("%lld",&y);
                if(y < 0) printf("Exponentes negativos nao implementados (so inteiro positivo).\n");
                else printf("%lld ^ %lld = %lld\n", x,y, pow_rec(x,y));
                waitKey();
                break;
            }
            case 3: {
                gotoxy(1,2);
                rec_calls = 0;
                int val = Rec_func(5,3);
                printf("Rec(5,3) = %d\n", val);
                printf("Chamadas feitas: %lld\n", rec_calls);
                waitKey();
                break;
            }
            case 4: {
                gotoxy(1,2);
                printf("Inverter vetor - voce fornece TL e os elementos (max %d)\n", MAXV);
                int TL;
                int vet[MAXV];
                printf("TL (quantos elementos validos): "); scanf("%d",&TL);
                if(TL < 0) TL = 0;
                if(TL > MAXV) TL = MAXV;
                for(int i=0;i<TL;i++){
                    printf("vet[%d] = ", i);
                    scanf("%d", &vet[i]);
                }
                printf("Saida invertida:\n");
                imprimir_vetor_inverso(vet, TL);
                waitKey();
                break;
            }
            case 5: {
                gotoxy(1,2);
                printf("MDC por subtracoes (recursivo e iterativo)\n");
                int a,b;
                printf("a: "); scanf("%d", &a);
                printf("b: "); scanf("%d", &b);
                a = abs(a); b = abs(b);
                printf("MDC sub rec = %d\n", mdc_sub_rec(a,b));
                printf("MDC sub iter = %d\n", mdc_sub_iter(a,b));
                printf("MDC (Euclides) = %d\n", mdc_euclid(a,b));
                waitKey();
                break;
            }
            case 6: {
                getchar(); // limpar buffer
                palavras_ordem_reversa();
                waitKey();
                break;
            }
            case 7: {
                gotoxy(1,2);
                printf("Torre de Hanoi (3 discos por default). Deseja n discos? (s/n): ");
                char c = getche();
                printf("\n");
                int n = 3;
                if(c == 's' || c == 'S'){
                    printf("Quantos discos? "); scanf("%d", &n);
                }
                printf("Movimentos para %d discos:\n", n);
                hanoi_movimentos(n, 'A', 'B', 'C');
                waitKey();
                break;
            }
            case 8: {
                gotoxy(1,2);
                printf("Fibonacci - calc recursivo e iterativo\n");
                int n;
                printf("n (ex: 0,1,2,... ; cuidado com recursivo grande): "); scanf("%d",&n);
                clock_t t1 = clock();
                long long fres = fib_rec(n);
                clock_t t2 = clock();
                long long itres = fib_iter(n);
                clock_t t3 = clock();
                double trec = (double)(t2 - t1) / CLOCKS_PER_SEC;
                double titer = (double)(t3 - t2) / CLOCKS_PER_SEC;
                printf("Fib_rec(%d) = %lld  (tempo: %.6f s)\n", n, fres, trec);
                printf("Fib_iter(%d) = %lld (tempo: %.6f s)\n", n, itres, titer);
                waitKey();
                break;
            }
            case 9: {
                gotoxy(1,2);
                printf("Resto por subtracoes (a mod b)\n");
                int a,b; printf("a: "); scanf("%d",&a);
                printf("b: "); scanf("%d",&b);
                if(b == 0) printf("Divisao por zero nao definida.\n");
                else printf("Resto = %d\n", resto_sub(abs(a), abs(b)));
                waitKey();
                break;
            }
            case 10: {
                gotoxy(1,2);
                printf("Multiplicacao por somas (recursiva)\n");
                long long a,b; printf("a: "); scanf("%lld",&a);
                printf("b: "); scanf("%lld",&b);
                if(b < 0) {
                    // transformar em positivo para algoritmo simples
                    long long res = mult_somas_rec(abs(a), abs(b));
                    if((a < 0) ^ (b < 0)) res = -res;
                    printf("Resultado = %lld\n", res);
                } else {
                    printf("Resultado = %lld\n", mult_somas_rec(a,b));
                }
                waitKey();
                break;
            }
            case 11: {
    			gotoxy(1,2);
    			printf("Soma dos quadrados de 1 ate n (recursivo)\n");
    			int n;
   				printf("n: ");
    			scanf("%d", &n);
    			if(n < 1){
        			printf("n deve ser >= 1.\n");
    			} else {
        			printf("Resultado = %d\n", soma_quadrados_rec(n));
    			}
    			waitKey();
    			break;
			}
            case 12: {
                gotoxy(1,2);
                int n;
                printf("Torre de Hanoi generica - quantos discos? ");
                scanf("%d",&n);
                printf("Movimentos:\n");
                hanoi_movimentos(n, 'A', 'B', 'C');
                waitKey();
                break;
            }
            case 13: {
                gotoxy(1,2);
                printf("Problema das 8 rainhas - listando todas as solucoes (pode demorar)\n");
                for(int i=0;i<BOARD;i++){ coluna_usada[i]=0; }
                for(int i=0;i<2*BOARD;i++){ diag1[i]=diag2[i]=0; }
                sol_count = 0;
                backtrack_queens(0);
                printf("Total de solucoes encontradas: %d\n", sol_count);
                waitKey();
                break;
            }
            case 14: {
                gotoxy(1,2);
                printf("Passeio do Cavalo (Warnsdorff) - tenta uma solucao completa\n");
                int sx, sy;
                printf("Posicao inicial X (0..7): "); scanf("%d",&sx);
                printf("Posicao inicial Y (0..7): "); scanf("%d",&sy);
                if(sx < 0 || sx >= BOARD || sy < 0 || sy >= BOARD){
                    printf("Coordenadas invalidas.\n");
                } else {
                    if(knights_tour(sx, sy)){
                        printf("Solucao encontrada (numero de movimento de 0 a %d):\n", BOARD*BOARD -1);
                        for(int i=0;i<BOARD;i++){
                            for(int j=0;j<BOARD;j++){
                                printf("%3d ", kt_board[i][j]);
                            }
                            printf("\n");
                        }
                    } else {
                        printf("Nao foi possivel encontrar solucao com heuristica Warnsdorff a partir desta posicao.\n");
                    }
                }
                waitKey();
                break;
            }
            case 15: {
                gotoxy(1,2);
                printf("Labirinto - entre linhas com # (parede), . (caminho), S (inicio), E (saida)\n");
                printf("Digite numero de linhas R (max %d): ", MAXRC); scanf("%d", &R);
                printf("Digite numero de colunas C (max %d): ", MAXRC); scanf("%d", &C);
                if(R <= 0 || R > MAXRC || C <= 0 || C > MAXRC){
                    printf("Dimensoes invalidas.\n");
                    waitKey();
                    break;
                }
                getchar(); // limpar buffer
                printf("Digite o labirinto linha por linha (sem espacos):\n");
                int sr=-1, sc=-1;
                for(int i=0;i<R;i++){
                    fgets(lab[i], MAXRC, stdin);
                    lab[i][strcspn(lab[i], "\n")] = 0;
                    if((int)strlen(lab[i]) < C){
                        // completar com paredes
                        for(int j=strlen(lab[i]); j<C; j++) lab[i][j] = '#';
                        lab[i][C] = 0;
                    }
                    for(int j=0;j<C;j++){
                        if(lab[i][j] == 'S'){ sr = i; sc = j; }
                    }
                }
                if(sr == -1){
                    printf("Nao foi informado 'S' de inicio; colocando S em (0,0) se possivel.\n");
                    if(lab[0][0] != '#'){ sr = 0; sc = 0; lab[0][0] = 'S'; }
                }
                // zerar visited
                for(int i=0;i<R;i++) for(int j=0;j<C;j++) visited[i][j] = 0;
                found_path = 0;
                dfs_lab(sr, sc);
                if(found_path) printf("Existe caminho de S a E (pelo menos 1).\n");
                else printf("Nao existe caminho de S a E.\n");
                waitKey();
                break;
            }
            default:
                gotoxy(1,2);
                printf("Opcao invalida.\n");
                waitKey();
                break;
        }
    }
}

int main(){
    textbackground(BLUE);
    textcolor(WHITE);
    clrscr();
    gotoxy(10,5);
    printf("Programa de Exercicios - Recursividade");
    gotoxy(10,7);
    printf("Desenvolvido por Joao Guilherme");
    gotoxy(10,9);
    printf("Pressione qualquer tecla para abrir o menu...");
    getch();
    menu();
    return 0;
}

