/* Exercício 6 – Estatísticas da lista
Um único laço calcula quantidade, maior, menor, soma e média. Se a lista estiver vazia, a função informa isso. */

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

void estatisticas(No *inicio) {
    if (inicio == NULL) {
        printf("Lista vazia.\n");
        return;
    }
    int quantidade = 0;
    long long soma = 0;
    int maior = inicio->dado, menor = inicio->dado;
    while (inicio != NULL) {
        quantidade++;
        soma += inicio->dado;
        if (inicio->dado > maior) maior = inicio->dado;
        if (inicio->dado < menor) menor = inicio->dado;
        inicio = inicio->proximo;
    }
    printf("Quantidade: %d\n", quantidade);
    printf("Maior: %d\nMenor: %d\n", maior, menor);
    printf("Soma: %lld\n", soma);
    printf("Media: %.2f\n", (double)soma / quantidade);
}

int main(void) {
    No *lista = NULL;
    inserirInicio(&lista, 30);
    inserirInicio(&lista, 20);
    inserirInicio(&lista, 10);
    estatisticas(lista);
    liberar(lista);
    return 0;
}
