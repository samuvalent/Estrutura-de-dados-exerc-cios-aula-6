/* Exercício 9 – União de listas
O último nó da primeira lista aponta para o primeiro nó da segunda. Nenhum nó novo é criado durante a união. */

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

No *unirListas(No *lista1, No *lista2) {
    if (lista1 == NULL) return lista2;
    No *atual = lista1;
    while (atual->proximo != NULL)
        atual = atual->proximo;
    atual->proximo = lista2;
    return lista1;
}

int main(void) {
    No *lista1 = NULL, *lista2 = NULL;
    for (int i = 10; i <= 30; i += 10)
        inserirFinal(&lista1, i);
    for (int i = 40; i <= 60; i += 10)
        inserirFinal(&lista2, i);
    lista1 = unirListas(lista1, lista2);
    lista2 = NULL;
    exibir(lista1);
    liberar(lista1);
    return 0;
}
