//Código principal do jogo em C usando Allegro 5
//Nome do jogo: Slay the spire - Neuróticos Edition
//Autor: Bernardo de Souza Cordeiro
//Data[ultima modificação]: 06/12/2025
//Link do repositório de arquivos(Jogo só funciona se você baixar todos os arquivos do repositório):https://drive.google.com/drive/u/0/folders/1BKrja1GA8xqeuqLxTw0j-mUy_Mhx9FtC
#include <allegro5/allegro5.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_ttf.h> 
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_acodec.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "constants.h"
#include "renderer.h"
#include "utils.h"
#include <time.h>
#ifdef _WIN32
#include <process.h> 
#endif
//Declaração de variáveis globais para o efeito de digitação
const char* texto_morte = "Você morreu! Game Over...\n \n Aperte enter para reiniciar o jogo.";
const char* texto_digitado0 = "Aperte ENTER para iniciar o jogo...";
const char* texto_digitado1 = "Situada na capital de Minas, no Brasil, Belo Horizonte \nabriga diversos mistérios e pessoas singulares. \nEspecialmente no underground da cidade, existem diversas \ntribos diferentes, que costumam coexistir \npacificamente. Um dos lugares mais frequentados\n é o que está no fundo da tela(torrre mister rock).\nEste local, que fica no centro da cidade, é onde diversos\n rockeiros e pessoas alternativas se encontram para curtir, \nse relacionar e fazer música.\n\n\nAperte ENTER para continuar...";
const char* texto_digitado2 = "Nosso herói nessa jornada, é um membro da tribo do\nDeath metal. Mais conhecido como Bernadeath, nosso herói \npossui poderes inatos do metal e muita determinação. \nComo um membro do metal, ele possui amigos do metal \ne uma namorada do metal.\n\n\nAperte ENTER para continuar...";
const char* texto_digitado3 = "Este é nosso herói, Bernadeath. Ele está prestes a embarcar em uma jornada épica \npara salvar sua namorada, Metalina, que foi sequestrada por uma tribo rival, os Posers.\nAperte ENTER para continuar...";
const char* texto_digitado4 = "Bernadeath precisara enfrentar diversos desafios e inimigos para resgatar Metalina, que está presa na torre mister rock. Além disso, após vencer todos os inimigos, segredos serão revelados.\n\n\nAperte ENTER para iniciar a aventura!";
const char* texto_digitado5 = "Aperte ENTER para prosseguir...";
const char* texto_digitado6 = "Você irá passar por 5 combates. Se conseguir vencer todos os oponentes, o jogo acaba e você resgata metalina. Caso contrário, não sobra nada para você...\nQue comecem os jogos!!\n\nDica:Para uma experiência completa, use fones de ouvido! \n\n\nAperte ENTER para prosseguir...";
const char* texto_digitado7 = "Você encontrou o seu 1° inimigo: o Tavas!(Nível: Fraco).\n\n\nAperte ENTER para continuar...";
const char* texto_digitado8 = "Tavas: Você vai sucumbir perante \nmeus poderes! \n\n\nAperte ENTER para continuar...";
const char* texto_digitado9 = "Bernardeath: Você não tem chances \ncontra mim! \n\n\nAperte ENTER para continuar...";
const char* texto_digitado10 = "Prepare-se para a batalha!\n\nLutem!!!!!!!!!!!!!!!! \n\nAperte ENTER para continuar...";
const char* texto_digitado11 = "Você derrotou o Tavas!\n\n\nAperte ENTER para continuar...";
const char* texto_digitado12 = "Prepare-se para o combate 2, a jornada continua!\n\nDigite ENTER para continuar...";
const char* texto_digitado13 = "Você encontrou o seu 2° inimigo: a Acid Nukita!(Nível: Fraco).\n\n\nAperte ENTER para continuar...";
const char* texto_digitado14 = "Acid Nukita: Você não passará daqui, metaleiro insignificante! \n\n\nAperte ENTER para continuar...";
const char* texto_digitado15 = "Bernardeath: Sua arrogância será sua ruína! \n\n\nAperte ENTER para continuar...";
const char* texto_digitado16 = "Prepare-se para a batalha!\n\nLutem!!!!!!!!!!!!!!!! \n\nAperte ENTER para continuar...";
const char* texto_digitado17 = "Você derrotou a Acid Nukita!\n\n\nAperte ENTER para continuar...";
const char* texto_digitado18 = "Prepare-se para o combate 3, Metalina está te esperando!\n\nDigite ENTER para continuar...";
const char* texto_digitado19 = "Você encontrou o seu 3° inimigo: o Icarox!(Nível: Forte).\n\n\nAperte ENTER para continuar...";
const char* texto_digitado20 = "Icarox: Prepare-se para enfrentar o poder do verdadeiro metal! \n\n\nAperte ENTER para continuar...";
const char* texto_digitado21 = "Bernardeath: Eu nunca recuarei diante de um desafio! \n\n\nAperte ENTER para continuar...";
const char* texto_digitado22 = "Prepare-se para a batalha!\n\nLutem!!!!!!!!!!!!!!!! \n\nAperte ENTER para continuar...";
const char* texto_digitado23 = "Você derrotou o Icarox!\n\n\nAperte ENTER para continuar...";
const char* texto_digitado24 = "Prepare-se para o combate 4, o tempo urge!\n\nDigite ENTER para continuar...";
const char* texto_digitado25 = "Você encontrou o seu 4° inimigo: a Miss Wolf!(Nível: Forte).\n\n\nAperte ENTER para continuar...";
const char* texto_digitado26 = "Miss Wolf: Você não é páreo para minha fúria! \n\n\nAperte ENTER para continuar...";
const char* texto_digitado27 = "Bernardeath: O meu metal prevalecerá contra seus feitiços! \n\n\nAperte ENTER para continuar...";
const char* texto_digitado28 = "Prepare-se para a batalha!\n\nLutem!!!!!!!!!!!!!!!! \n\nAperte ENTER para continuar...";
const char* texto_digitado29 = "Você derrotou a Miss Wolf!\n\n\nAperte ENTER para continuar...";
const char* texto_digitado30 = "Prepare-se para o combate 5, estamos quase lá!\n\nDigite ENTER para continuar...";
const char* texto_digitado31 = "Você encontrou o seu 5° inimigo: o Lord Raahl!(Nível: Muito Forte).\n\n\nAperte ENTER para continuar...";
const char* texto_digitado32 = "Lord Raahl: Você jamais salvará a sua amada! \n\n\nAperte ENTER para continuar...";
const char* texto_digitado33 = "Bernardeath: Eu lutarei até o fim para resgatar Metalina! \n\n\nAperte ENTER para continuar...";
const char* texto_digitado34 = "Prepare-se para a batalha!\n\nLutem!!!!!!!!!!!!!!!! \n\nAperte ENTER para continuar...";
const char* texto_digitado35 = "Você derrotou o Lord Raahl!\n\n\nAperte ENTER para continuar...";
const char* texto_digitado36 = "Você resgatou Metalina! Parabéns, herói do metal!\n\n\nAperte ENTER para continuar...";
const char* texto_digitado37 = "Você completou o jogo!\n\n\nAperte ENTER para reiniciar...";
int letras_mostradas = 0;
extern int ref, ref_array[];
double tempo_ultimo = 0;
double intervalo = 0.05; // segundos entre cada letra
bool c_pressed_last_frame = false; // variável global ou persistente
void ApplyDamage(int* vida, int* escudo, int dano_recebido) {
    
    // 1. O dano absorvido pelo escudo é o escudo atual ou o dano total, o que for menor.
    // Exemplo: se escudo=20 e dano=30, absorve 20.
    // Exemplo: se escudo=40 e dano=30, absorve 30.
    int dano_absorvido_pelo_escudo = (*escudo > dano_recebido) ? dano_recebido : *escudo;

    // 2. Reduz o escudo pelo dano absorvido.
    *escudo -= dano_absorvido_pelo_escudo;

    // 3. Calcula o dano restante que passará pelo escudo e atingirá a vida.
    int dano_restante = dano_recebido - dano_absorvido_pelo_escudo;
    
    // LOG (opcional, pode ser removido após o debug)
    printf("Dano recebido: %d | Escudo absorveu: %d | Dano na Vida: %d\n", 
           dano_recebido, dano_absorvido_pelo_escudo, dano_restante);

    // 4. Aplica o dano restante à vida.
    if (dano_restante > 0) {
        *vida -= dano_restante;
    }

    // 5. Garante que a vida não seja negativa.
    if (*vida < 0) {
        *vida = 0;
    }

    // Se vida=50, escudo=20, dano=30:
    // *vida se torna 40.
    // *escudo se torna 0.
} 
//Funções de música e sons
void TrocaMusica(Renderer* renderer, ALLEGRO_SAMPLE_INSTANCE** musica_inst, 
    ALLEGRO_SAMPLE_INSTANCE** musica2_inst, ALLEGRO_SAMPLE_INSTANCE** musica3_inst, 
    ALLEGRO_SAMPLE* musica, ALLEGRO_SAMPLE* musica2, ALLEGRO_SAMPLE* musica3) {
    if(renderer->aux >= 14){
        if (*musica_inst && al_get_sample_instance_playing(*musica_inst)) {
            al_stop_sample_instance(*musica_inst); 
            al_destroy_sample_instance(*musica_inst);
            *musica_inst = NULL;
            *musica3_inst = al_create_sample_instance(musica3);
            al_set_sample_instance_playmode(*musica3_inst, ALLEGRO_PLAYMODE_LOOP);
            al_attach_sample_instance_to_mixer(*musica3_inst, al_get_default_mixer());
            al_set_sample_instance_gain(*musica3_inst, 0.70f);
            al_play_sample_instance(*musica3_inst); 
        }
    } else if (renderer->aux > 6 && renderer->aux < 12) {
        if (*musica_inst && al_get_sample_instance_playing(*musica_inst)) {
            al_stop_sample_instance(*musica_inst); 
            al_destroy_sample_instance(*musica_inst);
            *musica_inst = NULL;
            *musica2_inst = al_create_sample_instance(musica2);
            al_set_sample_instance_playmode(*musica2_inst, ALLEGRO_PLAYMODE_LOOP);
            al_attach_sample_instance_to_mixer(*musica2_inst, al_get_default_mixer());
            al_set_sample_instance_gain(*musica2_inst, 0.70f);
            al_play_sample_instance(*musica2_inst); 
        }
    } else {
        if (*musica2_inst && al_get_sample_instance_playing(*musica2_inst)) {
            al_stop_sample_instance(*musica2_inst); 
            al_destroy_sample_instance(*musica2_inst);
            *musica2_inst = NULL;
            *musica_inst = al_create_sample_instance(musica);
            al_set_sample_instance_playmode(*musica_inst, ALLEGRO_PLAYMODE_LOOP);
            al_attach_sample_instance_to_mixer(*musica_inst, al_get_default_mixer());
            al_set_sample_instance_gain(*musica_inst, 1.0f);
            al_play_sample_instance(*musica_inst); 
        }
    }
}
void PlayPlayerSom(ALLEGRO_SAMPLE* Player_Som, ALLEGRO_SAMPLE_ID* Player_SomID) {
    al_play_sample(Player_Som, 0.5, -1.0, 1.0, ALLEGRO_PLAYMODE_ONCE, Player_SomID);
}
void PlayEnemySom(ALLEGRO_SAMPLE* Enemy_Som, ALLEGRO_SAMPLE_ID* Enemy_SomID) {
    al_play_sample(Enemy_Som, 0.5, 1.0, 1.0, ALLEGRO_PLAYMODE_ONCE, Enemy_SomID);
}
void PlaySelectSound(ALLEGRO_SAMPLE* Select, ALLEGRO_SAMPLE_ID* SelectID) {
    al_play_sample(Select, 0.5, 1.0, 1.0, ALLEGRO_PLAYMODE_ONCE, SelectID);
}
void ApplyDamageToPlayer(Jogador* player, int dano) {
    ApplyDamage(&(player->vida), &(player->escudo), dano);
}

