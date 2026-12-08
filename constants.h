// Constants.h
// Definições de constantes para o jogo
// Autor: Bernardo de Souza Cordeiro
// Data[ultima modificação]: 06/12/2025
#ifndef _CONSTANTS_H_
#define _CONSTANTS_H_

#define GAME_KEY_SEEN 1
#define GAME_KEY_DOWN 2

#define DISPLAY_BUFFER_WIDTH 1920.0
#define DISPLAY_BUFFER_HEIGHT 1080.0

#define DISPLAY_SCALE 0.90
#define DISPLAY_WIDTH DISPLAY_SCALE* DISPLAY_BUFFER_WIDTH
#define DISPLAY_HEIGHT DISPLAY_SCALE* DISPLAY_BUFFER_HEIGHT

#define DRAW_DECK_X 15
#define DRAW_DECK_Y 910

#define DECK_WIDTH 80
#define DECK_HEIGHT 80

//Define posição do jogador
#define PLAYER_BEGIN_X -100
#define PLAYER_BEGIN_Y -150
#define PLAYER_RADIUS 750
#define PLAYER_COMBAT_X 200
#define PLAYER_COMBAT_Y -120
#define PLAYER_COMBAT_RADIUS 350
//Define posição do inimigo
#define ENEMY_BEGIN_X 1200
#define ENEMY_BEGIN_Y -150
#define ENEMY_RADIUS 700
#define ENEMY_COMBAT_X 1200
#define ENEMY_COMBAT_Y -20
#define ENEMY_COMBAT_RADIUS 350
#define NUM_INIMIGOS 10

#define HEALTH_BAR_HEIGHT 30
#define HEALTH_BAR_BACKGROUND_EXTRA 1

#define HEALTH_BAR_RX 0
#define HEALTH_BAR_RY 0

#define NAME_BAR_HEIGHT 40.0f
#define NAME_BAR_BACKGROUND_EXTRA 1

#define NAME_BAR_RX 0
#define NAME_BAR_RY 0

#define HAND_BEGIN_X 200
#define HAND_BEGIN_Y 600
#define MAX_INIMIGOS 6
#define CARD_WIDTH 200.0f
#define CARD_HEIGHT 250.0f
#define DECK_CARD_WIDTH 500.0f
#define DECK_CARD_HEIGHT 500.0f
#define TOTAL_CARTAS 20
#define MAX_CARDS_HAND 5
#define CARD_SPACING 20.0f  
#define SELECTION_BORDER_THICKNESS 5.0f   
typedef enum {
  MOVE_LEFT = 0,
  MOVE_RIGHT = 1,
} CursorMovementDirection;

#endif