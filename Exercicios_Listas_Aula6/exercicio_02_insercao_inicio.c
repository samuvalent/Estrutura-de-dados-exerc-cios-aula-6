/* Exercício 2 – Inserção no início
O novo nó passa a ser o primeiro da lista. Após cada inserção, a lista inteira é exibida. */

#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int dado;
    struct No *proximo;
} No;

void inserirInicio(No **inicio, int valor) {
    No *novo = malloc(sizeof(No));
    if (novo == NULL) return;
    novo->dado = valor;
    novo->proximo = *inicio;
    *inicio = novo;
}

void exibir(No *inicio) {
    while (inicio != NULL) {
        printf("%d -> ", inicio->dado);
        inicio = inicio->proximo;
    }
    printf("NULL\n");
}

void liberar(No *inicio) {
    while (inicio != NULL) {
        No *temp = inicio;
        inicio = inicio->proximo;
        free(temp);
    }
}

int main(void) {
    No *lista = NULL;
    inserirInicio(&lista, 10); exibir(lista);
    inserirInicio(&lista, 20); exibir(lista);
    inserirInicio(&lista, 30); exibir(lista);
    liberar(lista);
    return 0;
}
