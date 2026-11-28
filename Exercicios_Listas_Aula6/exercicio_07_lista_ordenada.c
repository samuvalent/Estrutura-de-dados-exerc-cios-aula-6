/* Exercício 7 – Lista ordenada
Cada novo elemento é inserido diretamente na posição correta, sem vetores auxiliares. */

#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int dado;
    struct No *proximo;
} No;

void inserirOrdenado(No **inicio, int valor) {
    No *novo = malloc(sizeof(No));
    if (novo == NULL) return;
    novo->dado = valor;
    if (*inicio == NULL || valor <= (*inicio)->dado) {
        novo->proximo = *inicio;
        *inicio = novo;
        return;
    }
    No *atual = *inicio;
    while (atual->proximo != NULL &&
           atual->proximo->dado < valor)
        atual = atual->proximo;
    novo->proximo = atual->proximo;
    atual->proximo = novo;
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
    inserirOrdenado(&lista, 30);
    inserirOrdenado(&lista, 10);
    inserirOrdenado(&lista, 20);
    exibir(lista);
    liberar(lista);
    return 0;
}
