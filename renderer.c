//Código responsável pela renderização gráfica do jogo usando Allegro 5
//Autor: Bernardo de Souza Cordeiro
//Data[ultima modificação]: 06/12/2025
#include "renderer.h"
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_acodec.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h> 
#include <stdbool.h> 
#include "constants.h"
#include "utils.h"
extern const char *texto_digitado0,* texto_digitado1, *texto_digitado2, *texto_digitado3, *texto_digitado4,*texto_digitado5 ,*texto_digitado6;
extern const char* texto_digitado7, *texto_digitado8, *texto_digitado9, *texto_digitado10, *texto_digitado11, *texto_morte;
extern const char* texto_digitado12, *texto_digitado13, *texto_digitado14, *texto_digitado15, *texto_digitado16, *texto_digitado17;
extern const char* texto_digitado18, *texto_digitado19, *texto_digitado20, *texto_digitado21, *texto_digitado22, *texto_digitado23;
extern const char* texto_digitado24, *texto_digitado25, *texto_digitado26, *texto_digitado27, *texto_digitado28, *texto_digitado29;
extern const char* texto_digitado30, *texto_digitado31, *texto_digitado32, *texto_digitado33, *texto_digitado34, *texto_digitado35;
extern const char* texto_digitado36;
extern const char* texto_digitado37;
extern int letras_mostradas;
int ref = 0, ref_array[]={0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19};
void DrawScaledText(ALLEGRO_FONT* font, ALLEGRO_COLOR color, float x, float y,float xscale, float yscale, int alignment,const char* text) {
  ALLEGRO_TRANSFORM transform;
  al_identity_transform(&transform);   
  al_scale_transform(&transform, xscale,yscale);   
  al_use_transform(&transform);   
  al_draw_text(font, color, x, y, alignment, text);
  al_identity_transform(&transform);
  al_use_transform(&transform);  
}
 
