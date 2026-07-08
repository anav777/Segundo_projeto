#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "jogo.h"

int main(void) {
    struct Categoria tabela_hash[TAMANHO_HASH];
    int vidas = 6;
    int palavras_ganhas = 0;

    srand((unsigned int)time(NULL));

    inicializar_tabela(tabela_hash, 0);

    // FRUTA
    inserir_com_dica(tabela_hash, "FRUTA", "UVA");
    inserir_com_dica(tabela_hash, "FRUTA", "MELANCIA");
    inserir_com_dica(tabela_hash, "FRUTA", "LARANJA");
    inserir_com_dica(tabela_hash, "FRUTA", "KIWI");
    inserir_com_dica(tabela_hash, "FRUTA", "ACEROLA");

    // ANIMAL
    inserir_com_dica(tabela_hash, "ANIMAL", "GIRAFA");
    inserir_com_dica(tabela_hash, "ANIMAL", "JACARE");
    inserir_com_dica(tabela_hash, "ANIMAL", "TARTARUGA");
    inserir_com_dica(tabela_hash, "ANIMAL", "LEOPARDO");
    inserir_com_dica(tabela_hash, "ANIMAL", "PINGUIM");

    // PROFISSAO
    inserir_com_dica(tabela_hash, "PROFISSAO", "ENGENHEIRO");
    inserir_com_dica(tabela_hash, "PROFISSAO", "PROFESSOR");
    inserir_com_dica(tabela_hash, "PROFISSAO", "BOMBEIRO");
    inserir_com_dica(tabela_hash, "PROFISSAO", "ARQUITETO");
    inserir_com_dica(tabela_hash, "PROFISSAO", "ENFERMEIRO");

    // ESPORTE
    inserir_com_dica(tabela_hash, "ESPORTE", "VOLEI");
    inserir_com_dica(tabela_hash, "ESPORTE", "NATACAO");
    inserir_com_dica(tabela_hash, "ESPORTE", "HANDEBOL");
    inserir_com_dica(tabela_hash, "ESPORTE", "CICLISMO");
    inserir_com_dica(tabela_hash, "ESPORTE", "TENIS");

    // INSTRUMENTO
    inserir_com_dica(tabela_hash, "INSTRUMENTO", "VIOLINO");
    inserir_com_dica(tabela_hash, "INSTRUMENTO", "PIANO");
    inserir_com_dica(tabela_hash, "INSTRUMENTO", "BATERIA");
    inserir_com_dica(tabela_hash, "INSTRUMENTO", "FLAUTA");
    inserir_com_dica(tabela_hash, "INSTRUMENTO", "SAXOFONE");

    // FLOR
    inserir_com_dica(tabela_hash, "FLOR", "ROSA");
    inserir_com_dica(tabela_hash, "FLOR", "ORQUIDEA");
    inserir_com_dica(tabela_hash, "FLOR", "VIOLETA");
    inserir_com_dica(tabela_hash, "FLOR", "HIBISCO");
    inserir_com_dica(tabela_hash, "FLOR", "JASMIM");

    // COR
    inserir_com_dica(tabela_hash, "COR", "AMARELO");
    inserir_com_dica(tabela_hash, "COR", "VERMELHO");
    inserir_com_dica(tabela_hash, "COR", "AZUL");
    inserir_com_dica(tabela_hash, "COR", "LARANJA");
    inserir_com_dica(tabela_hash, "COR", "VIOLETA");

    // PAIS
    inserir_com_dica(tabela_hash, "PAIS", "BRASIL");
    inserir_com_dica(tabela_hash, "PAIS", "ARGENTINA");
    inserir_com_dica(tabela_hash, "PAIS", "PORTUGAL");
    inserir_com_dica(tabela_hash, "PAIS", "CANADA");
    inserir_com_dica(tabela_hash, "PAIS", "JAPAO");

    // PLANETA
    inserir_com_dica(tabela_hash, "PLANETA", "MERCURIO");
    inserir_com_dica(tabela_hash, "PLANETA", "VENUS");
    inserir_com_dica(tabela_hash, "PLANETA", "MARTE");
    inserir_com_dica(tabela_hash, "PLANETA", "SATURNO");
    inserir_com_dica(tabela_hash, "PLANETA", "NETUNO");

    // COMIDA
    inserir_com_dica(tabela_hash, "COMIDA", "LASANHA");
    inserir_com_dica(tabela_hash, "COMIDA", "MACARRAO");
    inserir_com_dica(tabela_hash, "COMIDA", "HAMBURGUER");
    inserir_com_dica(tabela_hash, "COMIDA", "PIZZA");
    inserir_com_dica(tabela_hash, "COMIDA", "CUSCUZ");

    printf("=== MARATONA DE JOGO DA FORCA ===\n");
    printf("=== GANHE 10 RODADAS PARA VENCER A MARATONA ===\n");

    loop_maratona(tabela_hash, &vidas, &palavras_ganhas);

    liberar_tabela(tabela_hash, 0);
    
    return 0;
}