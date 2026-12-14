#include <stdio.h>
#include <stdlib.h>

typedef struct No {  
    int dado; 
    struct No *proximo;
} No;
int main() {  
    No *novo = (No *) malloc(sizeof(No)); 
    if (novo == NULL) {  
        printf("Erro ao alocar memoria!\n");
        return 1;    }
    novo->dado = 10;  
    novo->proximo = NULL;
    printf("Valor armazenado: %d\n", novo->dado); 
    if (novo->proximo == NULL) {
        printf("Proximo elemento: NULL\n");    }
    free(novo); 
    return 0;    }
