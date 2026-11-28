/* Exercício 5 – Remoção
Remove o primeiro nó, o último nó ou a primeira ocorrência do valor informado. A lista é exibida após cada remoção. */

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

void removerInicio(No **inicio) {
    if (*inicio == NULL) return;
    No *temp = *inicio;
    *inicio = temp->proximo;
    free(temp);
}
void removerFinal(No **inicio) {
    if (*inicio == NULL) return;
    if ((*inicio)->proximo == NULL) {
        removerInicio(inicio);
        return;
    }
    No *atual = *inicio;
    while (atual->proximo->proximo != NULL)
        atual = atual->proximo;
    free(atual->proximo);
    atual->proximo = NULL;
}

void removerValor(No **inicio, int valor) {
    No *atual = *inicio, *anterior = NULL;
    while (atual != NULL && atual->dado != valor) {
        anterior = atual;
        atual = atual->proximo;
    }
    if (atual == NULL) return;
    if (anterior == NULL)
        *inicio = atual->proximo;
    else
        anterior->proximo = atual->proximo;
    free(atual);
}

int main(void) {
    No *lista = NULL;
    for (int i = 40; i >= 10; i -= 10)
        inserirInicio(&lista, i);
    removerInicio(&lista); exibir(lista);
    removerFinal(&lista); exibir(lista);
    removerValor(&lista, 20); exibir(lista);
    liberar(lista);
    return 0;
}
