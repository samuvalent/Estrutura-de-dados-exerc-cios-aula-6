/* Exercício 3 – Inserção no final
A inserção no final percorre a lista até o último nó (O(n)). A inserção no início não percorre a lista (O(1)). */

#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int dado;
    struct No *proximo;
} No;

void inserirFinal(No **inicio, int valor) {
    No *novo = malloc(sizeof(No));
    if (novo == NULL) return;
    novo->dado = valor;
    novo->proximo = NULL;
    if (*inicio == NULL) {
        *inicio = novo;
        return;
    }
    No *atual = *inicio;
    while (atual->proximo != NULL)
        atual = atual->proximo;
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
    inserirFinal(&lista, 10); exibir(lista);
    inserirFinal(&lista, 20); exibir(lista);
    inserirFinal(&lista, 30); exibir(lista);
    liberar(lista);
    return 0;
}