void background_selection(Renderer* renderer) { 
  if(renderer->aux == 0){
    renderer->background = al_load_bitmap("Menu_game.png");
    if (!renderer->background) {
      renderer->background = al_load_bitmap("Background/Menu_game.png");
    }
    if (!renderer->background) {
      fprintf(stderr, "Aviso: nao foi possivel carregar Menu_game.png. Usando cor solida.\n");
    }
  }else if(renderer->aux == 1){
    renderer->background = al_load_bitmap("mister_1.png");
    if (!renderer->background) {
      renderer->background = al_load_bitmap("Background/mister_1.png");
    }
    if (!renderer->background) {
      fprintf(stderr, "Aviso: nao foi possivel carregar mister_1.png. Usando cor solida.\n");
    } 
  }else if(renderer->aux == 3){
    renderer->background = al_load_bitmap("Heroi_Tela.png");
    if (!renderer->background) {
      renderer->background = al_load_bitmap("Background/Heroi_Tela.png");
    }
    if (!renderer->background) {
      fprintf(stderr, "Aviso: nao foi possivel carregar Heroi_Tela.png. Usando cor solida.\n");
    }
  }else if(renderer->aux == 4 || renderer->aux == 6){
    renderer->background = al_load_bitmap("Parede.png");                        
    if (!renderer->background) {
      renderer->background = al_load_bitmap("Background/Parede.png");
    }
    if (!renderer->background) {
      fprintf(stderr, "Aviso: nao foi possivel carregar Parede.png. Usando cor solida.\n");
    }
  }else if(renderer->aux == 5){  
    renderer->background = al_load_bitmap("Controles.png");                        
    if (!renderer->background) {
      renderer->background = al_load_bitmap("Background/Controles.png");
    }
    if (!renderer->background) {
      fprintf(stderr, "Aviso: nao foi possivel carregar Controles.png. Usando cor solida.\n");
    } 
  }else if(renderer->aux >= 6 && renderer->aux <= 11){
    renderer->background = al_load_bitmap("mister_2.png");                        
    if (!renderer->background) {
      renderer->background = al_load_bitmap("Background/mister_2.png");
    }
    if (!renderer->background) {
      fprintf(stderr, "Aviso: nao foi possivel carregar mister_2.png. Usando cor solida.\n");
    }
  }else if((renderer->aux >= 14 && renderer->aux <= 27)){
    renderer->background = al_load_bitmap("Pca7.png");                        
    if (!renderer->background) {
      renderer->background = al_load_bitmap("Background/Pca7.png");
    }
    if (!renderer->background) {
      fprintf(stderr, "Aviso: nao foi possivel carregar Pca7.png. Usando cor solida.\n");
    }
  }else if(renderer->aux >= 28){
    renderer->background = al_load_bitmap("mister_2.png");                        
    if (!renderer->background) {
      renderer->background = al_load_bitmap("Background/mister_2.png");
    }
    if (!renderer->background) {
      fprintf(stderr, "Aviso: nao foi possivel carregar mister_2.png. Usando cor solida.\n");
    }
  }
}
void CarregarInimigos(Inimigo* inimigos, int* total_inimigos) { 

    // 1. Tavas (Fraco)
    strcpy(inimigos[0].nome, "Tavas");
    inimigos[0].tipo = FRACO;
    inimigos[0].Inimigo_sprite = al_load_bitmap("Personagens/Tavas_Parado.png");
    inimigos[0].vida_max = 30;
    inimigos[0].vida = 30;
    inimigos[0].escudo_max = 12;
    inimigos[0].escudo = 6;
    inimigos[0].dano_round = 6;
    inimigos[0].escudo_round = 4;
    inimigos[0].estado_ciclo = 0;
    inimigos[0].colunas_sprite = 2;
    inimigos[0].linhas_sprite = 4;
    inimigos[0].frame_delay = 0.25;
    inimigos[0].total_frames_in_line = 8;
    if(!inimigos[0].Inimigo_sprite) {
        fprintf(stderr, "Erro ao carregar sprite do inimigo Tavas. Caminho: %s\n", "Personagens/Tavas_Parado.png");
        exit(1);
    }

    // 2. Acid Nukita (Fraco)
    strcpy(inimigos[1].nome, "Acid Nukita");
    inimigos[1].tipo = FRACO;
    inimigos[1].Inimigo_sprite = al_load_bitmap("Personagens/Nucita.png");
    inimigos[1].vida_max = 35;
    inimigos[1].vida = 35;
    inimigos[1].escudo_max = 12;
    inimigos[1].escudo = 6;
    inimigos[1].dano_round = 8;
    inimigos[1].escudo_round = 7;
    inimigos[1].estado_ciclo = 0;
    inimigos[1].colunas_sprite = 3;
    inimigos[1].linhas_sprite = 3;
    inimigos[1].frame_delay = 0.50;
    inimigos[1].total_frames_in_line = 3;
    if(!inimigos[1].Inimigo_sprite) {
        fprintf(stderr, "Erro ao carregar sprite do inimigo Acid Nukita. Caminho: %s\n", "Personagens/Nucita.png");
        exit(1);
    }

    // 3. Icarox (Forte)
    strcpy(inimigos[2].nome, "Icarox");
    inimigos[2].tipo = FORTE;
    inimigos[2].Inimigo_sprite = al_load_bitmap("Personagens/Icarox.png");
    inimigos[2].vida_max = 75;
    inimigos[2].vida = 60;
    inimigos[2].escudo_max = 25;
    inimigos[2].escudo = 20;
    inimigos[2].dano_round = 25;
    inimigos[2].escudo_round = 12;
    inimigos[2].estado_ciclo = 0;
    inimigos[2].colunas_sprite = 3;
    inimigos[2].linhas_sprite = 3;
    inimigos[2].frame_delay = 0.50;
    inimigos[2].total_frames_in_line = 3;
    if(!inimigos[2].Inimigo_sprite) {
        fprintf(stderr, "Erro ao carregar sprite do inimigo Icarox. Caminho: %s\n", "Personagens/Icarox.png");
        exit(1);
    }

    // 4. Miss Wolf (Forte)
    strcpy(inimigos[3].nome, "Miss Wolf");
    inimigos[3].tipo = FORTE;
    inimigos[3].Inimigo_sprite = al_load_bitmap("Personagens/Miss_Wolf.png");
    inimigos[3].vida_max = 65;
    inimigos[3].vida = 65;
    inimigos[3].escudo_max = 25;
    inimigos[3].escudo = 18;
    inimigos[3].dano_round = 27;
    inimigos[3].escudo_round = 14;
    inimigos[3].estado_ciclo = 0;
    inimigos[3].colunas_sprite = 4;
    inimigos[3].linhas_sprite = 3;
    inimigos[3].frame_delay = 0.4;
    inimigos[3].total_frames_in_line = 4;
    if(!inimigos[3].Inimigo_sprite) {
        fprintf(stderr, "Erro ao carregar sprite do inimigo Miss Wolf. Caminho: %s\n", "Personagens/Miss_Wolf.png");
        exit(1);
    }

    // 5. Lord Raahl (Forte)
    strcpy(inimigos[4].nome, "Lord Raahl");
    inimigos[4].tipo = FORTE;
    inimigos[4].Inimigo_sprite = al_load_bitmap("Personagens/Lord_Raahl.png");
    inimigos[4].vida_max = 120;
    inimigos[4].vida = 120;
    inimigos[4].escudo_max = 40;
    inimigos[4].escudo = 40;
    inimigos[4].dano_round = 30;
    inimigos[4].escudo_round = 20;
    inimigos[4].estado_ciclo = 0;
    inimigos[4].colunas_sprite = 3;
    inimigos[4].linhas_sprite = 3;
    inimigos[4].frame_delay = 0.4;
    inimigos[4].total_frames_in_line = 9;
    if(!inimigos[4].Inimigo_sprite) {
        fprintf(stderr, "Erro ao carregar sprite do inimigo Lord Raahl. Caminho: %s\n", "Personagens/Lord_Raahl.png");
        exit(1);
    }

    // 6. Metalina  
    //Usa para a cena final do jogo
    strcpy(inimigos[5].nome, "Metalina");
    inimigos[5].tipo = FORTE;
    inimigos[5].Inimigo_sprite = al_load_bitmap("Personagens/Metalina.png");
    inimigos[5].vida_max = 55;
    inimigos[5].vida = 55;
    inimigos[5].escudo_max = 22;
    inimigos[5].escudo = 11;
    inimigos[5].dano_round = 15;
    inimigos[5].escudo_round = 11;
    inimigos[5].estado_ciclo = 0;
    inimigos[5].colunas_sprite = 4;
    inimigos[5].linhas_sprite = 2;
    inimigos[5].frame_delay = 0.50;
    inimigos[5].total_frames_in_line = 8;
    if(!inimigos[5].Inimigo_sprite) {
        fprintf(stderr, "Erro ao carregar sprite do inimigo Metalina. Caminho: %s\n", "Personagens/Metalina.png");
        exit(1);
    }

    // Inicialização comum para todos
    for (int i = 0; i < *total_inimigos; i++) {
        inimigos[i].pontos_combinados = inimigos[i].vida + inimigos[i].escudo;
        if (inimigos[i].Inimigo_sprite && inimigos[i].colunas_sprite > 0 && inimigos[i].linhas_sprite > 0) {
            inimigos[i].frame_width = al_get_bitmap_width(inimigos[i].Inimigo_sprite) / inimigos[i].colunas_sprite;
            inimigos[i].frame_height = al_get_bitmap_height(inimigos[i].Inimigo_sprite) / inimigos[i].linhas_sprite;
        } else {
            inimigos[i].frame_width = 64;
            inimigos[i].frame_height = 64;
        }
        inimigos[i].current_frame = 0;
        inimigos[i].frame_line = 0;
        inimigos[i].last_frame_time = al_get_time();
        inimigos[i].tempo_morte = 0.0;
        strcpy(inimigos[i].ultima_acao, "");
        inimigos[i].valor_acao = 0;
        inimigos[i].tempo_acao = 0.0;
        inimigos[i].tempo_limpa_acao = 0.0;
    }
    // Inicialização comum para todos
    for (int i = 0; i < *total_inimigos; i++) {
        inimigos[i].pontos_combinados = inimigos[i].vida + inimigos[i].escudo;
        if (inimigos[i].Inimigo_sprite && inimigos[i].colunas_sprite > 0 && inimigos[i].linhas_sprite > 0) {
            inimigos[i].frame_width = al_get_bitmap_width(inimigos[i].Inimigo_sprite) / inimigos[i].colunas_sprite;
            inimigos[i].frame_height = al_get_bitmap_height(inimigos[i].Inimigo_sprite) / inimigos[i].linhas_sprite;
        } else {
            inimigos[i].frame_width = 64;
            inimigos[i].frame_height = 64;
        }
        inimigos[i].current_frame = 0;
        inimigos[i].frame_line = 0;
        inimigos[i].last_frame_time = al_get_time();
        inimigos[i].tempo_morte = 0.0;
        strcpy(inimigos[i].ultima_acao, "");
        inimigos[i].valor_acao = 0;
        inimigos[i].tempo_acao = 0.0;
        inimigos[i].tempo_limpa_acao = 0.0;
    }
}
void LoadCards(Carta* deck_completo, int total_cartas) {  
    int contador_cartas = 0; 
    
    // --- Carregamento das 10 Cartas de Ataque ---
    
    // Carta de Ataque 1
    if (contador_cartas < total_cartas) { // Verifica limite
        deck_completo[contador_cartas].imagem_carta = al_load_bitmap("Cartas/Cartas_Ataque/Ataque_dilacerado.png");
        strcpy(deck_completo[contador_cartas].nome, "Dilacerado");
        deck_completo[contador_cartas].custo_energia = 1;
        deck_completo[contador_cartas].tipo = ATAQUE;
        deck_completo[contador_cartas].dano = 5;
        deck_completo[contador_cartas].defesa = 0;
        deck_completo[contador_cartas].carta_id = contador_cartas; // Atribui ID único
        contador_cartas++;
    }
    // Carta de Ataque 2
    if (contador_cartas < total_cartas) { // Verifica limite
        deck_completo[contador_cartas].imagem_carta = al_load_bitmap("Cartas/Cartas_Ataque/Ataque_Urso.png");
        strcpy(deck_completo[contador_cartas].nome, "Golpe de Urso");
        deck_completo[contador_cartas].custo_energia = 3;
        deck_completo[contador_cartas].tipo = ATAQUE;
        deck_completo[contador_cartas].dano = 30;
        deck_completo[contador_cartas].defesa = 0;
        deck_completo[contador_cartas].carta_id = contador_cartas; // Atribui ID único
        contador_cartas++;
    }
    // Carta de Ataque 3
    if (contador_cartas < total_cartas) { // Verifica limite
        deck_completo[contador_cartas].imagem_carta = al_load_bitmap("Cartas/Cartas_Ataque/Ataque_Investida.png");
        strcpy(deck_completo[contador_cartas].nome, "Investida Metálica");
        deck_completo[contador_cartas].custo_energia = 1;
        deck_completo[contador_cartas].tipo = ATAQUE;
        deck_completo[contador_cartas].dano = 5;
        deck_completo[contador_cartas].defesa = 0;
        deck_completo[contador_cartas].carta_id = contador_cartas; // Atribui ID único
        contador_cartas++;
    }
    // Carta de Ataque 4
    if (contador_cartas < total_cartas) { // Verifica limite
        deck_completo[contador_cartas].imagem_carta = al_load_bitmap("Cartas/Cartas_Ataque/Ataque_Solo.png");
        strcpy(deck_completo[contador_cartas].nome, "Solo devastador");
        deck_completo[contador_cartas].custo_energia = 3;
        deck_completo[contador_cartas].tipo = ATAQUE;
        deck_completo[contador_cartas].dano = 25;
        deck_completo[contador_cartas].defesa = 0;
        deck_completo[contador_cartas].carta_id = contador_cartas; // Atribui ID único
        contador_cartas++;
    }
    // Carta de Ataque 5
    if (contador_cartas < total_cartas) { // Verifica limite
        deck_completo[contador_cartas].imagem_carta = al_load_bitmap("Cartas/Cartas_Ataque/Ataque_Morcego.png");
        strcpy(deck_completo[contador_cartas].nome, "Golpe de Morcego");
        deck_completo[contador_cartas].custo_energia = 0;
        deck_completo[contador_cartas].tipo = ATAQUE;
        deck_completo[contador_cartas].dano = 4;
        deck_completo[contador_cartas].defesa = 0;
        deck_completo[contador_cartas].carta_id = contador_cartas; // Atribui ID único
        contador_cartas++;
    }
    //carta de Ataque 6
    if (contador_cartas < total_cartas) { // Verifica limite
        deck_completo[contador_cartas].imagem_carta = al_load_bitmap("Cartas/Cartas_Ataque/Ataque_Grito.png");
        strcpy(deck_completo[contador_cartas].nome, "Grito do Metal");
        deck_completo[contador_cartas].custo_energia = 1;
        deck_completo[contador_cartas].tipo = ATAQUE;   
        deck_completo[contador_cartas].dano = 8;
        deck_completo[contador_cartas].defesa = 0;
        deck_completo[contador_cartas].carta_id = contador_cartas; // Atribui ID único
        contador_cartas++;
    }
    // Carta de Ataque 7
    if (contador_cartas < total_cartas) { // Verifica limite
        deck_completo[contador_cartas].imagem_carta = al_load_bitmap("Cartas/Cartas_Ataque/Ataque_graves.png");
        strcpy(deck_completo[contador_cartas].nome, "Explosão de graves");
        deck_completo[contador_cartas].custo_energia = 2;
        deck_completo[contador_cartas].tipo =   ATAQUE;
        deck_completo[contador_cartas].dano = 15;
        deck_completo[contador_cartas].defesa = 0;
        deck_completo[contador_cartas].carta_id = contador_cartas; // Atribui ID único
        contador_cartas++;
    }
    // Carta de Ataque 8
    if (contador_cartas < total_cartas) { // Verifica limite
        deck_completo[contador_cartas].imagem_carta = al_load_bitmap("Cartas/Cartas_Ataque/Ataque_Corrente.png");
        strcpy(deck_completo[contador_cartas].nome, "Golpe de corrente");
        deck_completo[contador_cartas].custo_energia = 2;
        deck_completo[contador_cartas].tipo = ATAQUE;
        deck_completo[contador_cartas].dano = 14;
        deck_completo[contador_cartas].defesa = 0;
        deck_completo[contador_cartas].carta_id = contador_cartas; // Atribui ID único
        contador_cartas++;
    }
    // Carta de Ataque 9
    if (contador_cartas < total_cartas) { // Verifica limite
        deck_completo[contador_cartas].imagem_carta = al_load_bitmap("Cartas/Cartas_Ataque/Ataque_Bateria.png");
        strcpy(deck_completo[contador_cartas].nome, "Pancada de bateria");
        deck_completo[contador_cartas].custo_energia = 2;
        deck_completo[contador_cartas].tipo = ATAQUE;
        deck_completo[contador_cartas].dano = 10;
        deck_completo[contador_cartas].defesa = 0;
        deck_completo[contador_cartas].carta_id = contador_cartas; // Atribui ID único
        contador_cartas++;
    }
    // Cartas de Ataque 10
    if (contador_cartas < total_cartas) { // Verifica limite
        deck_completo[contador_cartas].imagem_carta = al_load_bitmap("Cartas/Cartas_Ataque/Ataque_Lobo.png");
        strcpy(deck_completo[contador_cartas].nome, "Golpe de Lobo");
        deck_completo[contador_cartas].custo_energia = 2;
        deck_completo[contador_cartas].tipo = ATAQUE;
        deck_completo[contador_cartas].dano = 12;
        deck_completo[contador_cartas].defesa = 0;
        deck_completo[contador_cartas].carta_id = contador_cartas; // Atribui ID único
        contador_cartas++;
    }
    
    // --- Carregamento das 8 Cartas de Defesa ---
    
    // Carta de Defesa 1
    if (contador_cartas < total_cartas) { // Verifica limite
        deck_completo[contador_cartas].imagem_carta = al_load_bitmap("Cartas/Cartas_Defesa/Defesa_Lobo.png");
        strcpy(deck_completo[contador_cartas].nome, "Armadura de lobo");
        deck_completo[contador_cartas].custo_energia = 2;
        deck_completo[contador_cartas].tipo = DEFESA;
        deck_completo[contador_cartas].dano = 0;
        deck_completo[contador_cartas].defesa = 15;
        deck_completo[contador_cartas].carta_id = contador_cartas; // Atribui ID único
        contador_cartas++;
    }
    // Carta de Defesa 2
    if (contador_cartas < total_cartas) { // Verifica limite
        deck_completo[contador_cartas].imagem_carta = al_load_bitmap("Cartas/Cartas_Defesa/Defesa_Urso.png");
        strcpy(deck_completo[contador_cartas].nome, "Armadura de urso");
        deck_completo[contador_cartas].custo_energia = 3;
        deck_completo[contador_cartas].tipo = DEFESA;
        deck_completo[contador_cartas].dano = 0;
        deck_completo[contador_cartas].defesa = 30;
        deck_completo[contador_cartas].carta_id = contador_cartas; // Atribui ID único
        contador_cartas++;
    }
    // Carta de Defesa 3
    if (contador_cartas < total_cartas) { // Verifica limite
        deck_completo[contador_cartas].imagem_carta = al_load_bitmap("Cartas/Cartas_Defesa/Defesa_Morcego.png");
        strcpy(deck_completo[contador_cartas].nome, "Armadura de morcego");
        deck_completo[contador_cartas].custo_energia = 1;
        deck_completo[contador_cartas].tipo = DEFESA;
        deck_completo[contador_cartas].dano = 0;
        deck_completo[contador_cartas].defesa = 6;
        deck_completo[contador_cartas].carta_id = contador_cartas; // Atribui ID único
        contador_cartas++;
    }
    // Carta de Defesa 4
    if (contador_cartas < total_cartas) { // Verifica limite
        deck_completo[contador_cartas].imagem_carta = al_load_bitmap("Cartas/Cartas_Defesa/Defesa_Resistencia.png");
        strcpy(deck_completo[contador_cartas].nome, "Resistencia do metal");
        deck_completo[contador_cartas].custo_energia = 2;
        deck_completo[contador_cartas].tipo = DEFESA;
        deck_completo[contador_cartas].dano = 0;
        deck_completo[contador_cartas].defesa = 10; 
        deck_completo[contador_cartas].carta_id = contador_cartas; // Atribui ID único
        contador_cartas++;
    }
    // Carta de Defesa 5
    if (contador_cartas < total_cartas) { // Verifica limite
        deck_completo[contador_cartas].imagem_carta = al_load_bitmap("Cartas/Cartas_Defesa/Defesa_Perseveranca.png");
        strcpy(deck_completo[contador_cartas].nome, "Perseveranca");
        deck_completo[contador_cartas].custo_energia = 0;
        deck_completo[contador_cartas].tipo = DEFESA;
        deck_completo[contador_cartas].dano = 0;
        deck_completo[contador_cartas].defesa = 3;
        deck_completo[contador_cartas].carta_id = contador_cartas; // Atribui ID único
        contador_cartas++;
    }
    // Carta de Defesa 6
    if (contador_cartas < total_cartas) { // Verifica limite
        deck_completo[contador_cartas].imagem_carta = al_load_bitmap("Cartas/Cartas_Defesa/Defesa_Corrente.png");
        strcpy(deck_completo[contador_cartas].nome, "Bloqueio de corrente");
        deck_completo[contador_cartas].custo_energia = 1;
        deck_completo[contador_cartas].tipo = DEFESA;
        deck_completo[contador_cartas].dano = 0;
        deck_completo[contador_cartas].defesa = 9;
        deck_completo[contador_cartas].carta_id = contador_cartas; // Atribui ID único
        contador_cartas++;
    }
    // Carta de Defesa 7
    if (contador_cartas < total_cartas) { // Verifica limite
        deck_completo[contador_cartas].imagem_carta = al_load_bitmap("Cartas/Cartas_Defesa/Defesa_BarreiraSom.png");
        strcpy(deck_completo[contador_cartas].nome, "Barreira de som");
        deck_completo[contador_cartas].custo_energia = 1;
        deck_completo[contador_cartas].tipo = DEFESA;
        deck_completo[contador_cartas].dano = 0;
        deck_completo[contador_cartas].defesa = 7;
        deck_completo[contador_cartas].carta_id = contador_cartas; // Atribui ID único
        contador_cartas++;
    }
    // Carta de Defesa 8
    if (contador_cartas < total_cartas) { // Verifica limite
        deck_completo[contador_cartas].imagem_carta = al_load_bitmap("Cartas/Cartas_Defesa/Defesa_ArmaRock.png");
        strcpy(deck_completo[contador_cartas].nome, "Armadura do rock");
        deck_completo[contador_cartas].custo_energia = 2;
        deck_completo[contador_cartas].tipo = DEFESA;
        deck_completo[contador_cartas].dano = 0;
        deck_completo[contador_cartas].defesa = 14;
        deck_completo[contador_cartas].carta_id = contador_cartas; // Atribui ID único
        contador_cartas++;
    }
    
    // --- Carregamento das 2 Cartas Especiais ---
    // Carta Especial 1
    if (contador_cartas < total_cartas) { // Verifica limite
        deck_completo[contador_cartas].imagem_carta = al_load_bitmap("Cartas/Cartas_Especiais/Especial_Vida.png");
        strcpy(deck_completo[contador_cartas].nome, "Solo da vida");
        deck_completo[contador_cartas].custo_energia = 0;
        deck_completo[contador_cartas].tipo = ESPECIAL;
        deck_completo[contador_cartas].dano = 30;
        deck_completo[contador_cartas].defesa = 20;
        deck_completo[contador_cartas].carta_id = contador_cartas; // Atribui ID único
        contador_cartas++;
    }
    // Carta Especial 2
    if (contador_cartas < total_cartas) { // Verifica limite
        deck_completo[contador_cartas].imagem_carta = al_load_bitmap("Cartas/Cartas_Especiais/Especial_Rearranjo.png");
        strcpy(deck_completo[contador_cartas].nome, "Rearranjo caótico");
        deck_completo[contador_cartas].custo_energia = 0;
        deck_completo[contador_cartas].tipo = ESPECIAL;
        deck_completo[contador_cartas].dano = 0;
        deck_completo[contador_cartas].defesa = 0;
        deck_completo[contador_cartas].carta_id = contador_cartas; // Atribui ID único
        contador_cartas++;
    }
    for (int i = 0; i < contador_cartas; i++) {
        if (!deck_completo[i].imagem_carta) {
            fprintf(stderr, "Erro ao carregar imagem da carta: %s\n", deck_completo[i].nome);
        }
    }
}
void FillRenderer(Renderer* renderer, Jogador* player, Carta *carta) { 
    background_selection(renderer);  
    // Carrega a imagem do sprite do jogador
    player->Jogador_sprite = al_load_bitmap("Heroi_Parado.png"); 
    if (!player->Jogador_sprite) {
        player->Jogador_sprite = al_load_bitmap("Personagens/Heroi_Parado.png");
    }  
    // Carrega a imagem da parte de trás da carta
    renderer->carta_verso = al_load_bitmap("Carta_Virada.png");
    if (!renderer->carta_verso) {
        renderer->carta_verso = al_load_bitmap("Cartas/Carta_Virada.png");
    }
    LoadCards(carta, TOTAL_CARTAS);
    // Inicialização dos Parâmetros de Animação do Herói
    if (player->Jogador_sprite) {
        int sheet_width = al_get_bitmap_width(player->Jogador_sprite);
        int sheet_height = al_get_bitmap_height(player->Jogador_sprite);

        // O sprite sheet tem AGORA 3 COLUNAS e 4 LINHAS
        player->frame_width = sheet_width / 3; // <--- MUDANÇA AQUI: Divide por 3
        player->frame_height = sheet_height / 4; // <--- MUDANÇA AQUI: Divide por 4
        
        // Mantemos 12 frames no total para a animação completa
        player->current_frame = 0;
        player->frame_line = 0;             // Este campo pode ser ignorado se estiver animando todos os 12 frames
        player->last_frame_time = al_get_time();
        player->frame_delay = 0.2;          // Ajuste para a velocidade desejada
        player->total_frames_in_line = 12;  // <--- Conta 12 frames (3 colunas * 4 linhas)
    }

}

