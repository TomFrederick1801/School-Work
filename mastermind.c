#include <stdio.h>
#include <stdlib.h>
#include <time.h>
int main() {
    int opcao, matriz[10][5], segredo[5];
    char nome[50] = "Jogador";
    srand(time(NULL));
    do {
        printf("\n1 - Inserir nome de jogador\n2 - Jogar\n0 - Sair\nOpcao: ");
        scanf_s("%d", &opcao);
        if (opcao == 1) {
            printf("Nome: ");
            scanf_s(" %[^\n]", nome);
        }
        else if (opcao == 2) {
            int ganhou = 0, s1 = 0, s2 = 0;        
            for (int j = 0; j < 5; j++) {
                segredo[j] = (rand() % 2) + 1;
                if (segredo[j] == 1) s1++;
                else s2++;
            }   
            for (int i = 0; i < 10; i++) {
                int lugarCerto = 0, a1 = 0, a2 = 0;
                printf("\nJogada %d/10 (insira 5 numeros entre 1 e 2):\n", i + 1);
                for (int j = 0; j < 5; j++) {
                    scanf_s("%d", &matriz[i][j]);                  
                    if (matriz[i][j] == segredo[j]) lugarCerto++;
                    if (matriz[i][j] == 1) a1++;
                    else a2++;
                }
                int totalAcertos = (s1 < a1 ? s1 : a1) + (s2 < a2 ? s2 : a2);
                printf("Acertou: %d | No lugar certo: %d\n", totalAcertos, lugarCerto);
                if (lugarCerto == 5) {
                    printf("Parabens %s, ganhou!\n", nome);
                    ganhou = 1;
                    break;
                }
            }
            if (!ganhou) {
                printf("\nAtingiu as 10 jogadas! Perdeu o jogo, %s.\n", nome);
            }
        }
    } while (opcao != 0);

    return 0;
}
