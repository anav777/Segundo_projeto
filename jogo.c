#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "jogo.h"

/* 1. Inicialização da Tabela Hash */
void inicializar_tabela(struct Categoria tabela[], int i) {
    if (i >= TAMANHO_HASH) return;
    tabela[i].ativa = 0;
    tabela[i].primeiras_palavras = NULL;
    inicializar_tabela(tabela, i + 1);
}

/* 2. Cálculo do Hash */
int calcular_hash_recursivo(const char* dica, int i, int soma) {
    if (dica[i] == '\0') return soma % TAMANHO_HASH;
    return calcular_hash_recursivo(dica, i + 1, soma + dica[i]);
}

void inserir_com_dica(struct Categoria tabela[], const char* dica, const char* palavra) {
    int indice = calcular_hash_recursivo(dica, 0, 0);
    struct NoPalavra* novo_no = (struct NoPalavra*)malloc(sizeof(struct NoPalavra));
    if (novo_no == NULL) {
        printf("Erro de alocacao.\n");
        exit(1);
    }
    strcpy(novo_no->palavra, palavra);
    strcpy(novo_no->dica, dica); 
    
    if (!tabela[indice].ativa) {
        tabela[indice].ativa = 1;
    }
    novo_no->proximo = tabela[indice].primeiras_palavras;
    tabela[indice].primeiras_palavras = novo_no;
}

/* 3. Inicializa os tracinhos '_' da palavra */
void inicializar_tracinhos(char* palavra_descoberta, int i, int limite) {
    if (i >= limite) {
        palavra_descoberta[i] = '\0';
        return;
    }
    palavra_descoberta[i] = '_';
    inicializar_tracinhos(palavra_descoberta, i + 1, limite);
}

/* 4. Exibe as letras descobertas espaçadas */
void exibir_palavra(const char* palavra, int i) {
    if (palavra[i] == '\0') {
        printf("\n");
        return;
    }
    printf("%c ", palavra[i]);
    exibir_palavra(palavra, i + 1);
}

/* 5. Limpeza do Buffer do teclado */
void limpar_buffer(void) {
    if (getchar() == '\n') return;
    limpar_buffer();
}

/* 6. Verifica o chute e atualiza letras restantes */
int verificar_chute(const char* secreta, char* descoberta, char chute, int i, int* restantes) {
    int acertou_aqui = 0;
    if (secreta[i] == '\0') return 0;

    if (secreta[i] == chute && descoberta[i] == '_') {
        descoberta[i] = chute;
        (*restantes)--;
        acertou_aqui = 1;
    }
    return acertou_aqui | verificar_chute(secreta, descoberta, chute, i + 1, restantes);
}

/* 7. O Loop da Rodada de chutes do jogador */
int loop_rodada(const char* secreta, char* descoberta, int* vidas) {
    char chute;
    int acertou;

    if (*vidas <= 0) return 0;
    if (strcmp(secreta, descoberta) == 0) return 1;

    printf("Palavra: ");
    exibir_palavra(descoberta, 0);
    printf("Vidas restantes: %d\n", *vidas);
    
    printf("Digite uma letra: ");
    scanf("%c", &chute);
    limpar_buffer();
    chute = (char)toupper((unsigned char)chute);

    int temporario_restantes = 1; 
    acertou = verificar_chute(secreta, descoberta, chute, 0, &temporario_restantes);

    if (!acertou) {
        (*vidas)--;
        printf("\n-> Letra incorreta!\n\n");
    } else {
        printf("\n-> Voce acertou uma letra!\n\n");
    }

    return loop_rodada(secreta, descoberta, vidas);
}

int jogar_rodada(const char* palavra_secreta, const char* dica, int* vidas_atuais) {
    char palavra_descoberta[TAMANHO_TEXTO];
    
    printf("\n===================================\n");
    printf("CATEGORIA / DICA: %s\n", dica);
    printf("===================================\n");

    inicializar_tracinhos(palavra_descoberta, 0, (int)strlen(palavra_secreta));

    if (loop_rodada(palavra_secreta, palavra_descoberta, vidas_atuais)) {
        printf("[ACERTOU] Voce descobriu a palavra: %s\n", palavra_secreta);
        return 1;
    }
    return 0;
}

/* 8. Conta os nós da Lista Encadeada */
int contar_palavras(struct NoPalavra* atual) {
    if (atual == NULL) return 0;
    return 1 + contar_palavras(atual->proximo);
}

/* 9. Avança na lista encadeada até o índice sorteado */
struct NoPalavra* obter_no(struct NoPalavra* atual, int pulos_restantes) {
    if (pulos_restantes <= 0 || atual == NULL) return atual;
    return obter_no(atual->proximo, pulos_restantes - 1);
}

/* 10. Encontra um índice de categoria ativa */
int sortear_indice_ativo(struct Categoria tabela[]) {
    int indice = rand() % TAMANHO_HASH;
    if (tabela[indice].ativa) return indice;
    return sortear_indice_ativo(tabela);
}

/* 11. Liberação dos nós de uma sublista encadeada */
void liberar_lista(struct NoPalavra* atual) {
    if (atual == NULL) return;
    liberar_lista(atual->proximo);
    free(atual);
}

/* 12. Varre o vetor da tabela hash para liberar memória */
void liberar_tabela(struct Categoria tabela[], int i) {
    if (i >= TAMANHO_HASH) return;
    if (tabela[i].ativa) {
        liberar_lista(tabela[i].primeiras_palavras);
        tabela[i].ativa = 0;
    }
    liberar_tabela(tabela, i + 1);
}

/* 13. RECURSÃO: O Loop da Maratona de palavras */
void loop_maratona(struct Categoria tabela[], int* vidas, int* ganhas) {
    int indice_sorteado, contagem, escolha;
    struct NoPalavra* no_palavra;
    
    if (*vidas <= 0) {
        printf("\n[GAME OVER] Suas vidas acabaram.\n");
        printf("Total de palavras acertadas: %d\n", *ganhas);
        return;
    }
    if (*ganhas == 10) {
        printf("\n[PARABENS] Voce venceu a maratona acertando %d palavras!\n", *ganhas);
        return;
    }

    indice_sorteado = sortear_indice_ativo(tabela);
    contagem = contar_palavras(tabela[indice_sorteado].primeiras_palavras);
    escolha = rand() % contagem;
    
    no_palavra = obter_no(tabela[indice_sorteado].primeiras_palavras, escolha);

    if (jogar_rodada(no_palavra->palavra, no_palavra->dica, vidas)) {
        (*ganhas)++;
        printf("\n--- AVANCANDO PARA A PROXIMA PALAVRA... ---\n");
    } else {
        printf("Palavra final: %s\n", no_palavra->palavra);
        *vidas = 0; 
    }

    loop_maratona(tabela, vidas, ganhas);
}