void RenderBackground(Renderer* renderer) {
    if (renderer->background) {
        int bw = al_get_bitmap_width(renderer->background);
        int bh = al_get_bitmap_height(renderer->background);
        al_draw_scaled_bitmap(renderer->background, 0, 0, bw, bh, 0, 0, DISPLAY_BUFFER_WIDTH, DISPLAY_BUFFER_HEIGHT, 0);
    } else {
        al_clear_to_color(al_map_rgb(0, 0, 0));
    }
}

void RenderTypedText(Renderer* renderer, const char* texto, int letras_mostradas, Inimigo* enemie, Jogador* player) {
    if (!texto) return; // Garante que há texto para desenhar

    char buffer[1024] = "";
    // Copia apenas as 'letras_mostradas'
    strncpy(buffer, texto, letras_mostradas);
    buffer[letras_mostradas] = '\0'; 
    
    ALLEGRO_COLOR semi_black = al_map_rgba(0, 0, 0, 128); // Cor preta com 50% de transparência
    ALLEGRO_COLOR all_black = al_map_rgba(0, 0, 0, 255); // Cor preta opaca
    
    // Variáveis de Estilo (coordenadas, cor do texto e max_width)
    int box_x1 = 0, box_y1 = 0, box_x2 = 0, box_y2 = 0;
    int text_x = 0, text_y = 0;
    int max_width = 0;
    ALLEGRO_COLOR text_color = al_map_rgb(220,20,60); // Padrão
    ALLEGRO_COLOR box_color = semi_black; // Padrão
    bool draw_box = true;
    
    // Lógica de Mapeamento de Estilo usando SWITCH
    switch (renderer->aux) {
        case 0: // Menu de Controles / Tela Inicial (all_black)
            box_x1 = 200; box_y1 = 530; box_x2 = 1850; box_y2 = 610;
            text_x = 570; text_y = 540;
            max_width = 2500;
            box_color = all_black;
            break;
            
        case 1: // Diálogos Iniciais (sem caixa)
        case 2:
            text_x = 100; text_y = 100;
            max_width = 2500;
            draw_box = true;
            break;
            
        case 3: // Diálogo Bernadeath 1 (Duas caixas, cor Vermelha)
            // Desenha a primeira caixa de fundo (principal)
            al_draw_filled_rectangle(90, 30, 1800, 150, semi_black);
            // Desenha a segunda caixa (abaixo)
            al_draw_filled_rectangle(90, 150, 900, 200, semi_black); 
            
            text_x = 100; text_y = 40;
            max_width = 2500;
            draw_box = true; // A caixa já foi desenhada acima
            break;
            
        case 4: // Diálogo Bernadeath 2 (Caixa maior, cor Vermelha)
            box_x1 = 90; box_y1 = 30; box_x2 = 1800; box_y2 = 350;
            text_x = 100; text_y = 40;
            max_width = 1700;
            draw_box = true;
            break;
            
        case 5: // Diálogo Off-screen (Sem caixa, cor Amarela)
            text_x = 1200; text_y = 1000; 
            max_width = 1700;
            text_color = al_map_rgb(255,255,0);
            draw_box = false;
            draw_box = true;
            break;
            
        case 6: // Diálogo Bernadeath 3 (Caixa muito grande, cor Vermelha)
            box_x1 = 90; box_y1 = 30; box_x2 = 1800; box_y2 = 500;
            text_x = 100; text_y = 40;
            max_width = 1700;
            draw_box = true;
            break;
            
        case 7: // Diálogo Tavas 1 (Caixa menor, cor Vermelha)
            box_x1 = 90; box_y1 = 30; box_x2 = 1400; box_y2 = 250;
            text_x = 100; text_y = 40;
            max_width = 1700;
            draw_box = true;
            break;
            
        case 8: // Diálogo Tavas 2 (Caixa lado direito, cor Branca)
            box_x1 = 900; box_y1 = 30; box_x2 = 1800; box_y2 = 350;
            text_x = 910; text_y = 40;
            max_width = 1700;
            text_color = al_map_rgb(255,255,255);
            draw_box = true;
            break;
            
        case 9: // Diálogo Bernadeath 4 (Caixa lado esquerdo, cor Amarela/Ouro)
            box_x1 = 90; box_y1 = 30; box_x2 = 800; box_y2 = 350;
            text_x = 100; text_y = 40;
            max_width = 1700;
            text_color = al_map_rgb(255,219,88);
            draw_box = true;
            break;
            
        case 10: // Diálogo Bernadeath 5 (Caixa lado esquerdo, cor Vermelha)
            box_x1 = 90; box_y1 = 30; box_x2 = 800; box_y2 = 350;
            text_x = 100; text_y = 40;
            max_width = 1700;
            draw_box = true;
            break;
        case 11: // Diálogo combate 1 (Caixa grande superior, cor Verde)
            box_x1 = 500; box_y1 = 30; box_x2 = 1200; box_y2 = 250;
            text_x = 510; text_y = 40;
            max_width = 1700;
            text_color = al_map_rgb(34,139,34);
            draw_box = true;
            break;
        case 12: // Diálogo combate 2 (Caixa grande superior, cor Verde)
             box_x1 = 530; box_y1 = 30; box_x2 = 1230; box_y2 = 250;
            text_x = 540; text_y = 40;
            max_width = 1700;
            text_color = al_map_rgb(34,139,34);
            draw_box = true;
            break;
        case 13: // Diálogo combate 3 (Caixa grande superior, cor Verde)
           box_x1 = 400; box_y1 = 30; box_x2 = 1400; box_y2 = 500;
            text_x = 410; text_y = 40;
            max_width = 900;
            text_color = al_map_rgb(34,139,34);
            draw_box = true;
            break;
        case 14: // Diálogo combate 4 (Caixa grande superior, cor Verde)
           box_x1 = 400; box_y1 = 30; box_x2 = 1400; box_y2 = 500;
            text_x = 410; text_y = 40;
            max_width = 900;
            text_color = al_map_rgb(34,139,34);
            draw_box = true;
            break;
        case 15: // Diálogo combate 5 (Caixa grande superior, cor Verde)
           box_x1 = 400; box_y1 = 30; box_x2 = 1400; box_y2 = 500;
            text_x = 410; text_y = 40;
            max_width = 900;
            text_color = al_map_rgb(34,139,34);
            draw_box = true;
            break;
        case 16: // Diálogo combate 6 (Caixa grande superior, cor Verde)
             box_x1 = 400; box_y1 = 30; box_x2 = 1400; box_y2 = 500;
            text_x = 410; text_y = 40;
            max_width = 900;
            text_color = al_map_rgb(34,139,34);
            draw_box = true;
            break;
        case 17: // Diálogo combate 7 (Caixa grande superior, cor Verde)
          box_x1 = 500; box_y1 = 30; box_x2 = 1400; box_y2 = 320;
            text_x = 510; text_y = 40;
            max_width = 1400;
            text_color = al_map_rgb(34,139,34);
            draw_box = true;
            break;
        case 19: // Diálogo combate 10 (Caixa grande superior, cor Verde)
             box_x1 = 530; box_y1 = 30; box_x2 = 1230; box_y2 = 250;
            text_x = 540; text_y = 40;
            max_width = 1700;
            text_color = al_map_rgb(34,139,34);
            draw_box = true;
            break;
        case 20: // Diálogo combate 9 (Caixa grande superior, cor Verde)
            box_x1 = 400; box_y1 = 30; box_x2 = 1400; box_y2 = 500;
            text_x = 410; text_y = 40;
            max_width = 900;    
            text_color = al_map_rgb(34,139,34);
            draw_box = true;
            break;
        case 21: // Diálogo combate 11 (Caixa grande superior, cor Verde)
             box_x1 = 400; box_y1 = 30; box_x2 = 1400; box_y2 = 500;
            text_x = 410; text_y = 40;
            max_width = 900;
            text_color = al_map_rgb(34,139,34);
            draw_box = true;
            break;
        case 22: // Diálogo combate 12 (Caixa grande superior, cor Verde)
             box_x1 = 400; box_y1 = 30; box_x2 = 1400; box_y2 = 500;
            text_x = 410; text_y = 40;
            max_width = 900;
            text_color = al_map_rgb(34,139,34);
            draw_box = true;
            break;
        case 23: // Diálogo combate 13 (Caixa grande superior, cor Verde)
             box_x1 = 400; box_y1 = 30; box_x2 = 1400; box_y2 = 500;
            text_x = 410; text_y = 40;
            max_width = 900;
            text_color = al_map_rgb(34,139,34);
            draw_box = true;
            break;
        case 24: // Diálogo combate 14 (Caixa grande superior, cor Verde)
            box_x1 = 500; box_y1 = 30; box_x2 = 1400; box_y2 = 320;
            text_x = 510; text_y = 40;
            max_width = 1400;
            text_color = al_map_rgb(34,139,34);
            draw_box = true;
            break;
        case 26: // Diálogo combate 15 (Caixa grande superior, cor Verde)
            box_x1 = 530; box_y1 = 30; box_x2 = 1230; box_y2 = 250;
            text_x = 540; text_y = 40;
            max_width = 1700;
            text_color = al_map_rgb(34,139,34);
            draw_box = true;
            break;
        case 27: // Diálogo combate 16 (Caixa grande superior, cor Verde)
             box_x1 = 400; box_y1 = 30; box_x2 = 1400; box_y2 = 500;
            text_x = 410; text_y = 40;
            max_width = 900;
            text_color = al_map_rgb(34,139,34);
            draw_box = true;
            break;
        case 28: // Diálogo combate 17 (Caixa grande superior, cor Verde)
                box_x1 = 400; box_y1 = 30; box_x2 = 1400; box_y2 = 500;
                text_x = 410; text_y = 40;
                max_width = 900;
                text_color = al_map_rgb(34,139,34);
                draw_box = true;
                break;
        case 29: // Diálogo combate 18 (Caixa grande superior, cor Verde)
                box_x1 = 400; box_y1 = 30; box_x2 = 1400; box_y2 = 500;
                text_x = 410; text_y = 40;
                max_width = 900;
                text_color = al_map_rgb(34,139,34);
                draw_box = true;
                break;
        case 30: // Diálogo combate 19 (Caixa grande superior, cor Verde)   
                box_x1 = 400; box_y1 = 30; box_x2 = 1400; box_y2 = 500;
                text_x = 410; text_y = 40;
                max_width = 900;
                text_color = al_map_rgb(34,139,34);
                draw_box = true;
                break;
        case 31: // Diálogo combate 20 (Caixa grande superior, cor Verde)   
         box_x1 = 500; box_y1 = 30; box_x2 = 1400; box_y2 = 320;
            text_x = 510; text_y = 40;
            max_width = 1400;
            text_color = al_map_rgb(34,139,34);
            draw_box = true;
                break;
        case 33: // Diálogo combate 21 (Caixa grande superior, cor Verde)   
            box_x1 = 530; box_y1 = 30; box_x2 = 1230; box_y2 = 250;
            text_x = 540; text_y = 40;
            max_width = 1700;
            text_color = al_map_rgb(34,139,34);
            draw_box = true;
            break;
        case 34: // Diálogo combate 22 (Caixa grande superior, cor Verde)   
             box_x1 = 400; box_y1 = 30; box_x2 = 1400; box_y2 = 500;
            text_x = 410; text_y = 40;
            max_width = 900;
            text_color = al_map_rgb(34,139,34);
            draw_box = true;
                break;
        case 35: // Diálogo combate 23 (Caixa grande superior, cor Verde)   
             box_x1 = 400; box_y1 = 30; box_x2 = 1400; box_y2 = 500;
            text_x = 410; text_y = 40;
            max_width = 900;
            text_color = al_map_rgb(34,139,34);
            draw_box = true;
                break;
        case 36: // Diálogo combate 24 (Caixa grande superior, cor Verde)   
             box_x1 = 500; box_y1 = 30; box_x2 = 1400; box_y2 = 320;
            text_x = 510; text_y = 40;
            max_width = 1400;
            text_color = al_map_rgb(34,139,34);
            draw_box = true;
                break;
        case 37: // Diálogo combate 25 (Caixa grande superior, cor Verde)   
             box_x1 = 400; box_y1 = 30; box_x2 = 1400; box_y2 = 500;
            text_x = 410; text_y = 40;
            max_width = 900;
            text_color = al_map_rgb(34,139,34);
            draw_box = true;
                break;
        case 38: // Diálogo combate 26 (Caixa grande superior, cor Verde)   
             box_x1 = 400; box_y1 = 30; box_x2 = 1400; box_y2 = 500;
            text_x = 410; text_y = 40;
            max_width = 900;
            text_color = al_map_rgb(34,139,34);
            draw_box = true;
                break;
        case 39: // Diálogo combate 27 (Caixa grande superior, cor Verde)   
             box_x1 = 400; box_y1 = 30; box_x2 = 1400; box_y2 = 500;
            text_x = 410; text_y = 40;
            max_width = 900;
            text_color = al_map_rgb(34,139,34);
            draw_box = true;
                break;
        case 40: // Diálogo combate 28 (Caixa grande superior, cor Verde)   
            box_x1 = 530; box_y1 = 30; box_x2 = 1230; box_y2 = 250;
            text_x = 540; text_y = 40;
            max_width = 1700;
            text_color = al_map_rgb(34,139,34);
            draw_box = true;
                break;
        case 41: // Diálogo combate 29 (Caixa grande superior, cor Verde)   
             box_x1 = 400; box_y1 = 30; box_x2 = 1400; box_y2 = 500;
            text_x = 410; text_y = 40;
            max_width = 900;
            text_color = al_map_rgb(34,139,34);
            draw_box = true;
                break;
        case 42: // Diálogo final
             box_x1 = 400; box_y1 = 30; box_x2 = 1400; box_y2 = 300;
            text_x = 410; text_y = 40;
            max_width = 900;
            text_color = al_map_rgb(34,139,34);
            draw_box = true;
                break;
        default:
            // Para quaisquer outros valores de aux, não desenha caixa nem texto.
            return;
    } 

    // TRATAMENTO ESPECIAL: Condição de Morte (player->vida <= 0)
    // Isso deve ser verificado SEPARADAMENTE, pois depende de outra variável.
    if (renderer->aux3==1) { // Morte do Jogador
        box_x1 = 150; box_y1 = 30; box_x2 = 850; box_y2 = 250;
        text_x = 160; text_y = 40;
        max_width = 1700;
        text_color = al_map_rgb(220,20,60);
        draw_box = true;
    }
    
    // Desenha a Caixa de Fundo
    if (draw_box) {
        al_draw_filled_rectangle(box_x1, box_y1, box_x2, box_y2, box_color);
        // Adiciona uma borda
        al_draw_rectangle(box_x1, box_y1, box_x2, box_y2, al_map_rgb(255, 255, 255), 1);
    }
    
    // Desenha o Texto (com o buffer preenchido até 'letras_mostradas')
    al_draw_multiline_text(
        renderer->font,
        text_color,
        text_x, 
        text_y, 
        max_width,
        al_get_font_line_height(renderer->font),
        0,  
        buffer
    );
}
void DesenharCoracao(float x, float y, float tamanho) {
    ALLEGRO_COLOR vermelho = al_map_rgb(220, 20, 60); // Cor Crimson 

    // Raio dos círculos (metade do tamanho de cada lóbulo)
    float raio = tamanho / 2.0;

    // Círculo da esquerda
    al_draw_filled_circle(x - raio, y, raio, vermelho);
    
    // Círculo da direita
    al_draw_filled_circle(x + raio, y, raio, vermelho);

    // Triângulo invertido para a ponta do coração
    // Pontos: (esquerda, direita, baixo)
    // Ajustes finos (+1, +2) servem para cobrir buracos entre as formas
    al_draw_filled_triangle(
        x - tamanho, y + (raio / 2.0),      // Ponto superior esquerdo
        x + tamanho, y + (raio / 2.0),      // Ponto superior direito
        x, y + (tamanho * 1.5),             // Ponta de baixo
        vermelho
    );
}
void DesenharEscudo(float x, float y, float tamanho) {
    ALLEGRO_COLOR cor_escudo = al_map_rgb(0, 150, 255); // Azul (Shield)
    float w = tamanho * 2.0;
    float h = tamanho * 2.5;
    
    // Corpo principal (Retângulo ligeiramente arredondado ou retangular)
    al_draw_filled_rectangle(x - w/2, y - h/2, x + w/2, y + h * 0.2, cor_escudo);
    
    // Ponta de baixo (Triângulo)
    al_draw_filled_triangle(x - w/2, y + h * 0.2, 
                            x + w/2, y + h * 0.2, 
                            x, y + h/2, 
                            cor_escudo);
}
void RenderNameAndAction(float x_center, float y_top, float width,ALLEGRO_FONT* font, const char* nome, const char* acao) {
    // -----------------------------------------------------------------
    // PARÂMETROS DE POSICIONAMENTO E ESTILO
    // ----------------------------------------------------------------- 
    const float ACTION_OFFSET_Y = 1.2f;  // Espaço entre a barra de nome e a barra de ação
    const float PADDING_X = 10.0f;       // Espaçamento horizontal para o texto
    const float TEXT_SCALE = 0.50f;       // Escala do texto
    
    // Coordenada Y para o topo da barra de nome (acima da cabeça)
    float y_name_bar_top = y_top - NAME_BAR_HEIGHT - 25.0f; // 5.0f é o espaço acima do sprite
    float y_name_bar_bottom = y_top - 25.0f; // Ponto Y inferior da barra de nome
    
    // Calcula o ponto Y central para o texto do nome
    float y_center_name_text = y_name_bar_top + (NAME_BAR_HEIGHT / 3.0f);
    
    // Coordenada Y para o texto da ação (abaixo da barra de nome)
    float y_action_text = y_name_bar_bottom + (ACTION_OFFSET_Y*5.0f);

    // A largura da barra de nome será a largura do sprite menos um preenchimento
    // Para manter a simplicidade, usaremos a largura do sprite como referência
    float bar_width = width * 0.8f; // Usar 80% da largura do sprite
    
    // Ponto de início X e fim X da barra (centralizados)
    float x_bar_start = x_center - (bar_width / 2.0f);
    float x_bar_end = x_center + (bar_width / 2.0f);
    
    // Cor
    ALLEGRO_COLOR cor_fundo = al_map_rgb(20, 20, 20); // Cinza Escuro

    // -----------------------------------------------------------------
    // 1. DESENHO DO FUNDO DA BARRA DE NOME (Fundo Escuro)
    // -----------------------------------------------------------------
    al_draw_filled_rectangle(
        x_bar_start,
        y_name_bar_top,
        x_bar_end,
        y_name_bar_bottom,
        cor_fundo
    );

    // -----------------------------------------------------------------
    // 2. DESENHO DO NOME DA CRIATURA
    // -----------------------------------------------------------------
    
    // Usamos x_center para centralizar o texto horizontalmente
    al_draw_text(
        font, 
        al_map_rgb(255, 255, 255), // Texto Branco
        x_center, 
        y_center_name_text - al_get_font_ascent(font) / 2.0f, // Centraliza verticalmente
        ALLEGRO_ALIGN_CENTRE, 
        nome
    );
    // -----------------------------------------------------------------
    // 3. DESENHO DO FUNDO DA AÇÃO (Fundo Escuro)
    // -----------------------------------------------------------------
    al_draw_filled_rectangle(
        x_bar_start,
        y_name_bar_bottom + ACTION_OFFSET_Y,
        x_bar_end,
        y_name_bar_bottom + ACTION_OFFSET_Y + NAME_BAR_HEIGHT,
        cor_fundo
    );
    // -----------------------------------------------------------------
    // 4. DESENHO DA AÇÃO (Texto Abaixo da Barra)
    // -----------------------------------------------------------------
    
    // A ação deve ser desenhada abaixo da barra de nome e centralizada em X
    al_draw_text(
        font, 
        al_map_rgb(255, 255, 0), // Texto Amarelo para destacar a ação
        x_center, 
        y_action_text, 
        ALLEGRO_ALIGN_CENTRE, 
        acao
    );
}
void RenderHealthBar(float x_begin, float x_end, float y_down_left, ALLEGRO_FONT* font, int vida, int escudo, int max_vida, int max_escudo) {
    
    // NOVO: Define a largura total desejada para as barras (em pixels)
    const float LARGURA_BARRA_FIXA = 300.0f; // <---  VALOR PARA CONTROLAR O TAMANHO
    
    // 1. CALCULA A LARGURA ORIGINAL DA ÁREA
    float largura_original = x_end - x_begin; 
    
    // 2. AJUSTA x_begin PARA CENTRALIZAR A BARRA FIXA
    // A barra será movida para a direita por metade da diferença de largura.
    float ajuste_central = (largura_original - LARGURA_BARRA_FIXA) / 2.0f;
    
    // Novo ponto de início da barra (centralizado)
    float x_begin_ajustado = x_begin + ajuste_central;
    
    // Substitui o x_begin original pelo valor ajustado para todo o desenho
    x_begin = x_begin_ajustado;
    
    // O ponto X final de desenho para 100% de vida/escudo
    float x_bar_end = x_begin + LARGURA_BARRA_FIXA; 
    
    // A largura máxima para o preenchimento será a largura fixa
    float largura_maxima = LARGURA_BARRA_FIXA; 
    
    // -------------------------------------------------------------
    // PARÂMETROS GERAIS E CÁLCULO DE POSIÇÕES
    // -------------------------------------------------------------
    // Coordenadas da barra de VIDA (Health)
    float mid_y_health = y_down_left - (HEALTH_BAR_HEIGHT * 0.78) -5.0; // Ponto médio Y para centralizar o texto da VIDA
    float heart_size = 15.0; 
    float icon_offset_x = 35; // Distância do ícone para a barra
    float spacing_y = 5.0;    // Espaço entre as barras
    
    // Coordenadas da barra de ESCUDO (Shield)
    float y_shield_start = y_down_left + spacing_y;
    // Ponto médio Y para centralizar o texto do ESCUDO:
    float mid_y_shield = y_shield_start + (HEALTH_BAR_HEIGHT / 2.0) - 10.0; 
    float ajuste_Icon_Shield = 25.0f; // Ajuste vertical do ícone do escudo
    float x_scale = 1.0, y_scale = 1.0;
    // Centro horizontal agora usa x_begin e x_bar_end ajustados
    float x_center_text = (x_begin + x_bar_end) / 2.0 / x_scale; 
    // -------------------------------------------------------------
    // DESENHO DA BARRA DE VIDA (HEALTH)
    // -------------------------------------------------------------
    
    // Ícone de Vida (Coração)
    DesenharCoracao(x_begin - icon_offset_x, mid_y_health, heart_size); 

    // Fundo da Barra de Vida (Preto/Contorno)
    al_draw_filled_rounded_rectangle( 
        x_begin - HEALTH_BAR_BACKGROUND_EXTRA,
        y_down_left - HEALTH_BAR_BACKGROUND_EXTRA,
        x_bar_end + HEALTH_BAR_BACKGROUND_EXTRA,  
        y_down_left - HEALTH_BAR_HEIGHT + HEALTH_BAR_BACKGROUND_EXTRA,
        HEALTH_BAR_RX, HEALTH_BAR_RY, al_map_rgb(0, 0, 0)
    );

    // Preenchimento da Vida (Vermelho)
    float largura_vida = largura_maxima * ((float)vida / max_vida);
    ALLEGRO_COLOR cor_vida = al_map_rgb(220, 20, 60);

    al_draw_filled_rounded_rectangle( 
        x_begin,
        y_down_left - HEALTH_BAR_HEIGHT,
        x_begin + largura_vida, 
        y_down_left,
        HEALTH_BAR_RX, HEALTH_BAR_RY, cor_vida
    );
    // Texto da Vida
    char text_vida[50] = "";
    sprintf(text_vida, "Vida: %d/%d", vida, max_vida); 
    DrawScaledText(font, al_map_rgb(255, 255, 255),x_center_text,mid_y_health / y_scale,x_scale, y_scale, ALLEGRO_ALIGN_CENTRE, text_vida);
    // -------------------------------------------------------------
    // DESENHO DA BARRA DE ESCUDO (SHIELD)
    // -------------------------------------------------------------
    if(escudo > 0){ 
      // Ícone de Escudo
      DesenharEscudo(x_begin - icon_offset_x, mid_y_shield + ajuste_Icon_Shield, heart_size); 
    
    // Fundo da Barra de Escudo (Preto/Contorno)
    al_draw_filled_rounded_rectangle( 
        x_begin - HEALTH_BAR_BACKGROUND_EXTRA,
        y_shield_start - HEALTH_BAR_BACKGROUND_EXTRA,
        x_bar_end + HEALTH_BAR_BACKGROUND_EXTRA, // USANDO NOVO LIMITE X FINAL
        y_shield_start + HEALTH_BAR_HEIGHT + HEALTH_BAR_BACKGROUND_EXTRA,
        HEALTH_BAR_RX, HEALTH_BAR_RY, al_map_rgb(0, 0, 0)
    );

    // Preenchimento do Escudo (Azul/Ciano)
    float largura_escudo = largura_maxima * ((float)escudo / max_escudo);
    ALLEGRO_COLOR cor_escudo = al_map_rgb(0, 150, 255);

    al_draw_filled_rounded_rectangle( 
        x_begin,
        y_shield_start, 
        x_begin + largura_escudo, 
        y_shield_start + HEALTH_BAR_HEIGHT, 
        HEALTH_BAR_RX, HEALTH_BAR_RY, cor_escudo
    );

    // -------------------------------------------------------------
    // DESENHO DO TEXTO (CENTRALIZADO NA NOVA LARGURA)
    // -------------------------------------------------------------

    // Texto do Escudo
    char text_escudo[50] = "";
    sprintf(text_escudo, "Escudo: %d", escudo); 
    DrawScaledText(font, al_map_rgb(255, 255, 255), x_center_text, mid_y_shield / y_scale,x_scale, y_scale,ALLEGRO_ALIGN_CENTRE, text_escudo);
    }
}
  
