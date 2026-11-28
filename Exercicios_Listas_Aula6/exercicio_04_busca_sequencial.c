/* Exercício 4 – Busca sequencial
A função retorna o endereço do primeiro nó encontrado ou NULL. A posição começa em 1. */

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

void liberar(No *inicio) {
    while (inicio != NULL) {
        No *temp = inicio;
        inicio = inicio->proximo;
        free(temp);
    }
}

No *buscar(No *inicio, int valor) {
    int posicao = 1;
    while (inicio != NULL) {
        if (inicio->dado == valor) {
            printf("Posicao: %d\n", posicao);
            return inicio;
        }
        inicio = inicio->proximo;
        posicao++;
    }
    printf("Valor nao encontrado.\n");
    return NULL;
}

int main(void) {
    No *lista = NULL;
    inserirInicio(&lista, 30);
    inserirInicio(&lista, 20);
    inserirInicio(&lista, 10);
    No *resultado = buscar(lista, 20);
    if (resultado != NULL)
        printf("Endereco: %p\n", (void *)resultado);
    liberar(lista);
    return 0;
}
