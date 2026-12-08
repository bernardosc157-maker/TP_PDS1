// Biblioteca de renderização gráfica para o jogo usando Allegro 5
// Autor: Bernardo de Souza Cordeiro
// Data[ultima modificação]: 06/12/2025
#ifndef _RENDERER_H_
#define _RENDERER_H_

#include <allegro5/allegro5.h>
#include <allegro5/allegro_font.h>
#include "constants.h"
#include <stdbool.h> 

// Define os tipos de carta
typedef enum {
    ATAQUE,
    DEFESA,
    ESPECIAL
} TipoCarta;
// Define a estrutura da carta
typedef struct {
    ALLEGRO_BITMAP* imagem_carta;
    char nome[50];
    int custo_energia;
    TipoCarta tipo; 
    int carta_id;  
    int dano; 
    int defesa; 
} Carta;
// Define a estrutura do renderizador
typedef struct {
  ALLEGRO_DISPLAY* display;
  ALLEGRO_BITMAP* display_buffer;
  ALLEGRO_FONT* font; 
  ALLEGRO_FONT* font2; 
  ALLEGRO_BITMAP* background; 
  ALLEGRO_BITMAP* carta_verso; 
  int aux, aux2, aux3;  
} Renderer;
// Define a estrutura do jogador
typedef struct { 
   ALLEGRO_BITMAP* Jogador_sprite;
   int vida_max;
   int vida;
   int escudo;
   int pontos_combinados;
   int escudo_max;
   int energia;
   int energia_max;    
   int num_cartas_mao;
   int carta_selecionada_idx; 
   int carta_usada_idx;
   int discard_pile_count;
   int buy_pile_count;
   bool mao_embaralhada;
   int index_aux; 
    int frame_width;
    int frame_height;
    int current_frame;
    int frame_line;         
    double last_frame_time;
    double frame_delay;      
    int total_frames_in_line;  
    int deck_indices[TOTAL_CARTAS];  
    int deck_size;
    int hand_indices[MAX_CARDS_HAND];
    int discard_indices[TOTAL_CARTAS];
    int discard_size;
    char ultima_acao[50];
    double tempo_acao; 
    double tempo_limpa_acao;
    double tempo_morte;
} Jogador;
//Separa os inimigos em 2 tipos: fraco e forte
typedef enum {
    FRACO,
    FORTE
} TipoInimigo;
// Define a estrutura do inimigo
typedef struct {
   char nome[50];
   TipoInimigo tipo;  
   ALLEGRO_BITMAP* Inimigo_sprite; 
   int vida;
   int vida_max;
   int escudo;
   int escudo_max;
   int pontos_combinados; 
   int dano_round;
   int escudo_round;
   int estado_ciclo; 
    float offset_x;     
    float offset_y;     
    float pivot_x;     
    float pivot_y;     
    float scale_x;     
    float scale_y;     
    int frame_width;
    int frame_height;
    int current_frame;
    int frame_line;         
    double last_frame_time;
    double frame_delay;      
    int total_frames_in_line;  
    double tempo_morte; 
    char ultima_acao[50];
    int valor_acao;
    double tempo_acao; 
    double tempo_limpa_acao;
    int colunas_sprite;
    int linhas_sprite;
} Inimigo;
// Funções de renderização
void CarregarInimigos(Inimigo* inimigos, int* total_inimigos);
void FillRenderer(Renderer* renderer , Jogador* player, Carta *carta);
void background_selection(Renderer* renderer);
void Render(Renderer* renderer, Jogador* player, Inimigo* inimigos, int total_inimigos, Carta* carta); 
void ClearRenderer(Renderer* renderer, Jogador* player, Inimigo* inimigos, int total_inimigos, Carta* cartas, int total_cartas);
#endif