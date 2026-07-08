#ifndef JOGO_H
#define JOGO_H

#define TAMANHO_HASH 10
#define TAMANHO_TEXTO 30

struct NoPalavra {
    char palavra[TAMANHO_TEXTO]; 
    char dica[TAMANHO_TEXTO]; 
    struct NoPalavra* proximo;
};

struct Categoria {
    struct NoPalavra* primeiras_palavras;
    int ativa;
};

/* Assinaturas das Funções */
void inicializar_tabela(struct Categoria tabela[], int i);
int calcular_hash_recursivo(const char* dica, int i, int soma);
void inserir_com_dica(struct Categoria tabela[], const char* dica, const char* palavra);
void inicializar_tracinhos(char* palavra_descoberta, int i, int limite);
void exibir_palavra(const char* palavra, int i);
void limpar_buffer(void);
int verificar_chute(const char* secreta, char* descoberta, char chute, int i, int* restantes);
int loop_rodada(const char* secreta, char* descoberta, int* vidas);
int jogar_rodada(const char* palavra_secreta, const char* dica, int* vidas_atuais);
int contar_palavras(struct NoPalavra* atual);
struct NoPalavra* obter_no(struct NoPalavra* atual, int pulos_restantes);
int sortear_indice_ativo(struct Categoria tabela[]);
void liberar_lista(struct NoPalavra* atual);
void liberar_tabela(struct Categoria tabela[], int i);
void loop_maratona(struct Categoria tabela[], int* vidas, int* ganhas);

#endif /* JOGO_H */