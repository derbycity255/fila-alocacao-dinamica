
#include <stdio.h>                  // Permite utilizar printf e scanf.
#include <stdlib.h>                 // Permite utilizar malloc e free.

// Define a estrutura de cada elemento da fila.
typedef struct No {
    int dado;                       // Armazena o valor do elemento.
    struct No *proximo;              // Guarda o endereço do próximo elemento.
} No;                               // Define No como nome da estrutura.

// Define os ponteiros responsáveis por controlar a fila.
typedef struct {
    No *inicio;                     // Aponta para o primeiro elemento.
    No *fim;                        // Aponta para o último elemento.
} Fila;                             // Define Fila como nome da estrutura.

// Inicializa a fila vazia.
void inicializarFila(Fila *fila) {
    fila->inicio = NULL;            // Indica que não existe primeiro elemento.
    fila->fim = NULL;               // Indica que não existe último elemento.
}

// Verifica se a fila está vazia.
int estaVazia(Fila *fila) {
    return fila->inicio == NULL;    // Retorna 1 se vazia ou 0 se possuir elementos.
}

// Adiciona um novo elemento no final da fila.
void adicionarItem(Fila *fila, int valor) {
    No *novo = malloc(sizeof(No));  // Reserva memória para criar um novo elemento.

    if (novo == NULL) {             // Verifica se a memória foi reservada.
        printf("\nErro ao reservar memoria!\n"); // Informa o problema.
        return;                     // Interrompe a função.
    }

    novo->dado = valor;             // Armazena o valor informado pelo usuário.
    novo->proximo = NULL;           // Define o novo elemento como último.

    if (estaVazia(fila)) {          // Verifica se a fila está vazia.
        fila->inicio = novo;        // O novo elemento será o primeiro.
    } else {                        // Executa se já existirem elementos.
        fila->fim->proximo = novo;  // Conecta o antigo último ao novo.
    }

    fila->fim = novo;               // Atualiza o ponteiro do último elemento.

    printf("\nItem %d adicionado!\n", valor); // Confirma a inserção.
}

// Remove o primeiro elemento da fila.
void removerItem(Fila *fila) {
    if (estaVazia(fila)) {          // Verifica se existem elementos.
        printf("\nA fila esta vazia!\n"); // Informa que não há itens.
        return;                     // Interrompe a função.
    }

    No *temporario = fila->inicio;  // Guarda o endereço do primeiro elemento.
    int valor = temporario->dado;   // Guarda o valor que será removido.

    fila->inicio = temporario->proximo; // O próximo elemento passa a ser o primeiro.

    free(temporario);               // Libera a memória do elemento removido.

    if (fila->inicio == NULL) {     // Verifica se a fila ficou vazia.
        fila->fim = NULL;            // Atualiza também o ponteiro do último.
    }

    printf("\nItem %d removido!\n", valor); // Informa qual item foi removido.
}

// Mostra todos os elementos da fila.
void listarItens(Fila *fila) {
    No *atual = fila->inicio;       // Começa a percorrer pelo primeiro elemento.

    printf("\n========== ITENS DA FILA ==========\n"); // Título da listagem.

    if (estaVazia(fila)) {          // Verifica se a fila está vazia.
        printf("Nenhum item cadastrado.\n"); // Mostra a mensagem de fila vazia.
    } else {                        // Executa quando existem elementos.
        printf("Inicio -> ");       // Identifica o início da fila.

        while (atual != NULL) {     // Percorre todos os elementos.
            printf("[%d]", atual->dado); // Mostra o valor do elemento.

            atual = atual->proximo; // Avança para o próximo elemento.

            if (atual != NULL) {    // Verifica se ainda existe outro elemento.
                printf(" -> ");     // Desenha a ligação entre os elementos.
            }
        }

        printf(" -> NULL\n");       // Indica o final da fila.
    }

    printf("===================================\n"); // Fecha a listagem.
}

// Libera todos os elementos restantes da fila.
void liberarFila(Fila *fila) {
    while (!estaVazia(fila)) {      // Repete enquanto existirem elementos.
        No *temporario = fila->inicio; // Guarda o primeiro elemento.
        fila->inicio = temporario->proximo; // Avança para o próximo elemento.
        free(temporario);            // Libera a memória do elemento anterior.
    }

    fila->fim = NULL;                // Deixa o ponteiro final vazio.
}

// Executa o programa principal.
int main() {
    Fila fila;                      // Cria uma variável para armazenar a fila.
    int opcao;                      // Armazena a opção escolhida pelo usuário.
    int valor;                      // Armazena o valor que será adicionado.

    inicializarFila(&fila);         // Inicializa a fila antes de utilizá-la.

    do {                            // Repete o menu até o usuário escolher sair.

        listarItens(&fila);         // Mostra os itens antes das opções do menu.

        printf("\n========== MENU PRINCIPAL ==========\n"); // Apresenta o menu.
        printf("1 - Adicionar item\n"); // Opção para inserir um elemento.
        printf("2 - Remover item\n");   // Opção para retirar o primeiro elemento.
        printf("0 - Sair\n");          // Opção para encerrar o programa.
        printf("Escolha uma opcao: "); // Solicita a escolha do usuário.

        if (scanf("%d", &opcao) != 1) { // Verifica se a entrada é um número.
            printf("\nEntrada invalida!\n"); // Informa o erro.
            liberarFila(&fila);       // Libera a memória antes de sair.
            return 1;                 // Encerra o programa com erro.
        }

        switch (opcao) {             // Analisa a opção escolhida.

            case 1:                  // Executa a opção de adicionar.
                printf("\nDigite o valor do item: "); // Solicita um valor.

                if (scanf("%d", &valor) != 1) { // Verifica se o valor é válido.
                    printf("\nValor invalido!\n"); // Informa o erro.
                    liberarFila(&fila); // Libera a memória utilizada.
                    return 1;          // Encerra o programa.
                }

                adicionarItem(&fila, valor); // Adiciona o valor na fila.
                break;                // Finaliza esta opção.

            case 2:                  // Executa a opção de remover.
                removerItem(&fila);  // Remove o primeiro elemento.
                break;                // Finaliza esta opção.

            case 0:                  // Executa a opção de sair.
                printf("\nEncerrando o programa...\n"); // Informa a saída.
                break;                // Finaliza esta opção.

            default:                 // Executa quando a opção é inválida.
                printf("\nOpcao invalida! Tente novamente.\n"); // Mostra o erro.
        }

    } while (opcao != 0);             // Continua enquanto a opção não for zero.

    liberarFila(&fila);              // Libera a memória antes de encerrar.

    printf("Memoria liberada com sucesso!\n"); // Confirma a limpeza da fila.

    return 0;                        // Encerra o programa corretamente.
}
