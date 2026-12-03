#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
typedef struct No { char letra; struct No* esq, * dir; } No;
No* montar(const char* s, int i, int n) {
    if (i >= n || s[i] == ' ') return NULL;
    No* no = (No*)malloc(sizeof(No));
    no->letra = s[i]; no->esq = montar(s, 2 * i, n); no->dir = montar(s, 2 * i + 1, n);
    return no;
}

int buscar(No* r, char alvo, char* cam, int niv) {
    if (!r) return 0;
    if (r->letra == alvo) { cam[niv] = '\0'; return 1; }
    cam[niv] = '.'; if (buscar(r->esq, alvo, cam, niv + 1)) return 1;
    cam[niv] = '-'; return buscar(r->dir, alvo, cam, niv + 1);
}
int main() {
    const char* mapa = "_*ETIANMSURWDKGOHVF L PJBXCYZQ";
    No* raiz = montar(mapa, 1, strlen(mapa)), * atual = raiz;
    int op; char frase[102], cam[10];
    printf("1-PT->Morse | 2-Morse->PT: "); scanf_s("%d", &op); getchar();
    printf("Frase (max 100): "); fgets(frase, 102, stdin); frase[strcspn(frase, "\n")] = '\0';
    for (int i = 0; ; i++) {
        char c = frase[i];
        if (op == 1) {
            if (!c) break;
            if (c == ' ') printf("/ ");
            else if (buscar(raiz, toupper((unsigned char)c), cam, 0)) printf("%s ", cam);
        }
        else {
            if (c == '.' && atual) atual = atual->esq;
            else if (c == '-' && atual) atual = atual->dir;
            else { if (atual && atual != raiz) printf("%c", atual->letra); if (c == '/') printf(" "); atual = raiz; if (!c) break; }
        }
    }
    return 0;
}