
#include <stdio.h>                 // Permite utilizar printf e outras funções de entrada e saída.
#include <stdlib.h>                // Permite utilizar malloc e free.

// Define a estrutura que representa cada elemento da fila.
typedef struct No {
    int dado;                      // Armazena o valor do elemento.
    struct No *proximo;             // Guarda o endereço do próximo nó.
} No;                              // Define No como nome simplificado da estrutura.

// Define a estrutura responsável por controlar a fila.
typedef struct {
    No *inicio;                    // Aponta para o primeiro elemento da fila.
    No *fim;                       // Aponta para o último elemento da fila.
} Fila;                            // Define Fila como nome da estrutura.

// Prepara a fila para começar vazia.
void inicializarFila(Fila *fila) {
    fila->inicio = NULL;           // Indica que ainda não existe primeiro elemento.
    fila->fim = NULL;              // Indica que ainda não existe último elemento.
}                                  // Finaliza a função de inicialização.

// Verifica se a fila está vazia.
int estaVazia(Fila *fila) {
    return fila->inicio == NULL;   // Retorna 1 se estiver vazia e 0 caso contrário.
}                                  // Finaliza a função de verificação.

// Adiciona um novo elemento no final da fila.
void enfileirar(Fila *fila, int valor) {
    No *novo = malloc(sizeof(No)); // Reserva memória para criar um novo nó.

    if (novo == NULL) {            // Verifica se a memória foi reservada.
        printf("Erro de memoria!\n"); // Informa que não foi possível criar o nó.
        return;                    // Interrompe a inserção.
    }                              // Finaliza a verificação da alocação.

    novo->dado = valor;             // Armazena o valor recebido no novo nó.
    novo->proximo = NULL;           // O novo nó será o último da fila.

    if (estaVazia(fila)) {          // Verifica se este é o primeiro elemento.
        fila->inicio = novo;        // O novo nó passa a ser o início da fila.
    } else {                       // Executa quando a fila já possui elementos.
        fila->fim->proximo = novo;  // O antigo último nó aponta para o novo.
    }                              // Finaliza a condição de fila vazia.

    fila->fim = novo;               // Atualiza o fim para o novo último elemento.
}                                  // Finaliza a função de inserção.

// Remove o primeiro elemento da fila.
int desenfileirar(Fila *fila, int *valorRemovido) {
    if (estaVazia(fila) || valorRemovido == NULL) { // Verifica se a operação é possível.
        return 0;                    // Informa que não foi possível remover.
    }                               // Finaliza a verificação.

    No *temporario = fila->inicio;  // Guarda o endereço do primeiro nó.
    *valorRemovido = temporario->dado; // Copia o valor que será removido.
    fila->inicio = temporario->proximo; // O segundo nó passa a ser o primeiro.
    free(temporario);               // Libera a memória do nó removido.

    if (fila->inicio == NULL) {     // Verifica se a fila ficou vazia.
        fila->fim = NULL;            // Atualiza o fim porque não há mais elementos.
    }                               // Finaliza a verificação.

    return 1;                       // Informa que a remoção foi realizada.
}                                  // Finaliza a função de remoção.

// Consulta o primeiro elemento sem removê-lo.
int consultarInicio(Fila *fila, int *valor) {
    if (estaVazia(fila) || valor == NULL) { // Verifica se existe um elemento para consultar.
        return 0;                    // Informa que não foi possível consultar.
    }                               // Finaliza a verificação.

    *valor = fila->inicio->dado;    // Copia o dado do primeiro nó.
    return 1;                       // Informa que a consulta foi realizada.
}                                  // Finaliza a função de consulta.

// Libera todos os nós que ainda estão na fila.
void liberarFila(Fila *fila) {
    while (!estaVazia(fila)) {      // Repete enquanto existir algum elemento.
        No *temporario = fila->inicio; // Guarda o endereço do primeiro nó.
        fila->inicio = temporario->proximo; // Avança para o próximo elemento.
        free(temporario);            // Libera a memória do nó anterior.
    }                               // Finaliza a repetição.

    fila->fim = NULL;                // Garante que o ponteiro fim também fique vazio.
}                                  // Finaliza a função de liberação.

// Função principal do programa.
int main() {
    Fila fila;                      // Declara uma variável do tipo Fila.
    int valor;                      // Cria uma variável para receber os valores.

    inicializarFila(&fila);         // Inicializa a fila vazia.

    enfileirar(&fila, 10);          // Adiciona o número 10 na fila.
    enfileirar(&fila, 20);          // Adiciona o número 20 no final.
    enfileirar(&fila, 30);          // Adiciona o número 30 no final.

    if (consultarInicio(&fila, &valor)) { // Verifica se foi possível consultar.
        printf("Inicio: %d\n", valor);    // Mostra o primeiro elemento.
    }                               // Finaliza a consulta.

    if (desenfileirar(&fila, &valor)) { // Tenta remover o primeiro elemento.
        printf("Removido: %d\n", valor); // Mostra o elemento removido.
    }                               // Finaliza a remoção.

    liberarFila(&fila);             // Libera toda a memória restante.
    return 0;                       // Finaliza o programa com sucesso.
}                                  // Finaliza a função principal.