void DesenharRaio(float x, float y, float size) {
    
    ALLEGRO_COLOR cor_raio = al_map_rgb(255, 255, 0); // Amarelo
    float half_size = size / 2.0f;
    
    // Ponta superior (simples)
    al_draw_filled_triangle(
        x, y - half_size,        // Topo
        x - half_size, y + half_size,  // Base esquerda
        x + half_size, y + half_size,  // Base direita
        cor_raio
    ); 
}
void RenderEnergyBar(int energia, ALLEGRO_FONT* font) {
    
    // --- PARÂMETROS DA BARRA DE ENERGIA ---
    const float MAX_ENERGY_VALUE = 3.0f; // Energia máxima é 3
    
    // Posições e Dimensões Fixas (Canto Superior Esquerdo)
    const float BARRA_ENERGIA_X = 50.0f; // Ponto de início X da barra
    const float BARRA_ENERGIA_Y = 50.0f; // Ponto de início Y (topo)
    const float LARGURA_ENERGIA_FIXA = 100.0f; // Largura total da barra
    const float ALTURA_ENERGIA = HEALTH_BAR_HEIGHT; // Reutilizando a altura da barra de vida
    const float ICON_SIZE = 20.0f; // Tamanho do ícone de raio
    const float ICON_OFFSET_X = 30.0f; // Distância entre o ícone e a barra
    
    // Cores
    ALLEGRO_COLOR cor_energia = al_map_rgb(255, 255, 0); // Amarelo
    ALLEGRO_COLOR cor_fundo = al_map_rgb(255, 255, 255); // Branco (fundo da barra)
    
    // Ponto central Y para alinhar o ícone verticalmente com a barra
    float mid_y_icon = BARRA_ENERGIA_Y + (ALTURA_ENERGIA / 2.0f); 
    float icon_x = BARRA_ENERGIA_X - ICON_OFFSET_X;
    
    // --- 1. DESENHO DO ÍCONE DE RAIO ---
    
    // Chama a função para desenhar o raio no lado esquerdo
    DesenharRaio(icon_x, mid_y_icon, ICON_SIZE); 
    
    // --- 2. DEFINIÇÃO DAS COORDENADAS DA BARRA ---
    
    float x_begin = BARRA_ENERGIA_X;
    float y_begin = BARRA_ENERGIA_Y;
    float x_end = BARRA_ENERGIA_X + LARGURA_ENERGIA_FIXA;
    float y_end = BARRA_ENERGIA_Y + ALTURA_ENERGIA;

    // Fundo da Barra (Contorno Preto)
    al_draw_filled_rounded_rectangle( 
        x_begin - HEALTH_BAR_BACKGROUND_EXTRA,
        y_begin - HEALTH_BAR_BACKGROUND_EXTRA,
        x_end + HEALTH_BAR_BACKGROUND_EXTRA,
        y_end + HEALTH_BAR_BACKGROUND_EXTRA,
        HEALTH_BAR_RX, HEALTH_BAR_RY, cor_fundo
    );

    // --- 3. DESENHO DO PREENCHIMENTO (Fill) ---
    
    // Garante que o valor da energia seja tratado como float para o cálculo
    float energia_atual = (float)energia;
    if (energia_atual < 0.0f) energia_atual = 0.0f;
    if (energia_atual > MAX_ENERGY_VALUE) energia_atual = MAX_ENERGY_VALUE;

    // Cálculo da largura preenchida
    float largura_energia = LARGURA_ENERGIA_FIXA * (energia_atual / MAX_ENERGY_VALUE);

    // Desenha o preenchimento (Amarelo)
    al_draw_filled_rounded_rectangle( 
        x_begin,
        y_begin,
        x_begin + largura_energia,  
        y_end,
        HEALTH_BAR_RX, HEALTH_BAR_RY, cor_energia
    );

    // --- 4. DESENHO DO TEXTO ---
    
    char text_energia[10];
    // Formato: 3/3
    sprintf(text_energia, "%d/%d", energia, (int)MAX_ENERGY_VALUE);
    
    // Ponto central Y do texto
    float mid_y_text = y_begin + (ALTURA_ENERGIA / 2.0f);
    
    // Desenha o texto, centralizado na barra
    // Usa al_draw_text e al_get_font_ascent para melhor centralização vertical
    al_draw_text(font, al_map_rgb(0, 0, 0), 
                 x_begin + (LARGURA_ENERGIA_FIXA / 2.0f), 
                 mid_y_text - al_get_font_ascent(font) / 2.0f, 
                 ALLEGRO_ALIGN_CENTRE, text_energia);
}
void RenderEnemies(Inimigo* inimigos,int inimigo_atual,int total_inimigos, Renderer* renderer, int begin_x, int mid_y, int width) {

    if (inimigos[inimigo_atual].Inimigo_sprite) {
        double tempo_atual = al_get_time();
        // ATUALIZAÇÃO DE FRAME DE ANIMAÇÃO DO INIMIGO
        if (inimigos[inimigo_atual].vida > 0) {
            if (tempo_atual - inimigos[inimigo_atual].last_frame_time > inimigos[inimigo_atual].frame_delay) {
                inimigos[inimigo_atual].current_frame = (inimigos[inimigo_atual].current_frame + 1) % inimigos[inimigo_atual].total_frames_in_line;
                inimigos[inimigo_atual].last_frame_time = tempo_atual;
            }
        }
        if (inimigos[inimigo_atual].vida <= 0) {
            if (inimigos[inimigo_atual].tempo_morte == 0.0) {
                inimigos[inimigo_atual].tempo_morte = tempo_atual;
            }
            if (tempo_atual > inimigos[inimigo_atual].tempo_morte + 2.0) {
                // Não desenha mais o inimigo após 2 segundos
                return;
            }
        } else {
            inimigos[inimigo_atual].tempo_morte = 0.0;
        }
        if(inimigo_atual == 1){
            inimigos[inimigo_atual].frame_height = 300; 
        }
        if(inimigo_atual == 2){
            inimigos[inimigo_atual].frame_height = 240; 
        }
        if(inimigo_atual == 3){
            inimigos[inimigo_atual].frame_height = 230; 
        } 
        int cols = inimigos[inimigo_atual].colunas_sprite;
        int frame_col = inimigos[inimigo_atual].current_frame % cols;
        int frame_row = inimigos[inimigo_atual].current_frame / cols;
        float sx = frame_col * inimigos[inimigo_atual].frame_width;
        float sy = frame_row * inimigos[inimigo_atual].frame_height;
        float angle = 0.0;
        float scale_x = (float)width / inimigos[inimigo_atual].frame_width; 
        float scale_y = (float)width / inimigos[inimigo_atual].frame_height;
        float eixo_x = inimigos[inimigo_atual].frame_width / 2.0; 
        float eixo_y = inimigos[inimigo_atual].frame_height;      
        float dest_x = begin_x + width / 2.0; 
        float dest_y = mid_y + width / 2.0; 

        if (inimigos[inimigo_atual].vida <= 0) {
            angle = ALLEGRO_PI / 2.0; // 90 graus
            dest_y -= 140;
        }
        if(inimigo_atual == 5){
            scale_x = ((float)(width + 50) / inimigos[inimigo_atual].frame_width) - 1.0f;
            scale_y = ((float)(width + 50) / inimigos[inimigo_atual].frame_height);
        }
        // DESENHO DO SPRITE DO INIMIGO
        al_draw_tinted_scaled_rotated_bitmap_region(
            inimigos[inimigo_atual].Inimigo_sprite, 
            sx, sy, inimigos[inimigo_atual].frame_width, inimigos[inimigo_atual].frame_height, 
            al_map_rgb_f(1, 1, 1), 
            eixo_x, eixo_y, 
            dest_x, dest_y, 
            scale_x, scale_y, 
            angle, 
            0
        );

        if (inimigos[inimigo_atual].vida > 0 || (inimigos[inimigo_atual].vida <= 0 && tempo_atual <= inimigos[inimigo_atual].tempo_morte + 2.0)) {
            float Hb_Adjustment = 150; 
            float x_end = begin_x + width;
            float health_bar_y = (mid_y + width) - Hb_Adjustment;
            float x_center = begin_x + width / 2.0;
            float y_top = mid_y - width / 2.0;
            const char* enemy_name = inimigos[inimigo_atual].nome;
            const char* enemy_action = inimigos[inimigo_atual].ultima_acao;
            if(mid_y == (ENEMY_COMBAT_Y + ENEMY_COMBAT_RADIUS)){
                RenderHealthBar(begin_x, x_end, health_bar_y, renderer->font2, inimigos[inimigo_atual].vida, inimigos[inimigo_atual].escudo, inimigos[inimigo_atual].vida_max, inimigos[inimigo_atual].escudo_max);
                RenderNameAndAction(x_center, y_top, width, renderer->font2, enemy_name, enemy_action);
            }
        }
    }
}

