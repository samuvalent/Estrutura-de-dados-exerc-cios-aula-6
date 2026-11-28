/* Exercício 8 – Agenda telefônica
Menu para cadastrar, buscar pelo nome exato, remover e listar contatos. Os dados ficam somente na memória. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Contato {
    char nome[50];
    char telefone[20];
    struct Contato *proximo;
} Contato;

void limparEntrada(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

int lerTexto(char *texto, int tamanho) {
    if (fgets(texto, tamanho, stdin) == NULL) return 0;
    if (strchr(texto, '\n') == NULL) limparEntrada();
    texto[strcspn(texto, "\n")] = '\0';
    return texto[0] != '\0';
}

void cadastrar(Contato **inicio) {
    Contato *novo = malloc(sizeof(Contato));
    if (novo == NULL) return;
    printf("Nome: ");
    if (!lerTexto(novo->nome, sizeof(novo->nome))) {
        free(novo); return;
    }
    printf("Telefone: ");
    if (!lerTexto(novo->telefone, sizeof(novo->telefone))) {
        free(novo); return;
    }
    novo->proximo = *inicio;
    *inicio = novo;
    printf("Contato cadastrado!\n");
}

Contato *buscar(Contato *inicio, char *nome) {
    while (inicio != NULL) {
        if (strcmp(inicio->nome, nome) == 0) return inicio;
        inicio = inicio->proximo;
    }
    return NULL;
}
void remover(Contato **inicio, char *nome) {
    Contato *atual = *inicio, *anterior = NULL;
    while (atual != NULL && strcmp(atual->nome, nome) != 0) {
        anterior = atual;
        atual = atual->proximo;
    }
    if (atual == NULL) {
        printf("Contato nao encontrado.\n"); return;
    }
    if (anterior == NULL) *inicio = atual->proximo;
    else anterior->proximo = atual->proximo;
    free(atual);
    printf("Contato removido!\n");
}

void listar(Contato *inicio) {
    if (inicio == NULL) printf("Agenda vazia.\n");
    while (inicio != NULL) {
        printf("%s - %s\n", inicio->nome, inicio->telefone);
        inicio = inicio->proximo;
    }
}

int main(void) {
    Contato *lista = NULL, *resultado;
    int opcao;
    char nome[50];
    do {
        printf("\n1-Cadastrar  2-Buscar  3-Remover\n");
        printf("4-Listar  0-Sair\nOpcao: ");
        if (scanf("%d", &opcao) != 1) break;
        limparEntrada();
        switch (opcao) {
            case 1: cadastrar(&lista); break;
            case 2:
                printf("Nome: ");
                if (!lerTexto(nome, sizeof(nome))) break;
                resultado = buscar(lista, nome);
                if (resultado != NULL)
                    printf("%s - %s\n", resultado->nome,
                           resultado->telefone);
                else printf("Contato nao encontrado.\n");
                break;
            case 3:
                printf("Nome: ");
                if (lerTexto(nome, sizeof(nome)))
                    remover(&lista, nome);
                break;
            case 4: listar(lista); break;
            case 0: break;
            default: printf("Opcao invalida.\n");
        }
    } while (opcao != 0);
    while (lista != NULL) {
        Contato *temp = lista;
        lista = lista->proximo;
        free(temp);
    }
    return 0;
}