void ApplyDamageToEnemie(Inimigo* inimigos,int dano, int inimigo_atual) {
    ApplyDamage(&(inimigos[inimigo_atual].vida), &(inimigos[inimigo_atual].escudo), dano);
}

void cartas_no_deck(Jogador* player, Carta* carta) {
    if (player->deck_size == 0 && player->discard_size > 0) {
        for (int i = 0; i < player->discard_size; i++) {
            player->deck_indices[i] = player->discard_indices[i];
            player->discard_indices[i] = -1; // Limpa o descarte!
        }
        player->deck_size = player->discard_size;
        player->discard_size = 0;
        ShuffleArray(player->deck_indices, player->deck_size); // EMBARALHA!
        player->buy_pile_count = player->deck_size;
        printf("Deck vazio! Reembaralhando descarte para o deck.\n");
        player->discard_pile_count = 0;
    }
}
void comprar_carta(Jogador* player, Carta* carta) {
    if (player->deck_size > 0 && player->num_cartas_mao < MAX_CARDS_HAND) {
        int carta_idx = player->deck_indices[player->deck_size - 1];
        player->hand_indices[player->num_cartas_mao] = carta_idx;
        player->num_cartas_mao++;
        player->deck_size--; 
        player->buy_pile_count = player->deck_size;
    }
}
void carta_efeito(Jogador* player, Inimigo* inimigos, int inimigo_atual, Carta* carta, int carta_idx, ALLEGRO_SAMPLE* Som, ALLEGRO_SAMPLE_ID* SomID) {
    Carta* selected_card = &carta[carta_idx];

    switch (selected_card->tipo) {
        case ATAQUE:
            ApplyDamageToEnemie(inimigos, selected_card->dano, inimigo_atual);
            if(inimigos[inimigo_atual].vida > 0) {
                PlayEnemySom(Som, SomID);
            }else{
                inimigos[inimigo_atual].vida = 0; // Garante que a vida não fique negativa
                PlayEnemySom(Som, SomID);
            }
            break;
        case DEFESA:
            player->escudo += selected_card->defesa;
            if (player->escudo > player->escudo_max) {
                player->escudo = player->escudo_max; // Limita ao máximo
            }
            PlayPlayerSom(Som, SomID);
            break;
        case ESPECIAL:  
            player->escudo += selected_card->defesa;
            player->vida += selected_card->dano;
            if (player->escudo > player->escudo_max) {
                player->escudo = player->escudo_max; // Limita ao máximo
            }
            if( player->vida > player->vida_max) {
                player->vida = player->vida_max; // Limita ao máximo
            } 
            PlayPlayerSom(Som, SomID);
            break;
        default:
            printf("Tipo de carta desconhecido!\n");
            break;
    }
}
void SelecionaCartas(Jogador* player, unsigned char* keyboard_keys, ALLEGRO_SAMPLE* Select, ALLEGRO_SAMPLE_ID* SelectID) {
    if (player->num_cartas_mao <= 0) return; // Não há cartas para selecionar

    // Seleção para a direita
    if (keyboard_keys[ALLEGRO_KEY_RIGHT]) {
        al_play_sample(Select, 1.0, 1.0, 1.0, ALLEGRO_PLAYMODE_ONCE, SelectID);
        player->carta_selecionada_idx++;
        if (player->carta_selecionada_idx >= player->num_cartas_mao) {
            player->carta_selecionada_idx = 0;
        }
        ClearKeyboardKeys(keyboard_keys);
    }
    // Seleção para a esquerda
    else if (keyboard_keys[ALLEGRO_KEY_LEFT]) {
        al_play_sample(Select, 1.0, -1.0, 1.0, ALLEGRO_PLAYMODE_ONCE, SelectID);
        player->carta_selecionada_idx--;
        if (player->carta_selecionada_idx < 0) {
            player->carta_selecionada_idx = player->num_cartas_mao - 1;
        }
        ClearKeyboardKeys(keyboard_keys);
    }
}
void TurnoInimigo(Jogador* player, Inimigo* inimigos,int inimigo_atual, int total_inimigos) {
    if (inimigos[inimigo_atual].estado_ciclo == 0 || inimigos[inimigo_atual].estado_ciclo == 1) {
            // Ataque fixo
            inimigos[inimigo_atual].valor_acao = inimigos[inimigo_atual].dano_round;
            sprintf(inimigos[inimigo_atual].ultima_acao, "Atacar (%d)", inimigos[inimigo_atual].valor_acao);
        } else if (inimigos[inimigo_atual].estado_ciclo == 2) {
            // Defesa fixa
            inimigos[inimigo_atual].valor_acao = inimigos[inimigo_atual].escudo_round;
            sprintf(inimigos[inimigo_atual].ultima_acao, "Escudo (%d)", inimigos[inimigo_atual].valor_acao);
        }

        inimigos[inimigo_atual].tempo_acao = al_get_time();

        // Avança o ciclo (0->1->2->0...)
        inimigos[inimigo_atual].estado_ciclo = (inimigos[inimigo_atual].estado_ciclo + 1) % 3;
}
void TurnoJogador(
    Jogador* player,
    Inimigo* inimigos,
    int total_inimigos, 
    int inimigo_atual,
    Carta* carta,
    int* ref_array,
    unsigned char* keyboard_keys,
    ALLEGRO_SAMPLE* som3,
    ALLEGRO_SAMPLE_ID* som_2ID,
    ALLEGRO_SAMPLE* Select,
    ALLEGRO_SAMPLE_ID* SelectID,
    ALLEGRO_SAMPLE* Tavas_Dor,
    ALLEGRO_SAMPLE_ID Tavas_DorID,
    ALLEGRO_SAMPLE* Escudo,
    ALLEGRO_SAMPLE_ID EscudoID,
    ALLEGRO_SAMPLE* Especial,
    ALLEGRO_SAMPLE_ID EspecialID,
    int* turno
) {
    // Verifica se o jogador não pode jogar nenhuma carta da mão
    bool pode_jogar = false;
    for (int i = 0; i < 5; i++) {
        int idx = ref_array[i];
        if (idx != -1 && carta[idx].custo_energia <= player->energia) {
            pode_jogar = true;
            break;
        }
    }
    if (!pode_jogar && player->num_cartas_mao > 0) {
        // Descarta todas as cartas da mão
        for (int i = 0; i < 5; i++) {
            int idx = ref_array[i];
            if (idx != -1) {
                if (player->discard_size < TOTAL_CARTAS) {
                    player->discard_indices[player->discard_size++] = idx;
                    player->discard_pile_count++;
                }
                ref_array[i] = -1;
                player->hand_indices[i] = -1;
            }
        }
        player->num_cartas_mao = 0;

        // Reabastece deck se estiver vazio
        cartas_no_deck(player, carta);

        // Compra novas cartas para a mão
        for (int i = 0; i < 5; i++) {
            cartas_no_deck(player, carta);
            if (player->deck_size > 0) {
                comprar_carta(player, carta);
                ref_array[i] = player->hand_indices[i];
            } else {
                ref_array[i] = -1;
                player->hand_indices[i] = -1;
            }
        }
        player->num_cartas_mao = 5;

        *turno = 2; // passa turno ao inimigo
        TurnoInimigo(player, inimigos, inimigo_atual, total_inimigos);
        ClearKeyboardKeys(keyboard_keys);
        return;
    }
    if (keyboard_keys[ALLEGRO_KEY_ENTER]) {
        al_play_sample(som3, 0.5, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, som_2ID); 
        int sel = player->carta_selecionada_idx;     // posição 0..4 na mão
        int usado_idx = ref_array[sel];              // índice real no array carta[]

        if (usado_idx != -1) {
            Carta* selected = &carta[usado_idx];
            strcpy(player->ultima_acao, selected->nome); // Salva nome da carta
            player->tempo_acao = al_get_time(); // Marca tempo da ação
            // Verifica energia suficiente
            if (selected->custo_energia > player->energia) {
                printf("Energia insuficiente! Precisa %d, possui %d.\n", selected->custo_energia, player->energia);
                PlaySelectSound(Select, SelectID);
                ClearKeyboardKeys(keyboard_keys);
                return;
            }
            //Seleciona o som a ser enviado para a função carta_efeito
            ALLEGRO_SAMPLE* som_efeito = NULL;
            ALLEGRO_SAMPLE_ID som_efeitoID;
            if (selected->tipo == ATAQUE && inimigos[inimigo_atual].vida > 0) {
                som_efeito = Tavas_Dor; // som de ataque
                som_efeitoID = Tavas_DorID;
            } else if (selected->tipo == DEFESA) {
                som_efeito = Escudo; // som de defesa
                som_efeitoID = EscudoID;
            } else {
                som_efeito = Especial; // som padrão para especial
                som_efeitoID = EspecialID;
            } 
            // Consome energia e aplica efeito
            player->energia -= selected->custo_energia;
            carta_efeito(player, inimigos, inimigo_atual, carta, usado_idx, som_efeito, &som_efeitoID);

            // Envia para descarte
            if (player->discard_size < TOTAL_CARTAS) {
                player->discard_indices[player->discard_size++] = usado_idx;
            }
            player->discard_pile_count++;

            // Marca o slot vazio e compacta visualmente
            ref_array[sel] = -1;
            int write = 0;
            for (int read = 0; read < 5; read++) {
                if (ref_array[read] != -1) ref_array[write++] = ref_array[read];
            }
            while (write < 5) ref_array[write++] = -1;

            if (player->num_cartas_mao > 0) player->num_cartas_mao--;
            player->carta_usada_idx = sel;
        }
        if(player->energia <= 0){
            player->energia = 0;
            // Descarta todas as cartas restantes da mão
            for (int i = 0; i < 5; i++) {
                int idx = ref_array[i];
                if (idx != -1) {
                    if (player->discard_size < TOTAL_CARTAS) {
                        player->discard_indices[player->discard_size++] = idx;
                        player->discard_pile_count++;
                    }
                    ref_array[i] = -1;
                    player->hand_indices[i] = -1;
                }
            }
            player->num_cartas_mao = 0;

            // Reabastece deck se estiver vazio
            cartas_no_deck(player, carta);

            // Compra novas cartas para a mão
            for (int i = 0; i < 5; i++) {
                cartas_no_deck(player, carta);
                if (player->deck_size > 0) {
                    comprar_carta(player, carta);
                    ref_array[i] = player->hand_indices[i];
                } else {
                    ref_array[i] = -1;
                    player->hand_indices[i] = -1;
                }
            }
            player->num_cartas_mao = 5;

            *turno = 2; // passa turno ao inimigo
            TurnoInimigo(player, inimigos, inimigo_atual, total_inimigos);
        }
        ClearKeyboardKeys(keyboard_keys);
    }
} 
void MataTeste(Jogador* player, Inimigo* inimigos, int inimigo_atual, unsigned char* keyboard_keys, 
               ALLEGRO_SAMPLE* Player_Dor, ALLEGRO_SAMPLE_ID* Player_DorID) {
    // Teste de morte quase instantânea do player (tecla X)
    if (keyboard_keys[ALLEGRO_KEY_X]) { 
        player->vida = 1; 
        player->escudo = 0; 
        PlayPlayerSom(Player_Dor, Player_DorID);
        ClearKeyboardKeys(keyboard_keys); 
        return;
    }
    // Teste de derrota imediata do inimigo (tecla SPACE)
    if (keyboard_keys[ALLEGRO_KEY_SPACE]) {
        inimigos[inimigo_atual].vida = 0; 
        inimigos[inimigo_atual].escudo = 0;
        PlayEnemySom(Player_Dor, Player_DorID); 
        ClearKeyboardKeys(keyboard_keys);
        return;
    }
    // Teste de derrota imediata do player (tecla K)
    if (keyboard_keys[ALLEGRO_KEY_K]) {
        player->vida = 0; 
        player->escudo = 0;  
        ClearKeyboardKeys(keyboard_keys); 
        return;
    }
}