void RenderCreature(Jogador* player, const Renderer* renderer, int begin_x, int mid_y, int width) {

    if (  player->Jogador_sprite) {
        
        // 1. LÓGICA DE CONGELAMENTO DA ANIMAÇÃO
        // O frame só avança se o jogador estiver vivo (vida > 0).
        if (player->vida > 0) {
            double current_time = al_get_time();
            if (current_time - player->last_frame_time > player->frame_delay) {
                player->current_frame = (player->current_frame + 1) % player->total_frames_in_line;
                player->last_frame_time = current_time;
            }
        }
        
        // 2. CÁLCULO DAS COORDENADAS DO SPRITE (Source)
        // Estas coordenadas de corte (sx, sy) usam o último frame (congelado ou animado).
        int frame_col = player->current_frame % 3;
        int frame_row = player->current_frame / 3;
        float sx = frame_col * player->frame_width; 
        float sy = frame_row * player->frame_height; 
        
        // 3. CÁLCULO DA ROTAÇÃO E PARÂMETROS
        float angle = 0.0;

        // Parâmetros de Redimensionamento (Escala)
        float scale_x = (float)width / player->frame_width; 
        float scale_y = (float)width / player->frame_height;

        // EIXO/PIVÔ DE ROTAÇÃO (Centro horizontal, base dos pés vertical)
        float eixo_x = player->frame_width / 2.0; 
        float eixo_y = player->frame_height;      
        
        // POSIÇÃO DE DESTINO
        // dest_x: Coloca o centro horizontal do sprite em begin_x + metade da largura.
        float dest_x = begin_x + width / 2.0; 
        // dest_y: Coloca a base vertical (pés) do sprite no "chão" da área.
        // O ajuste de +100 do seu código anterior foi mantido, pois ele compensa a posição Y.
        float dest_y = mid_y + width / 2.0 + 100;

        // Se o personagem morreu, define a rotação para 90 graus
        if (player->vida <= 0) {
            angle = ALLEGRO_PI / 2.0; 
            dest_y -= 100; // Ajusta a posição Y para cima quando morto
        }

        // 4. DESENHO ÚNICO DO SPRITE
        // al_draw_tinted_scaled_rotated_bitmap_region é usado em TODOS os casos.
        al_draw_tinted_scaled_rotated_bitmap_region(
            player->Jogador_sprite, 
            
            // 1. ÁREA DE CORTE (Source)
            sx, sy, player->frame_width, player->frame_height, 
            
            // 2. COR (Sem mudança)
            al_map_rgb_f(1, 1, 1), 
            
            // 3. EIXO DE ROTAÇÃO (Pivot)
            eixo_x, eixo_y, 
            
            // 4. POSIÇÃO DE DESTINO E ESCALA
            dest_x, dest_y, 
            scale_x, scale_y, 
            
            // 5. ÂNGULO E FLAGS (0 se vivo, PI/2 se morto)
            angle, 
            0
        );

        // 5. RENDERIZAÇÃO DA BARRA DE VIDA, do nome e da ação se estiver vivo
        if(player->vida > 0){
          float Hb_Adjustment = 50; // Ajuste para posicionar a barra de vida abaixo do jogador 
          float x_end = begin_x + width;
          float health_bar_y = (mid_y + width) - Hb_Adjustment;
          RenderHealthBar(begin_x, x_end, health_bar_y, renderer->font2, player->vida, player->escudo, player->vida_max, player->escudo_max); // Renderiza a barra de vida
          float x_center = dest_x; // Ponto central X do sprite
          float y_top = mid_y - width / 2.0; // Ponto Y superior do sprite
          //Nome e Ação
          const char* player_name = "Bernardeath";
          const char* player_action = player->ultima_acao; // Mostra a ação dinâmica
            if(mid_y == (PLAYER_COMBAT_Y + PLAYER_COMBAT_RADIUS)){
                 RenderNameAndAction(x_center, y_top + 100.0f, width, renderer->font2, player_name, player_action);
            }
        }
    }
}

void RenderDrawPile(int card_count, ALLEGRO_BITMAP* card_back_sprite ,ALLEGRO_FONT* font) {
    
    // -----------------------------------------------------------------
    // PARÂMETROS DE POSICIONAMENTO E DIMENSÃO
    // -----------------------------------------------------------------
    
    const float POS_X = 60.0f; 
    const float POS_Y = 750.0f; 
    
    // Offset (deslocamento) para o efeito de pilha
    const float STACK_OFFSET_X = -5.0f;  
    const float STACK_OFFSET_Y = 3.0f;  
    
    // Limite visual
    const int MAX_STACK_RENDER = 15; 
    
    // Ponto Y para alinhar o texto no centro superior da carta
    const float TEXT_TOP_PADDING = 30.0f; 
    
    // -----------------------------------------------------------------
    // 1. DESENHO DA PILHA DE CARTAS
    // -----------------------------------------------------------------
    
    int draw_limit = (card_count < MAX_STACK_RENDER) ? card_count : MAX_STACK_RENDER;
    
    // As coordenadas da carta mais visível (o topo)
    float top_card_x = POS_X;
    float top_card_y = POS_Y;

    // Se houver cartas para desenhar, calculamos a posição da carta do topo
    if (draw_limit > 0) {
        // O deslocamento total da carta do topo é (draw_limit - 1) * offset
        float final_offset_index = (float)(draw_limit - 1);
        
        top_card_x = POS_X + final_offset_index * STACK_OFFSET_X;
        // O loop usa subtração para o Y, então a carta do topo está mais 'acima'
        top_card_y = POS_Y - final_offset_index * STACK_OFFSET_Y;
    }
    
    // Loop para desenhar as cartas empilhadas
    // NOTA: Para um desempenho ideal, este loop deve iterar de i=0 (fundo) até i=draw_limit-1 (topo)
    for (int i = 0; i < draw_limit; i++) {
        
        // Calcula o deslocamento para a carta atual
        float current_offset_x = i * STACK_OFFSET_X;
        float current_offset_y = i * STACK_OFFSET_Y;
        
        // Coordenadas de desenho para esta carta
        float draw_x = POS_X + current_offset_x;
        float draw_y = POS_Y - current_offset_y; 
        
        if (card_back_sprite) {
            al_draw_scaled_bitmap(
                card_back_sprite, 
                0, 0, 
                al_get_bitmap_width(card_back_sprite), 
                al_get_bitmap_height(card_back_sprite), 
                draw_x, draw_y, 
                CARD_WIDTH, CARD_HEIGHT, 
                0
            );
        } else {
            // Placeholder de retângulo
            al_draw_filled_rectangle(
                draw_x, 
                draw_y, 
                draw_x + CARD_WIDTH, 
                draw_y + CARD_HEIGHT, 
                al_map_rgb(100, 0, 0)
            );
        }
    }
    
    // -----------------------------------------------------------------
    // 2. DESENHO DA CONTAGEM DE CARTAS (NOVA LÓGICA)
    // -----------------------------------------------------------------
    
    char count_text[10];
    sprintf(count_text, "%d", card_count);
    
    // Ponto central horizontal da CARTA DO TOPO
    float text_x = top_card_x + (CARD_WIDTH / 2.0f);
    
    // Ponto superior vertical da CARTA DO TOPO (ajustado pelo padding)
    float text_y = top_card_y + TEXT_TOP_PADDING; 
    
    // Desenha a contagem de cartas (Centralizado horizontalmente, alinhado pela baseline em Y)
    al_draw_text(
        font, 
        al_map_rgb(255, 255, 255), 
        text_x, 
        text_y + al_get_font_ascent(font) / 5.0f, // Centraliza verticalmente na linha de Y
        ALLEGRO_ALIGN_CENTRE, 
        count_text
    );
}
void RenderSingleCard(float x_left, float y_top, const Carta* carta, bool is_selected) {
    // --- 1. DESENHO DA IMAGEM DA CARTA ---
    if (carta->imagem_carta) {
        
        // Define as dimensões que a carta deve ter na tela (usando as constantes CARD_WIDTH/HEIGHT)
        // NOTA: Baseado no seu código, a carta é renderizada em 2x o tamanho base.
        float target_width = CARD_WIDTH * 2;
        float target_height = CARD_HEIGHT * 2;
        
        // Desenha a imagem da carta, escalando-a para o tamanho padrão da carta
            al_draw_scaled_bitmap(carta->imagem_carta,0, 0,
            al_get_bitmap_width(carta->imagem_carta), 
            al_get_bitmap_height(carta->imagem_carta), 
            x_left, y_top,
            target_width, 
            target_height,
            0
            );
        
        // -----------------------------------------------------------------  
        // 2. DESENHO DA BORDA DE SELEÇÃO
        // -----------------------------------------------------------------
        if (is_selected && carta->tipo == DEFESA) { 
            ALLEGRO_COLOR cian = al_map_rgb(0, 255, 255);
            float t = SELECTION_BORDER_THICKNESS;
            
            // Desenha um retângulo VAZIO ao redor da carta
            // Usamos a posição + o tamanho de destino (target_width/height)
            al_draw_rectangle(x_left - t+80.0, y_top - t +20.0, x_left-80.0 + target_width + t, y_top + target_height + t - 40.0,cian, t);
        }else if(is_selected && carta->tipo == ATAQUE){
            ALLEGRO_COLOR vermelho = al_map_rgb(255, 0, 0);
            float t = SELECTION_BORDER_THICKNESS;
            
            // Desenha um retângulo VAZIO ao redor da carta
            // Usamos a posição + o tamanho de destino (target_width/height)
            al_draw_rectangle(x_left - t+80.0, y_top - t +20.0, x_left-80.0 + target_width + t, y_top + target_height + t - 40.0,vermelho, t);
        }else if(is_selected && carta->tipo == ESPECIAL){
            //Renderiza a borda amarela para cartas especiais
            ALLEGRO_COLOR amarelo = al_map_rgb(255, 255, 0);
            float t = SELECTION_BORDER_THICKNESS;
            
            // Desenha um retângulo VAZIO ao redor da carta
            // Usamos a posição + o tamanho de destino (target_width/height)
            al_draw_rectangle(x_left - t+80.0, y_top - t +20.0, x_left-80.0 + target_width + t, y_top + target_height + t - 40.0,amarelo, t);
        }
        
    } else {
        // Opção de fallback: Desenha um retângulo vermelho de erro se a imagem não carregar
        // Use CARD_WIDTH/HEIGHT do seu cálculo de tamanho
        float target_width = CARD_WIDTH * 2;
        float target_height = CARD_HEIGHT * 2;

        al_draw_filled_rectangle(
            x_left, 
            y_top, 
            x_left + target_width, 
            y_top + target_height, 
            al_map_rgb(255, 0, 0)
        );
         fprintf(stderr, "ERRO: Carta '%s' nao tem imagem carregada (NULL)!\n", carta->nome);
    }
}
void RenderDiscardPile(int discard_count, ALLEGRO_BITMAP* card_back_sprite ,ALLEGRO_FONT* font) {
    
    // --- 1. PARÂMETROS DE POSICIONAMENTO E DIMENSÃO ---
    
    // Assumindo DISPLAY_WIDTH é uma constante global,
    // POS_X é calculado para posicionar a pilha no CANTO INFERIOR DIREITO
    const float POS_X = 1600.0f; // Exemplo: (DISPLAY_WIDTH - CARD_WIDTH - 60.0f)
    const float POS_Y = 750.0f; 
    
    // Offset (deslocamento) para o efeito 3D da pilha.  
    const float STACK_OFFSET_X = 5.0f;  
    const float STACK_OFFSET_Y = 3.0f;  
    
    // Limite visual
    const int MAX_STACK_RENDER = 15; 
    
    // Ponto Y para alinhar o texto no centro superior da carta
    const float TEXT_TOP_PADDING = 30.0f; 
    
    // --- 2. CÁLCULO DA POSIÇÃO DA CARTA DO TOPO ---
    
    int draw_limit = (discard_count < MAX_STACK_RENDER) ? discard_count : MAX_STACK_RENDER;
    
    float top_card_x = POS_X;
    float top_card_y = POS_Y;

    if (draw_limit > 0) {
        float final_offset_index = (float)(draw_limit - 1);
        
        // POS_X + offset positivo (pilha se move para a esquerda)
        top_card_x = POS_X + final_offset_index * STACK_OFFSET_X;
        // POS_Y - offset (pilha se move para cima)
        top_card_y = POS_Y - final_offset_index * STACK_OFFSET_Y;
    }
    
    // --- 3. DESENHO DA PILHA DE CARTAS ---
    
    for (int i = 0; i < draw_limit; i++) {
        
        float current_offset_x = i * STACK_OFFSET_X;
        float current_offset_y = i * STACK_OFFSET_Y;
        
        float draw_x = POS_X + current_offset_x;
        float draw_y = POS_Y - current_offset_y; 
        
        if (card_back_sprite) {
            al_draw_scaled_bitmap(
                card_back_sprite, 
                0, 0, 
                al_get_bitmap_width(card_back_sprite), 
                al_get_bitmap_height(card_back_sprite), 
                draw_x, draw_y, 
                CARD_WIDTH, CARD_HEIGHT, 
                0
            );
        } else {
            // Placeholder de retângulo
            al_draw_filled_rectangle(
                draw_x, draw_y, 
                draw_x + CARD_WIDTH, draw_y + CARD_HEIGHT, 
                al_map_rgb(40, 40, 40) // Cor diferente para distinguir
            );
        }
    }
    
    // --- 4. DESENHO DA CONTAGEM DE CARTAS ---
    char count_text[10];
    if(discard_count < 0) {
        discard_count = 0; // Garante que não seja negativo
    }else if(discard_count > 20) {
        discard_count = 20; // Limita a contagem máxima para evitar overflow visual
    }
    sprintf(count_text, "%d", discard_count);
    
    // Ponto central horizontal da CARTA DO TOPO
    float text_x = top_card_x + (CARD_WIDTH / 2.0f);
    
    // Ponto superior vertical da CARTA DO TOPO (ajustado pelo padding)
    float text_y = top_card_y + TEXT_TOP_PADDING; 
    
    al_draw_text(
        font, 
        al_map_rgb(255, 255, 255), 
        text_x, 
        text_y + al_get_font_ascent(font) / 5.0f, // Mantém o ajuste vertical da sua função
        ALLEGRO_ALIGN_CENTRE, 
        count_text
    );
}
// -----------------------------------------------------------------  
// MODIFICADO: RenderHand agora recebe o ponteiro para Jogador
// -----------------------------------------------------------------
void RenderHand(const Renderer* renderer, Jogador* player, const Carta* hand_array, int screen_width, int screen_height) {
    const int HAND_SIZE = 5;

    if (player->buy_pile_count > 0) {
        RenderDrawPile(player->buy_pile_count, renderer->carta_verso, renderer->font2);
    }
    if (player->discard_pile_count > 0) {
        RenderDiscardPile(player->discard_pile_count, renderer->carta_verso, renderer->font2);
    }

    // embaralhar uma vez (se usar ref_array global)
    if (!player->mao_embaralhada) {
        ShuffleArray(ref_array, 20);
        player->mao_embaralhada = true;
    }

    for (int i = 0; i < HAND_SIZE; i++) {
        int ref = ref_array[i];
        player->carta_usada_idx = -1; // Inicializa como -1 (nenhuma carta usada)
        // slot vazio (carta usada e ainda não reposta): desenhe placeholder ou pule
        if (ref == -1) {
            // desenha um retângulo cinza como espaço vazio (opcional)
            float x_left = HAND_BEGIN_X + ((i * DECK_CARD_WIDTH) / 2) + ((i * CARD_SPACING) / 2);
            float w = CARD_WIDTH; float h = CARD_HEIGHT;
            al_draw_filled_rectangle(x_left+80.0f, HAND_BEGIN_Y + 20.0f, x_left + w +130.0f, HAND_BEGIN_Y + h+160.0f, al_map_rgba(60,60,60,180));
            continue;
        }

        float x_left = HAND_BEGIN_X + ((i * DECK_CARD_WIDTH) / 2) + ((i * CARD_SPACING) / 2);
        bool is_selected = (i == player->carta_selecionada_idx);

        if (i == player->carta_selecionada_idx && player->carta_usada_idx != i) {
            RenderSingleCard(x_left, HAND_BEGIN_Y - 30.0f, &hand_array[ref], is_selected);
            player->index_aux = ref;
        } else {
            RenderSingleCard(x_left, HAND_BEGIN_Y, &hand_array[ref], is_selected);
        }
    }
}
void Render(Renderer* renderer, Jogador* player, Inimigo* inimigos, int total_inimigos, Carta* carta) {
  al_set_target_bitmap(renderer->display_buffer);
  RenderBackground(renderer);  

  // 1. RENDERIZAÇÃO DE TEXTOS DIGITADOS (USANDO SWITCH)
  switch (renderer->aux) { 
    case 0:
      RenderTypedText(renderer, texto_digitado0, letras_mostradas, inimigos, player);
      break;
    case 1:
      RenderTypedText(renderer, texto_digitado1, letras_mostradas, inimigos, player);
      break;
    case 2:
      RenderTypedText(renderer, texto_digitado2, letras_mostradas, inimigos, player);
      break;
    case 3:
      RenderTypedText(renderer, texto_digitado3, letras_mostradas, inimigos, player);
      break;
    case 4:
      RenderTypedText(renderer, texto_digitado4, letras_mostradas, inimigos, player); 
      break;
    case 5:
      RenderTypedText(renderer, texto_digitado5, letras_mostradas, inimigos, player); 
      break;
    case 6:
      RenderTypedText(renderer, texto_digitado6, letras_mostradas, inimigos, player); 
      break;
    case 7:
      RenderTypedText(renderer, texto_digitado7, letras_mostradas, inimigos, player); 
      break;
    case 8:
      RenderTypedText(renderer, texto_digitado8, letras_mostradas, inimigos, player); 
      break;
    case 9:
      RenderTypedText(renderer, texto_digitado9, letras_mostradas, inimigos, player); 
      break;
    case 10:
      player->mao_embaralhada = false;
      RenderTypedText(renderer, texto_digitado10, letras_mostradas, inimigos, player); 
      break; 
    case 13:
      RenderTypedText(renderer, texto_digitado12, letras_mostradas, inimigos, player); 
      break;
    case 14:
      RenderTypedText(renderer, texto_digitado13, letras_mostradas, inimigos, player); 
      break;
    case 15:
      RenderTypedText(renderer, texto_digitado14, letras_mostradas, inimigos, player); 
      break;
    case 16:
      RenderTypedText(renderer, texto_digitado15, letras_mostradas, inimigos, player); 
      break;
    case 17:
      RenderTypedText(renderer, texto_digitado16, letras_mostradas, inimigos, player); 
      break; 
    case 20:
      RenderTypedText(renderer, texto_digitado18, letras_mostradas, inimigos, player); 
      break;        
    case 21:
      RenderTypedText(renderer, texto_digitado19, letras_mostradas, inimigos, player); 
      break;
    case 22:
      RenderTypedText(renderer, texto_digitado20, letras_mostradas, inimigos, player); 
      break;
    case 23:
      RenderTypedText(renderer, texto_digitado21, letras_mostradas, inimigos, player); 
      break;
    case 24:
      RenderTypedText(renderer, texto_digitado22, letras_mostradas, inimigos, player); 
      break; 
    case 27:
      RenderTypedText(renderer, texto_digitado24, letras_mostradas, inimigos, player); 
      break;
    case 28:
      RenderTypedText(renderer, texto_digitado25, letras_mostradas, inimigos, player); 
      break;
    case 29:
      RenderTypedText(renderer, texto_digitado26, letras_mostradas, inimigos, player); 
      break;
    case 30:
      RenderTypedText(renderer, texto_digitado27, letras_mostradas, inimigos, player); 
      break;
    case 31:
      RenderTypedText(renderer, texto_digitado28, letras_mostradas, inimigos, player); 
      break;
    case 34:
      RenderTypedText(renderer, texto_digitado30, letras_mostradas, inimigos, player); 
      break;
    case 35:
      RenderTypedText(renderer, texto_digitado31, letras_mostradas, inimigos, player); 
      break;
    case 36:
      RenderTypedText(renderer, texto_digitado32, letras_mostradas, inimigos, player); 
      break;
    case 37:
      RenderTypedText(renderer, texto_digitado33, letras_mostradas, inimigos, player); 
      break;
    case 38:
      RenderTypedText(renderer, texto_digitado34, letras_mostradas, inimigos, player); 
      break; 
    case 41:
      RenderTypedText(renderer, texto_digitado36, letras_mostradas, inimigos, player); 
      break;
    case 42:
      RenderTypedText(renderer, texto_digitado37, letras_mostradas, inimigos, player); 
      break;
  }

    // Lógica de Renderização de Vitória (Estado 12)
    if (inimigos[0].vida <= 0 && renderer->aux == 12) {
        double tempo_atual = al_get_time();
        static bool iniciou_digitacao_vitoria = false;
        // Só mostra o texto de vitória após o inimigo sumir (2 segundos após a morte)
        if (inimigos[0].tempo_morte > 0.0 && tempo_atual > inimigos[0].tempo_morte + 2.0) {
            if (!iniciou_digitacao_vitoria) {
                letras_mostradas = 0; // Reinicia o efeito de digitação
                iniciou_digitacao_vitoria = true;
            }
            RenderTypedText(renderer, texto_digitado11, letras_mostradas, &inimigos[0], player); 
        } else {
            // Antes de mostrar o texto, garante que o efeito será reiniciado
            iniciou_digitacao_vitoria = false;
        }
    }
    if(inimigos[1].vida <= 0 && renderer->aux == 19){
        double tempo_atual = al_get_time();
        static bool iniciou_digitacao_vitoria2 = false;
        if (inimigos[1].tempo_morte > 0.0 && tempo_atual > inimigos[1].tempo_morte + 2.0) {
            if (!iniciou_digitacao_vitoria2) {
                letras_mostradas = 0; // Reinicia o efeito de digitação
                iniciou_digitacao_vitoria2 = true;
            }
            RenderTypedText(renderer, texto_digitado17, letras_mostradas, &inimigos[1], player); 
        } else {
            iniciou_digitacao_vitoria2 = false;
        }
    }
    if(inimigos[2].vida <= 0 && renderer->aux == 26){
        double tempo_atual = al_get_time();
        static bool iniciou_digitacao_vitoria3 = false;
        if (inimigos[2].tempo_morte > 0.0 && tempo_atual > inimigos[2].tempo_morte + 2.0) {
            if (!iniciou_digitacao_vitoria3) {
                letras_mostradas = 0; // Reinicia o efeito de digitação
                iniciou_digitacao_vitoria3 = true;
            }
            RenderTypedText(renderer, texto_digitado23, letras_mostradas, &inimigos[2], player); 
        } else {
            iniciou_digitacao_vitoria3 = false;
        }
    }
    if(inimigos[3].vida <= 0 && renderer->aux == 33){
        double tempo_atual = al_get_time();
        static bool iniciou_digitacao_vitoria4 = false;
        if (inimigos[3].tempo_morte > 0.0 && tempo_atual > inimigos[3].tempo_morte + 2.0) {
            if (!iniciou_digitacao_vitoria4) {
                letras_mostradas = 0; // Reinicia o efeito de digitação
                iniciou_digitacao_vitoria4 = true;
            }
            RenderTypedText(renderer, texto_digitado29, letras_mostradas, &inimigos[3], player); 
        } else {
            iniciou_digitacao_vitoria4 = false;
        }
    }
    if(inimigos[4].vida <= 0 && renderer->aux == 40){
        double tempo_atual = al_get_time();
        static bool iniciou_digitacao_vitoria5 = false;
        if (inimigos[4].tempo_morte > 0.0 && tempo_atual > inimigos[4].tempo_morte + 2.0) {
            if (!iniciou_digitacao_vitoria5) {
                letras_mostradas = 0; // Reinicia o efeito de digitação
                iniciou_digitacao_vitoria5 = true;
            }
            RenderTypedText(renderer, texto_digitado35, letras_mostradas, &inimigos[4], player); 
        } else {
            iniciou_digitacao_vitoria5 = false;
        }
    }
    if (renderer->aux3 == 1) { 
        RenderTypedText(renderer, texto_morte, letras_mostradas, inimigos, player);
            
    }
    // 2. RENDERIZAÇÃO DE CRIATURAS E BARRAS (COMBATE E INTRO)
    if (renderer->aux >= 7 && renderer->aux <= 10) {
    RenderCreature(player, renderer, PLAYER_BEGIN_X, PLAYER_BEGIN_Y + PLAYER_RADIUS, PLAYER_RADIUS);
    RenderEnemies(inimigos,0, total_inimigos, renderer, ENEMY_BEGIN_X, ENEMY_BEGIN_Y + ENEMY_RADIUS+200, ENEMY_RADIUS);
    } else if (renderer->aux2 == 1 || renderer->aux == 11 || renderer->aux == 12) {
        // Renderiza a cena de combate
        RenderCreature(player, renderer, PLAYER_COMBAT_X, PLAYER_COMBAT_Y + PLAYER_COMBAT_RADIUS, PLAYER_COMBAT_RADIUS);
        RenderEnergyBar(player->energia, renderer->font2); 
        RenderEnemies(inimigos,0, total_inimigos, renderer, ENEMY_COMBAT_X, ENEMY_COMBAT_Y + ENEMY_COMBAT_RADIUS, ENEMY_COMBAT_RADIUS);
        RenderHand(renderer, player, carta, DISPLAY_WIDTH, DISPLAY_HEIGHT); 
    } if(renderer->aux >= 14 && renderer->aux <= 17){
        RenderCreature(player, renderer, PLAYER_BEGIN_X, PLAYER_BEGIN_Y + PLAYER_RADIUS, PLAYER_RADIUS);
        RenderEnemies(inimigos,1, total_inimigos, renderer, ENEMY_BEGIN_X, ENEMY_BEGIN_Y + ENEMY_RADIUS, ENEMY_RADIUS);
    } else if(renderer->aux2 == 2 || renderer->aux == 18 || renderer->aux == 19){
        RenderCreature(player, renderer, PLAYER_COMBAT_X, PLAYER_COMBAT_Y + PLAYER_COMBAT_RADIUS, PLAYER_COMBAT_RADIUS);
        RenderEnergyBar(player->energia, renderer->font2); 
        RenderEnemies(inimigos,1, total_inimigos, renderer, ENEMY_COMBAT_X, ENEMY_COMBAT_Y + ENEMY_COMBAT_RADIUS, ENEMY_COMBAT_RADIUS);
        RenderHand(renderer, player, carta, DISPLAY_WIDTH, DISPLAY_HEIGHT); 
    } if(renderer->aux > 20 && renderer->aux <= 24){
        RenderCreature(player, renderer, PLAYER_BEGIN_X, PLAYER_BEGIN_Y + PLAYER_RADIUS, PLAYER_RADIUS);
        RenderEnemies(inimigos,2, total_inimigos, renderer, ENEMY_BEGIN_X, ENEMY_BEGIN_Y + ENEMY_RADIUS, ENEMY_RADIUS);
    } else if(renderer->aux2 == 3 ||  renderer->aux == 25 || renderer->aux == 26){
        RenderCreature(player, renderer, PLAYER_COMBAT_X, PLAYER_COMBAT_Y + PLAYER_COMBAT_RADIUS, PLAYER_COMBAT_RADIUS);
       RenderEnergyBar(player->energia, renderer->font2); 
        RenderEnemies(inimigos,2, total_inimigos, renderer, ENEMY_COMBAT_X, ENEMY_COMBAT_Y + ENEMY_COMBAT_RADIUS, ENEMY_COMBAT_RADIUS);
        RenderHand(renderer, player, carta, DISPLAY_WIDTH, DISPLAY_HEIGHT); 
   } if(renderer->aux > 27 && renderer->aux <= 30){
        RenderCreature(player, renderer, PLAYER_BEGIN_X, PLAYER_BEGIN_Y + PLAYER_RADIUS, PLAYER_RADIUS);
        RenderEnemies(inimigos,3, total_inimigos, renderer, ENEMY_BEGIN_X, ENEMY_BEGIN_Y + ENEMY_RADIUS, ENEMY_RADIUS);
    } else if(renderer->aux2 == 4 ||  renderer->aux == 31 || renderer->aux == 32 || renderer->aux == 33){
        RenderCreature(player, renderer, PLAYER_COMBAT_X, PLAYER_COMBAT_Y + PLAYER_COMBAT_RADIUS, PLAYER_COMBAT_RADIUS);
       RenderEnergyBar(player->energia, renderer->font2); 
        RenderEnemies(inimigos,3, total_inimigos, renderer, ENEMY_COMBAT_X, ENEMY_COMBAT_Y + ENEMY_COMBAT_RADIUS, ENEMY_COMBAT_RADIUS);
        RenderHand(renderer, player, carta, DISPLAY_WIDTH, DISPLAY_HEIGHT); 
   } if(renderer->aux > 34 && renderer->aux <= 38){
       RenderCreature(player, renderer, PLAYER_BEGIN_X, PLAYER_BEGIN_Y + PLAYER_RADIUS, PLAYER_RADIUS);
        RenderEnemies(inimigos,4, total_inimigos, renderer, ENEMY_BEGIN_X, ENEMY_BEGIN_Y + ENEMY_RADIUS, ENEMY_RADIUS);
   } else if(renderer->aux2 == 5 || renderer->aux == 39 || renderer->aux == 40){
        RenderCreature(player, renderer, PLAYER_COMBAT_X, PLAYER_COMBAT_Y + PLAYER_COMBAT_RADIUS, PLAYER_COMBAT_RADIUS);
       RenderEnergyBar(player->energia, renderer->font2); 
        RenderEnemies(inimigos,4, total_inimigos, renderer, ENEMY_COMBAT_X, ENEMY_COMBAT_Y + ENEMY_COMBAT_RADIUS, ENEMY_COMBAT_RADIUS);
        RenderHand(renderer, player, carta, DISPLAY_WIDTH, DISPLAY_HEIGHT); 
   } if(renderer->aux >= 41){
        RenderCreature(player, renderer, PLAYER_BEGIN_X+400, PLAYER_BEGIN_Y + PLAYER_RADIUS, PLAYER_RADIUS);
        RenderEnemies(inimigos,5, total_inimigos, renderer, ENEMY_BEGIN_X-300, PLAYER_BEGIN_Y + ENEMY_RADIUS+200, ENEMY_RADIUS-200);
   }

  al_set_target_backbuffer(renderer->display);
  al_draw_scaled_bitmap(renderer->display_buffer, 0, 0, DISPLAY_BUFFER_WIDTH, DISPLAY_BUFFER_HEIGHT, 0, 0, DISPLAY_WIDTH,DISPLAY_HEIGHT, 0);
  al_flip_display();
}

void ClearRenderer(Renderer* renderer, Jogador* player, Inimigo* inimigos, int total_inimigos, Carta* cartas, int total_cartas) {
    al_destroy_display(renderer->display);
    al_destroy_bitmap(renderer->display_buffer); 
    al_destroy_bitmap(renderer->background);
    al_destroy_bitmap(player->Jogador_sprite);
    for(int i = 0; i < total_inimigos; i++) {
        if (inimigos[i].Inimigo_sprite) {
            al_destroy_bitmap(inimigos[i].Inimigo_sprite);
            inimigos[i].Inimigo_sprite = NULL;
        }
    }
    // Destrói os bitmaps das cartas
    for(int i = 0; i < total_cartas; i++) {
        if (cartas[i].imagem_carta) {
            al_destroy_bitmap(cartas[i].imagem_carta);
            cartas[i].imagem_carta = NULL;
        }
    }
    al_destroy_font(renderer->font);
    al_destroy_font(renderer->font2); 
    al_destroy_bitmap(renderer->carta_verso);
}