int main() {
  //Declaraação de variáveis
  int done = 0, redraw = 0, jogador = 1, inimigo = 1, turno = 1, combates_vencidos = 0; 
  int combate = 0;
  unsigned char keyboard_keys[ALLEGRO_KEY_MAX] = {0};
      // Seed simples baseada no tempo
    unsigned int seed = (unsigned int)time(NULL);
#ifdef _WIN32
    // Mistura com o PID para reduzir repetição entre execuções próximas
    seed ^= (unsigned int)_getpid();
#endif
    srand(seed);
  ALLEGRO_EVENT event;
  Renderer renderer;
  Jogador player;
  Inimigo inimigos[MAX_INIMIGOS];
  int total_inimigos = 6, inimigo_atual = 0;
  Carta carta[TOTAL_CARTAS];
  //Inicialização dos atributos do jogador e inimigo 
  player.vida = 100;
  player.num_cartas_mao = 5;
  player.vida_max = 100;
  player.escudo_max = 50;
  player.energia_max = 3;          
  player.energia = player.energia_max; 
  // Inicialização do Allegro
  must_init(al_init(), "allegro");
  must_init(al_init_image_addon(), "allegro");
  must_init(al_init_primitives_addon(), "primitives");
  must_init(al_install_keyboard(), "keyboard");
  must_init(al_install_audio(), "audio");
  must_init(al_init_acodec_addon(), "audio codecs");
  must_init(al_reserve_samples(16), "reserve samples");
  // Carregue a música
  ALLEGRO_SAMPLE* musica = al_load_sample("Musicas/MenuMusic.ogg");
  ALLEGRO_SAMPLE* musica2 = al_load_sample("Musicas/Combate1.wav");
  ALLEGRO_SAMPLE* musica3 = al_load_sample("Musicas/Combate2.wav");
  ALLEGRO_SAMPLE* som1 = al_load_sample("Sons/tiro.ogg");
  ALLEGRO_SAMPLE* Morte_Player = al_load_sample("Sons/Morto.ogg");
  ALLEGRO_SAMPLE* som3 = al_load_sample("Musicas/Comandos.wav");
  ALLEGRO_SAMPLE* Tavas_Dor = al_load_sample("Sons/TavasDor.wav");
  ALLEGRO_SAMPLE* Player_Dor = al_load_sample("Sons/DorJogador.wav");
  ALLEGRO_SAMPLE* Inimigo_Morte = al_load_sample("Sons/Inimigo_Morte.wav");
  ALLEGRO_SAMPLE* Select = al_load_sample("Sons/Select.wav");
  ALLEGRO_SAMPLE* Escudo = al_load_sample("Sons/Escudo.wav");
  ALLEGRO_SAMPLE* Especial = al_load_sample("Sons/Especial.wav");
  ALLEGRO_SAMPLE* Tavas_Atk = al_load_sample("Sons/Tavas_Atk.wav");
  ALLEGRO_SAMPLE* Femea_Atak = al_load_sample("Sons/Femea_Atak.wav");
  ALLEGRO_SAMPLE* Femea_Dor = al_load_sample("Sons/Femea_Dor.wav");
  ALLEGRO_SAMPLE* Femea_Morte = al_load_sample("Sons/Femea_morte.wav");
  if (!musica) {
    fprintf(stderr, "Erro ao carregar a musica! Caminho: %s\n", "Musicas/MenuMusic.ogg");
    exit(1);
  }
  if (!musica2) {
    fprintf(stderr, "Erro ao carregar a musica! Caminho: %s\n", "Musicas/Combate1.wav");
    exit(1);
  }
  if (!som1) {
    fprintf(stderr, "Erro ao carregar a musica! Caminho: %s\n", "Sons/tiro.ogg");
    exit(1);
  }
  if (!Morte_Player) {
    fprintf(stderr, "Erro ao carregar a musica! Caminho: %s\n", "Sons/Morto.ogg");
    exit(1);
  }
  if (!som3) {
    fprintf(stderr, "Erro ao carregar a musica! Caminho: %s\n", "Musicas/Comandos.wav");
    exit(1);
  }
  if (!Tavas_Dor) {
    fprintf(stderr, "Erro ao carregar a musica! Caminho: %s\n", "Sons/TavasDor.wav");
    exit(1);
  }
  if (!Player_Dor) {
    fprintf(stderr, "Erro ao carregar a musica! Caminho: %s\n", "Sons/DorJogador.wav");
    exit(1);
  }
  if (!Inimigo_Morte) {
    fprintf(stderr, "Erro ao carregar a musica! Caminho: %s\n", "Sons/Inimigo_Morte.wav");
    exit(1);
  }
  if (!Select) {
    fprintf(stderr, "Erro ao carregar a musica! Caminho: %s\n", "Sons/Select.wav");
    exit(1);
  }
  if (!Escudo) {
    fprintf(stderr, "Erro ao carregar a musica! Caminho: %s\n", "Sons/Escudo.wav");
    exit(1); 
  }
if (!Especial) {
    fprintf(stderr, "Erro ao carregar a musica! Caminho: %s\n", "Sons/Especial.wav");
    exit(1);
}
if (!Tavas_Atk) {
    fprintf(stderr, "Erro ao carregar a musica! Caminho: %s\n", "Sons/Tavas_Atk.wav");
    exit(1);
}
if (!musica3) {
    fprintf(stderr, "Erro ao carregar a musica! Caminho: %s\n", "Musicas/Combate2.wav");
    exit(1);
}
if (!Femea_Atak) {
    fprintf(stderr, "Erro ao carregar a musica! Caminho: %s\n", "Sons/Femea_Atak.wav");
    exit(1);
}
if (!Femea_Dor) {
    fprintf(stderr, "Erro ao carregar a musica! Caminho: %s\n", "Sons/Femea_Dor.wav");
    exit(1);
}
if (!Femea_Morte) {
    fprintf(stderr, "Erro ao carregar a musica! Caminho: %s\n", "Sons/Femea_morte.wav");
    exit(1);
}
  // Toque a música em loop
  ALLEGRO_SAMPLE_ID som_ID, som_2ID, som_3ID, Tavas_DorID, Player_DorID, Inimigo_MorteID, Morte_PlayerID, SelectID, EscudoID;
  ALLEGRO_SAMPLE_ID EspecialID, Tavas_AtkID, Femea_AtakID, Femea_DorID, Femea_MorteID;
  ALLEGRO_SAMPLE_INSTANCE* musica_inst = NULL, *musica2_inst = NULL, *musica3_inst = NULL; 
//Carrega a música do menu
  musica_inst = al_create_sample_instance(musica);
  al_set_sample_instance_playmode(musica_inst, ALLEGRO_PLAYMODE_LOOP);
  al_attach_sample_instance_to_mixer(musica_inst, al_get_default_mixer());
  al_set_sample_instance_gain(musica_inst, 1.0f);
//Carrega a música de combate
  musica2_inst = al_create_sample_instance(musica2);
  musica3_inst = al_create_sample_instance(musica3);


  //Toca a música do menu
  al_play_sample_instance(musica_inst); // começa a tocar em loop
  
  // Inicializa os addons de fonte
  must_init(al_init_font_addon(), "font addon");
  must_init(al_init_ttf_addon(), "ttf addon");
  //Inicia o contador de tempo 
  ALLEGRO_TIMER* timer = al_create_timer(1.0 / 60.0);
  must_init(timer, "timer");
  //Inicia o sistema de eventos
  ALLEGRO_EVENT_QUEUE* queue = al_create_event_queue();
  must_init(queue, "queue");

  al_register_event_source(queue, al_get_keyboard_event_source());
  al_register_event_source(queue, al_get_timer_event_source(timer));
  al_set_new_display_option(ALLEGRO_SAMPLE_BUFFERS, 1, ALLEGRO_SUGGEST);
  al_set_new_display_option(ALLEGRO_SAMPLES, 8, ALLEGRO_SUGGEST);
  al_set_new_bitmap_flags(ALLEGRO_MIN_LINEAR | ALLEGRO_MAG_LINEAR);
  
  ClearKeyboardKeys(keyboard_keys);
  renderer.aux = 0;
  renderer.aux2 = 0;
  renderer.aux3 = 0;
  renderer.display = al_create_display(DISPLAY_WIDTH, DISPLAY_HEIGHT);
  must_init(renderer.display, "display");

  renderer.display_buffer = al_create_bitmap(DISPLAY_BUFFER_WIDTH, DISPLAY_BUFFER_HEIGHT);
  must_init(renderer.display_buffer, "display buffer");
  FillRenderer(&renderer, &player, carta);
  CarregarInimigos(inimigos, &total_inimigos);
  background_selection(&renderer);
  al_register_event_source(queue, al_get_display_event_source(renderer.display));
  renderer.font  = al_load_ttf_font("Fontes/OLDENGL.ttf", 48, 0);
  must_init(renderer.font, "font OLDENGL");

  renderer.font2 = al_load_ttf_font("Fontes/arial.ttf", 24, 0);
  must_init(renderer.font2, "font arial");

  al_start_timer(timer);
  printf("Iniciando o jogo...\n");
  while (1) {
   al_wait_for_event(queue, &event);
    switch (event.type) {
        case ALLEGRO_EVENT_TIMER:
            redraw = 1;
            
            // 1. MAPEAMENTO DE TEXTO 
            // É necessário saber qual é o texto atual ANTES de processar o Enter.
            const char* texto_atual = NULL;
            switch (renderer.aux) { 
                case 0: texto_atual = texto_digitado0; break;
                case 1: texto_atual = texto_digitado1; break;
                case 2: texto_atual = texto_digitado2; break;
                case 3: texto_atual = texto_digitado3; break;
                case 4: texto_atual = texto_digitado4; break;
                case 5: texto_atual = texto_digitado5; break;
                case 6: texto_atual = texto_digitado6; break;
                case 7: texto_atual = texto_digitado7; break;
                case 8: texto_atual = texto_digitado8; break;
                case 9: texto_atual = texto_digitado9; break;
                case 10: texto_atual = texto_digitado10; break;
                case 12: 
                    if(player.vida > 0){
                        texto_atual = texto_digitado11; 
                    } else {
                        texto_atual = texto_morte;
                    }
                break; 
                case 13:texto_atual = texto_digitado12; break;
                case 14: texto_atual = texto_digitado13; break;
                case 15: texto_atual = texto_digitado14; break;
                case 16: texto_atual = texto_digitado15; break;
                case 17: texto_atual = texto_digitado16; break;
                case 18:
                    if(player.vida > 0){
                        texto_atual = texto_digitado11; 
                    } else {
                        texto_atual = texto_morte;
                    }
                break;
                case 19: texto_atual = texto_digitado17; break;
                case 20: texto_atual = texto_digitado18; break;
                case 21: texto_atual = texto_digitado19; break;
                case 22: texto_atual = texto_digitado20; break;
                case 23: texto_atual = texto_digitado21; break;
                case 24: texto_atual = texto_digitado22; break;
                case 25: 
                    if(player.vida > 0){
                        texto_atual = texto_digitado11; 
                    } else {
                        texto_atual = texto_morte;
                    }
                break;
                case 26: texto_atual = texto_digitado23; break;
                case 27: texto_atual = texto_digitado24; break;
                case 28: texto_atual = texto_digitado25; break;
                case 29: texto_atual = texto_digitado26; break;
                case 30: texto_atual = texto_digitado27; break;
                case 31: texto_atual = texto_digitado28; break;
                case 32:
                    if(player.vida > 0){
                        texto_atual = texto_digitado11; 
                    } else {
                        texto_atual = texto_morte;
                    }
                break;
                case 33: texto_atual = texto_digitado29; break; 
                case 34: texto_atual = texto_digitado30; break;
                case 35: texto_atual = texto_digitado31; break;
                case 36: texto_atual = texto_digitado32; break;
                case 37: texto_atual = texto_digitado33; break;
                case 38: texto_atual = texto_digitado34; break; 
                case 40: texto_atual = texto_digitado35; break;
                case 41: texto_atual = texto_digitado36; break;
                case 42: texto_atual = texto_digitado37; break;
                default: 
                break;
            } 
            if (player.vida <= 0) {
                texto_atual = texto_morte; 
            }
            // Fim do bloco de mapeamento de texto.

            if (keyboard_keys[ALLEGRO_KEY_Q]) {
                done = 1;
                printf("Saindo do jogo...\n");
                break;
            }
            //Ao apertar C, todas as cartas são embaralhadas novamente no deck
            if (keyboard_keys[ALLEGRO_KEY_C]) {
                printf("Embaralhando todas as cartas de volta ao deck...\n");
                for (int i = 0; i < player.discard_size; i++) {
                    player.deck_indices[player.deck_size++] = player.discard_indices[i];
                    player.discard_indices[i] = -1;  
                }
                player.discard_size = 0;
                player.discard_pile_count = 0;
                player.buy_pile_count = player.deck_size;
                
                ShuffleArray(player.deck_indices, player.deck_size);  
                ClearKeyboardKeys(keyboard_keys);
            }
            // 2. LÓGICA DE ENTER (SKIP/AVANÇAR)
            if (keyboard_keys[ALLEGRO_KEY_ENTER]) {
                bool key_was_used = false;

                if (texto_atual) {
                    size_t comprimento_total = strlen(texto_atual); 

                    // A. Lógica de PULAR DIGITAÇÃO (Se o texto não terminou)
                    if (letras_mostradas < (int)comprimento_total) {
                        letras_mostradas = (int)comprimento_total;
                        key_was_used = true;
                    } 
                    // B. Lógica de AVANÇAR DIÁLOGO (Se o texto terminou)
                    else {
                    
                        // Bloco original 1: Progressão Inicial/Setup (aux <= 3 ou aux == -1)
                        if ((renderer.aux <= 3 && renderer.aux2 == 0 && renderer.aux >=0) || renderer.aux == -1) { 
                            renderer.aux++;
                            player.vida = 100;
                            player.energia = 2;
                            player.escudo = 10;
                            player.carta_selecionada_idx = 0; // Nenhuma carta selecionada inicialmente
                            player.carta_usada_idx = -1; // Nenhuma carta usada inicialmente
                            player.pontos_combinados = player.vida + player.escudo;
                            player.discard_pile_count = 0;
                            player.buy_pile_count = 15;
                            player.mao_embaralhada = false;
                            player.num_cartas_mao = 5; 
                            for (int i = 0; i < TOTAL_CARTAS; i++) {
                                player.discard_indices[i] = -1;
                            }
                            player.discard_size = 0; 
                            jogador = 1;
                            inimigo = 1;
                            al_play_sample(som1, 0.5, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, &som_ID);
                            background_selection(&renderer);
                            letras_mostradas = 0; // Zera para o próximo texto
                            key_was_used = true; 
                        } 
                        // Bloco original 2: Progressão no Jogo (aux >= 3)
                        else if (renderer.aux >= 3 && renderer.aux2 == 0 && jogador == 1) {
                            renderer.aux++;
                            al_play_sample(som1, 0.5, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, &som_ID);
                            background_selection(&renderer);
                            printf("Enter pressionado na tela do jogo.\n");
                            printf("Render aux: %d\n", renderer.aux);
                            letras_mostradas = 0; // Zera para o próximo texto
                            key_was_used = true; 
                        }                  
                        //Inicio do combate 2 após o diálogo 17
                        if(renderer.aux == 18 && renderer.aux2 == 0 && jogador == 1 && combate == 0){
                            combate = 2;
                            inimigo = 1;
                            printf("Iniciando combate 2...\n");
                            key_was_used = true;
                        } 
                        //Inicio do combate 3 após o diálogo 24
                        if(renderer.aux == 25 && renderer.aux2 == 0 && jogador == 1 && combate == 0){
                            combate = 3;
                            inimigo = 1;
                            printf("Iniciando combate 3...\n");
                            key_was_used = true;
                        }
                        //Inicio do combate 4 após o diálogo 32
                        if(renderer.aux == 32 && renderer.aux2 == 0 && jogador == 1 && combate == 0){
                            combate = 4;
                            inimigo = 1;
                            printf("Iniciando combate 4...\n");
                            key_was_used = true;
                        }
                        if(renderer.aux == 39 && renderer.aux2 == 0 && jogador == 1 && combate == 0){
                            combate = 5;
                            inimigo = 1;
                            printf("Iniciando combate 5...\n");
                            key_was_used = true;
                        }
                        // Inicia o combate 1 se estiver na tela correta
                        if(renderer.aux == 11){
                            combate = 1;
                            printf("Iniciando combate 1...\n");
                            key_was_used = true;
                        } 

                    }
                } 
                
                // C. Bloco original 3: Reiniciar Jogo (Se o jogador está morto e pressionou Enter)
                if (jogador == 0 && !key_was_used || renderer.aux3 == 1) {
                    al_play_sample(som1, 0.5, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, &som_ID);
                    printf("Reiniciando o jogo...\n");
                    renderer.aux = -1;
                    renderer.aux2 = 0; 
                    renderer.aux3 = 0;
                    jogador = 0;
                    combate = 0;
                    background_selection(&renderer);    
                    CarregarInimigos(inimigos, &total_inimigos);
                    key_was_used = true; 
                }
                if(inimigos[inimigo_atual].vida <= 0 && jogador == 1 && !key_was_used && renderer.aux2 == 1){
                    inimigo = 0;
                    al_play_sample(Inimigo_Morte, 0.5, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, &Inimigo_MorteID);
                    printf("Inimigo derrotado!\n");
                    key_was_used = true;
                    
                }
                if(key_was_used) {
                    ClearKeyboardKeys(keyboard_keys);
                    break; // Sai do ALLEGRO_EVENT_TIMER após processar o Enter
                }
            } 
            // Fim da Lógica de ENTER
            //----------------------------------------------------------------------------
            //-------------------Bloco de dano obrigatório inimigos e player----------------------
            //----------------------------------------------------------------------------
            if (renderer.aux2 >= 1 && jogador == 1) {
                MataTeste(&player, inimigos, inimigo_atual, keyboard_keys, Player_Dor, &Player_DorID);
            }
            //----------------------------------------------------------------------------
            //-------------------Fim do bloco de dano obrigatório inimigos e player----------------
            //----------------------------------------------------------------------------
            //------------------------------------------------------------------------
            //-------------------Bloco de lógica de combate---------------------------
            //Inicio do combate 1
            //Entre no modo combate  
            if (combate >= 1 && renderer.aux2 == 0 && jogador == 1) {
                inimigo_atual = combate-1;
                renderer.aux2 = combate; // Define o modo combate
                printf("Entrando no modo combate %d...\n", combate);
                turno = 1; // Começa com o turno do jogador
                player.discard_pile_count = 0;
                player.buy_pile_count = 15;
                player.mao_embaralhada = false;
                player.num_cartas_mao = 5;
                player.energia = player.energia_max;

                // Inicializa o deck com índices válidos
                player.deck_size = TOTAL_CARTAS;
                for (int i = 0; i < TOTAL_CARTAS; i++) {
                    player.deck_indices[i] = i;
                }
                ShuffleArray(player.deck_indices, player.deck_size); // EMBARALHA O DECK!

                // Zera a mão
                player.num_cartas_mao = 0;
                for (int i = 0; i < 5; i++) player.hand_indices[i] = -1;

                // Compra 5 cartas
                for (int i = 0; i < 5; i++) {
                    comprar_carta(&player, carta);
                }
                for (int i = 0; i < 5; i++) {
                    ref_array[i] = player.hand_indices[i];
                }
                player.num_cartas_mao = 5;

                player.carta_selecionada_idx = 0;
                player.carta_usada_idx = -1;

                ClearKeyboardKeys(keyboard_keys);
                break;
            }
            if(renderer.aux2 >= 1){
                //-----------------Bloco de seleção de cartas----------------------
                // Turno do jogador: usar carta (ENTER)
                if (jogador == 1 && turno == 1 && inimigo >= 1) { 
                    SelecionaCartas(&player, keyboard_keys, Select, &SelectID);
                    if(inimigo_atual == 0 || inimigo_atual == 2 || inimigo_atual ==4 ){
                        TurnoJogador(
                            &player, inimigos,total_inimigos, inimigo_atual, carta, ref_array, keyboard_keys,
                            som3, &som_2ID, Select, &SelectID,
                            Tavas_Dor, Tavas_DorID, Escudo, EscudoID, Especial, EspecialID, &turno
                        );
                    }
                    else if(inimigo_atual ==1 || inimigo_atual == 3){
                        TurnoJogador(
                            &player, inimigos,total_inimigos, inimigo_atual, carta, ref_array, keyboard_keys,
                            som3, &som_2ID, Select, &SelectID,
                            Femea_Dor, Femea_DorID, Escudo, EscudoID, Especial, EspecialID, &turno
                        );
                    } 
                }
                //-----------------Fim do bloco de seleção de cartas----------------------
                // Jogador pula o turno ou fim do turno do jogador: reponha mão até 5 cartas
                if (keyboard_keys[ALLEGRO_KEY_ESCAPE]  && jogador == 1 && turno == 1 && inimigo >= 1) {
                    printf("Jogador terminou o turno!\n");

                    // Descarta todas as cartas restantes da mão
                    for (int i = 0; i < 5; i++) {
                        int idx = ref_array[i];
                        if (idx != -1) {
                            if (player.discard_size < TOTAL_CARTAS) {
                                player.discard_indices[player.discard_size++] = idx;                 
                                player.discard_pile_count++;  
                            }
                            ref_array[i] = -1;
                            player.hand_indices[i] = -1;  
                        }
                    }
                    player.num_cartas_mao = 0;

                    // Recarrega energia para o próximo turno do jogador
                    player.energia = player.energia_max;

                    // Reabastece deck se estiver vazio
                    cartas_no_deck(&player, carta);

                    for (int i = 0; i < 5; i++) {
                        cartas_no_deck(&player, carta); // Tenta reabastecer o deck
                        if (player.deck_size > 0) {
                            comprar_carta(&player, carta);
                            ref_array[i] = player.hand_indices[i];
                        } else {
                            ref_array[i] = -1;
                            player.hand_indices[i] = -1;
                        }
                    }
                    player.num_cartas_mao = 5;

                    player.carta_selecionada_idx = 0;
                    player.carta_usada_idx = -1;
                    turno = 2;
                    TurnoInimigo(&player, inimigos, inimigo_atual, total_inimigos);
                    ClearKeyboardKeys(keyboard_keys);
                    break;
                }
                // Aguarda 2 segundos mostrando a ação do player antes do turno do inimigo
                if (turno == 2 && player.tempo_acao > 0 && al_get_time() - player.tempo_acao < 2.0 && inimigos[inimigo_atual].vida > 0) {
                    // Apenas espera, não chama o turno do inimigo ainda
                    break;
                }
                if (turno == 2 && player.tempo_acao > 0 && al_get_time() - player.tempo_acao >= 2.0 && inimigos[inimigo_atual].vida > 0) {
                    player.tempo_acao = 0; // Limpa o tempo
                    player.tempo_limpa_acao = al_get_time(); // Marca tempo para limpar ação
                    // Agora sim, o turno do inimigo pode acontecer normalmente
                }
                // Aguarda 1.5 segundos mostrando a ação do inimigo antes de aplicar o efeito
                if (turno == 2 && inimigos[inimigo_atual].tempo_acao > 0 && al_get_time() - inimigos[inimigo_atual].tempo_acao < 1.5 && inimigos[inimigo_atual].vida > 0) {
                    // Apenas espera, não chama o efeito ainda
                    break;
                }
                // Aplica o efeito da ação do inimigo após 1.5 segundos
                if (turno == 2 && inimigos[inimigo_atual].tempo_acao > 0 && al_get_time() - inimigos[inimigo_atual].tempo_acao >= 1.5 && inimigos[inimigo_atual].vida > 0) {
                    if (strstr(inimigos[inimigo_atual].ultima_acao, "Atacar")) {
                        ApplyDamageToPlayer(&player, inimigos[inimigo_atual].valor_acao);
                        PlayPlayerSom(Player_Dor, &Player_DorID);
                        PlayEnemySom(Tavas_Atk, &Tavas_AtkID);
                        printf("Inimigo atacou o jogador! Dano: %d | Jogador vida: %d | escudo: %d\n", inimigos[inimigo_atual].valor_acao, player.vida, player.escudo);
                    } else if (strstr(inimigos[inimigo_atual].ultima_acao, "Escudo")) {
                        inimigos[inimigo_atual].escudo += inimigos[inimigo_atual].valor_acao;
                        if (inimigos[inimigo_atual].escudo > inimigos[inimigo_atual].escudo_max) inimigos[inimigo_atual].escudo = inimigos[inimigo_atual].escudo_max;
                        PlayEnemySom(Escudo, &EscudoID);
                        printf("Inimigo aumentou seu escudo! +%d | Inimigo escudo: %d\n", inimigos[inimigo_atual].valor_acao, inimigos[inimigo_atual].escudo);
                    }
                    inimigos[inimigo_atual].tempo_acao = 0;
                    turno = 1; 
                    player.energia = player.energia_max;
                    break;
                }
                //Fim do turno do inimigo
                //Inimigo é derrotado
                if(inimigos[inimigo_atual].vida <= 0 && jogador == 1 && inimigo >= 1){
                    if(inimigo_atual == 0 || inimigo_atual == 2){
                         al_play_sample(Inimigo_Morte, 0.5, 1.0, 1.0, ALLEGRO_PLAYMODE_ONCE, &Inimigo_MorteID);  
                        PlayEnemySom(Inimigo_Morte, &Inimigo_MorteID);
                    }
                    if(inimigo_atual == 1 || inimigo_atual == 3){
                        al_play_sample(Femea_Morte, 0.5, 1.0, 1.0, ALLEGRO_PLAYMODE_ONCE, &Femea_MorteID); 
                        PlayEnemySom(Femea_Morte, &Femea_MorteID);
                    }
                    printf("Inimigo %d derrotado!\n", inimigo_atual+1);
                    combates_vencidos++;
                    inimigo = 0;
                    letras_mostradas = 0;
                    combate = 0;
                    turno = 1;
                    renderer.aux2 = 0; // Sai do modo combate 
                    renderer.aux++; // Avança o diálogo principal após o combate
                    printf("Renderer aux: %d\n", renderer.aux);
                    break;
                }
                //Jogador é derrotado
                if(player.vida <= 0 && jogador == 1){
                    player.vida = 0;
                    al_play_sample(Morte_Player, 0.5, -1.0, 1.0, ALLEGRO_PLAYMODE_ONCE, &Morte_PlayerID); 
                    printf("Jogador derrotado!\n");
                    renderer.aux2 = 0; // Volta para a tela de morte
                    renderer.aux3 = 1; // Define a tela de morte
                    printf("Renderer aux: %d\n", renderer.aux);
                    jogador = 0;
                    combate = 0; 
                    letras_mostradas = 0;  
                    break;
                }
            }  
            //Fim do combate 1
            //Fim da lógica de combate
            //------------------------------------------------------------------------
            //-------------------Bloco de troca de música-----------------------------
            // Bloco de música
            TrocaMusica(&renderer, &musica_inst, &musica2_inst, &musica3_inst, musica, musica2, musica3);
            //Fim do bloco de música
            //------------------------------------------------------------------------
            //-------------------3. LÓGICA DE DIGITAÇÃO DE TEXTO------------------------
            if (texto_atual && letras_mostradas < (int)strlen(texto_atual)) {
                double tempo_atual = al_get_time();
                if (tempo_atual - tempo_ultimo > intervalo) {
                    letras_mostradas++;
                    tempo_ultimo = tempo_atual;
                }
            }

            for (int i = 0; i < ALLEGRO_KEY_MAX; i++) {
                keyboard_keys[i] &= ~GAME_KEY_SEEN;
            }
            break;

        case ALLEGRO_EVENT_KEY_DOWN:
            keyboard_keys[event.keyboard.keycode] = GAME_KEY_SEEN | GAME_KEY_DOWN;
            break;
        case ALLEGRO_EVENT_KEY_UP:
            keyboard_keys[event.keyboard.keycode] &= ~GAME_KEY_DOWN;
            break;
        case ALLEGRO_EVENT_DISPLAY_CLOSE:
            done = true;
            break;
    }
    if (done) {
      break;
    }
    // You want to put your combat logic here.

        if (redraw) {
            Render(&renderer, &player, inimigos, total_inimigos, carta);
            redraw = 0;
        }
    }
    if (musica_inst) {
        al_stop_sample_instance(musica_inst);
        al_destroy_sample_instance(musica_inst);
    } 
    if (musica2_inst) {
        al_stop_sample_instance(musica2_inst);
        al_destroy_sample_instance(musica2_inst);   
    }
    al_destroy_timer(timer);
    al_destroy_event_queue(queue);
    ClearRenderer(&renderer, &player, inimigos, total_inimigos, carta, TOTAL_CARTAS);
    al_destroy_sample(musica);
    al_destroy_sample(musica2);
    al_destroy_sample(som1);
    al_destroy_sample(Morte_Player);
    al_destroy_sample(som3);
    al_destroy_sample(Tavas_Dor);
    al_destroy_sample(Player_Dor);
    al_destroy_sample(Inimigo_Morte);
    al_destroy_sample(Select);
    al_destroy_sample(Escudo);
                
  // Na finalização do programa, destrua as fontes
  if (renderer.font)  { 
    al_destroy_font(renderer.font);  
    renderer.font = NULL; 
  }
  if (renderer.font2) { 
    al_destroy_font(renderer.font2); 
    renderer.font2 = NULL; 
  }
  return 0;
}