// Bibliotecas do allegro e da linguagemC
#include <allegro5/allegro.h>            //Recursos principais do ALLEGRO, Janela, eventos, teclado,mouse e temporizador
#include <allegro5/allegro_image.h>      //Carrega Imagens
#include <allegro5/allegro_audio.h>      //Trabalhar com Audio
#include <allegro5/allegro_acodec.h>     //Habilitar formatos de aduido, OGG
#include <allegro5/allegro_primitives.h> //Desenha
#include <math.h>                        //Funções matematicas
#include <stdio.h>                       //Printf
#include <stdbool.h>                     //Utilizar bool
#include <allegro5/allegro_font.h>       // Desenha textos
#include <allegro5/allegro_ttf.h>        // Carrega fontes .ttf

// Arquivos de cabeçalho
#include "mapa.h"          //Desenho do mapa
#include "personagem.h"    //Movimento do personagem
#include "camera.h"        // Movimento do mapa
#include "colisao.h"       //Colisão
#include "interacao.h"     //Interação com os predios
#include "missaoMercado.h" //Missão do mercado
#include "missaoCasa.h"    // Missão da Casa
#include "missaoRuinas.h"  // Missao das Ruinas
#include "templo.h"        // Fase dentro do templo
#include "curiosidades.h"  // Curiosidades da investigação

// Constantes que definem a resolução da janela
#define LARGURA_TELA 1300
#define ALTURA_TELA 800

// Definição dos estados principais do jogo
typedef enum
{
    ESTADO_MENU,
    ESTADO_JOGO,
    ESTADO_MAPA
} EstadoJogo;

// CONTADOR DE CHAVES
void desenhar_contador_chaves(ALLEGRO_FONT *fonte)
{
    if (fonte == NULL)
        return;

    // Conta quantas chaves o jogador conquistou
    int totalChaves = 0;

    if (encontrou_chave_templo_casa())
        totalChaves++;

    if (encontrou_chave_oasis())
        totalChaves++;

    if (encontrou_terceira_chave())
        totalChaves++;

    // Calcula a porcentagem
    int porcentagem = (totalChaves * 100 + 1) / 3;

    // Posicao do contador na tela
    float x = 965;
    float y = 20;
    float largura = 310;
    float altura = 130;

    // Fundo marrom
    al_draw_filled_rounded_rectangle( // Desenha o retangulo solido
        x, y,
        x + largura, y + altura,
        12, 12,
        al_map_rgba(50, 35, 25, 230));

    // Borda dourada
    al_draw_rounded_rectangle( // Desenha o contorno sem preencher
        x, y,
        x + largura, y + altura,
        12, 12,
        al_map_rgb(230, 185, 85),
        2);

    // Titulo
    al_draw_text(
        fonte,
        al_map_rgb(255, 215, 120),
        x + largura / 2, y + 12,
        ALLEGRO_ALIGN_CENTER,
        "CHAVES DO TEMPLO");

    // Textos que mudam automaticamente
    char textoChaves[20];
    char textoPorcentagem[20];

    sprintf(textoChaves, "%d/3", totalChaves);
    sprintf(textoPorcentagem, "%d%%", porcentagem);

    // Desenha o texto da quantida de chaves encontradas
    al_draw_text(
        fonte,
        al_map_rgb(255, 255, 255),
        x + 20, y + 53,
        0,
        textoChaves);

    // Porcentagem
    al_draw_text(
        fonte,
        al_map_rgb(255, 215, 120),
        x + largura - 20, y + 53,
        ALLEGRO_ALIGN_RIGHT,
        textoPorcentagem);

    // Fundo da barra de progresso
    al_draw_filled_rectangle(
        x + 20, y + 100,
        x + largura - 20, y + 115,
        al_map_rgb(100, 80, 55));

    // Parte preenchida da barra, é menor que que a largura do painel e calcula a fração
    float larguraBarra = (largura - 40) *
                         (totalChaves / 3.0f);
    // Desenhar o preenchimento se o jogador tiver pelo menos 1 chave
    if (totalChaves > 0)
    {
        al_draw_filled_rectangle(
            x + 20, y + 100,
            x + 20 + larguraBarra, y + 115,
            al_map_rgb(230, 185, 85));
    }
}

int main()
{
    printf("\nTeste colisao: %d\n",
           posicao_bloqueada(800, 200, 75, 50));

    // Inicialização do Allegro
    if (!al_init())

    {
        fprintf(stderr, "Falha ao inicializar o Allegro.\n");
        return -1;
    }

    // Instalar Teclado e mouse
    al_install_keyboard();
    al_install_mouse();

    // Inicializa os recursos para desenhar textos e formas
    al_init_font_addon();
    al_init_primitives_addon();
    al_init_ttf_addon();

    // Inicia o texto
    ALLEGRO_FONT *fonte_carta = al_load_ttf_font("C:/Windows/Fonts/georgia.ttf", 20, 0);

    // Inicia a Carta
    if (!fonte_carta)
    {
        printf("ERRO: Fonte Georgia nao carregou!\n");
    }
    else
    {
        printf("SUCESSO! Fonte Georgia carregada!\n");
        printf("Altura da fonte: %d pixels\n",
               al_get_font_line_height(fonte_carta));
    }

    // inicia a imagem
    if (!al_init_image_addon())
    {
        fprintf(stderr, "Falha ao inicializar o addon de imagem.\n");
        return -1;
    }

    // Inicia o mercado
    if (!inicia_mercado())
    {
        printf("Nao foi possivel carregar o mercado.\n");
        return -1; // o if so sera executado quando o carregamento falhar
    }

    // Inicialização do áudio habilita sistema de som
    if (!al_install_audio())
    {
        fprintf(stderr, "Falha ao inicializar o audio.\n");
    }

    if (!al_init_acodec_addon()) // habilita leitura dos formatos de audio
    {
        fprintf(stderr, "Falha ao inicializar os codecs de audio.\n");
    }

    al_reserve_samples(1); // reserva uma instancia para reprodução de audio

    // Criação da janela e dos eventos
    ALLEGRO_TIMER *timer = al_create_timer(1.0 / 60.0);

    ALLEGRO_DISPLAY *display = al_create_display(
        LARGURA_TELA, ALTURA_TELA); // Cria uma Janela

    ALLEGRO_EVENT_QUEUE *event_queue = al_create_event_queue();

    // Verificar falhas
    if (!timer || !display || !event_queue)
    {
        fprintf(stderr, "Falha ao criar os recursos do jogo.\n");

        if (event_queue)
            al_destroy_event_queue(event_queue);
        if (display)
            al_destroy_display(display);
        if (timer)
            al_destroy_timer(timer);

        return -1;
    }

    // Carrega mapa
    if (!carregar_mapa())
    {
        printf("Erro ao carregar mapa do Egito \n");
    }

    // Carrega personagem do mapa
    if (!carregar_personagem_mapa())
    {
        printf("Falha ao carregar personagem! \n");
    }

    // Carrega os recursos das interacoes
    if (!iniciar_interacao())
    {
        printf("Erro ao iniciar as interacoes!\n");
    }

    // Carrega o interior da casa
    if (!iniciar_casa())
    {
        printf("Erro ao iniciar a casa!\n");
    }

    // Titulo da Janela
    al_set_window_title(display, "Euridice");

    // Carrega a imagem do menu
    ALLEGRO_BITMAP *fundo = al_load_bitmap("assets/imagens/fundo.png");
    if (!fundo)
    {
        fprintf(stderr, "Nao foi possivel carregar fundo.png.\n");
    }

    // cenario da primeira fase - Egito
    ALLEGRO_BITMAP *templo = al_load_bitmap("assets/imagens/templo.png");

    // Verifica se a imagem foi carregada
    if (!templo)
    {
        printf("ERRO: O templo nao foi carregado!\n");
    }
    else
    {
        printf("SUCESSO: O templo foi carregado!\n");
    }

    // Adicionando o personagem da primeira fase - Egito
    // Personagem da primeira fase - Egito
    ALLEGRO_BITMAP *personagem = al_load_bitmap("assets/imagens/personagem.png");

    if (!personagem)
    {
        printf("Erro ao carregar personagem.png!\n");
    }
    else
    {
        printf("Personagem carregada com sucesso!\n");
    }

    // Carta fechada da primeira fase - Egito
    ALLEGRO_BITMAP *carta = al_load_bitmap("assets/imagens/carta_fechada.png");

    // Verifica a carta
    if (!carta)
    {
        printf("Erro ao carregar carta_fechada.png!\n");
    }
    else
    {
        printf("Carta carregada com sucesso!\n");
    }

    //  Abrir a carta missão inicial
    ALLEGRO_BITMAP *carta_aberta = al_load_bitmap("assets/imagens/carta_aberta.png");

    // Verificar a carta aberta
    if (!carta_aberta)
    {
        printf("Erro ao carregar carta_aberta.png!\n");
    }
    else
    {
        printf("Carta aberta carregada com sucesso!\n");
    }

    // Carrega a música de abertura
    ALLEGRO_SAMPLE *musica = NULL;

    musica = al_load_sample("assets/musicas/musica_inicio.ogg");

    // Verifica a reprodução da musica
    if (!musica)
    {
        fprintf(stderr, "Nao foi possivel carregar a musica.\n");
    }
    else
    {
        al_play_sample(
            musica,
            0.4,                   // Volume
            0.0,                   // Equilibrio do som
            1.0,                   // Velocidade
            ALLEGRO_PLAYMODE_LOOP, // Repetir continuamente
            NULL);
    }
    // Registra os eventos
    al_register_event_source(
        event_queue, al_get_display_event_source(display));

    al_register_event_source(
        event_queue, al_get_timer_event_source(timer));

    al_register_event_source(
        event_queue, al_get_keyboard_event_source());

    al_register_event_source(
        event_queue, al_get_mouse_event_source());

    // Estado inicial
    EstadoJogo estado_atual = ESTADO_MENU;

    // Área do botão JOGAR
    float btn_largura = 350;
    float btn_altura = 90;

    float btn_x = (LARGURA_TELA / 2.0f) - (btn_largura / 2.0f);
    float btn_y = 410;

    bool running = true;           // Controla se o jogo continua executando
    bool redraw = true;            // Se é necessario a atualizar imagem da janela
    bool mostrar_colisoes = false; // Controla a visualização da areas de colisão

    // Tempo do tutorial de movimentacao
    // 300 frames = 5 segundos em 60 FPS
    int tempoInstrucaoSetas = 300;

    float tempo_carta = 0; // Movimento da carta

    // Controla o brilho do aviso de interacao
    float tempoPulsoInteracao = 0.0f;
    // Controla a aparicao suave do aviso
    float opacidadeInteracao = 0.0f;

    bool carta_esta_aberta = false; // Esse comando é da abertura e fechamento da carta

    // Verifica a inicialização da missão ruinas
    if (!iniciar_missao_ruinas())
    {
        printf("Erro ao iniciar missao das ruinas!\n");
    }

    // Verifica a inicialização das curiosidades
    if (!iniciar_curiosidades())
    {
        printf("Aviso: alguma arte nao foi encontrada!\n");
    }

    // Começa a temporizar
    al_start_timer(timer);

    // Loop principal
    while (running)
    {
        ALLEGRO_EVENT event;

        // Guarda o proximo o evento da fila e coloca os dados na variavel event
        al_wait_for_event(event_queue, &event);

        // Verifica se o evento foi temporizado
        if (event.type == ALLEGRO_EVENT_TIMER)
        {
            redraw = true;
            // Posição do personagem
            if (estado_atual == ESTADO_MAPA)
            {
                float px = personagem_centro_x();
                float py = personagem_centro_y();

                bool livre =
                    !interacao_aberta() &&
                    !mercado_aberto() &&
                    !casa_aberta() &&
                    !missao_ruinas_aberta() &&
                    !jogador_perto_interacao(px, py);

                atualizar_curiosidades(px, py, livre);
            }

            // Atualiza a animacao do aviso de interacao
            if (estado_atual == ESTADO_MAPA)
            {
                tempoPulsoInteracao += 1.0f / 60.0f;

                // Verifica se pode mostrar o aviso
                bool perto = jogador_perto_interacao(
                    personagem_centro_x(),
                    personagem_centro_y());

                bool podeMostrar = perto &&
                                   !interacao_aberta() &&
                                   !mercado_aberto() &&
                                   !casa_aberta() &&
                                   !missao_ruinas_aberta();
                if (podeMostrar)
                {
                    // Aparece suavemente
                    opacidadeInteracao += 0.05f;

                    if (opacidadeInteracao > 1.0f)
                        opacidadeInteracao = 1.0f;
                }
                else
                {
                    // Desaparece suavemente
                    opacidadeInteracao -= 0.05f;

                    if (opacidadeInteracao < 0.0f)
                        opacidadeInteracao = 0.0f;
                }
            }

            // Atualiza o tempo do tutorial de movimentacao
            if (estado_atual == ESTADO_MAPA &&
                tempoInstrucaoSetas > 0 &&
                !interacao_aberta() &&
                !mercado_aberto() &&
                !casa_aberta() &&
                !missao_ruinas_aberta())
            {
                tempoInstrucaoSetas--;
            }

            // Atualiza o movimento da carta
            if (estado_atual == ESTADO_JOGO)
            {
                tempo_carta += 1.0f / 60.0f;
            }

            // Atualizar movimento no mapa
            if (estado_atual == ESTADO_MAPA && !mercado_aberto() && !interacao_aberta() && !casa_aberta() && !curiosidades_aberta() && !templo_ativo())
            {
                // Movimenta a personagem dentro do mundo
                atualizar_posicao_personagem(LARGURA_MUNDO, ALTURA_MUNDO);

                // Faz a camera acompanhar a personagem
                atualizar_camera(
                    personagem_centro_x(),
                    personagem_centro_y(),
                    LARGURA_TELA,
                    ALTURA_TELA);
            }
        }

        // Fecha a Janela
        else if (event.type == ALLEGRO_EVENT_DISPLAY_CLOSE)
        {
            running = false;
        }

        else if (event.type == ALLEGRO_EVENT_KEY_DOWN)
        {
            // Controla a pergunta da Esfinge e o final
            if (templo_ativo())
            {
                // Verifica se terminou a fase e apertou o espaço
                if (templo_finalizado() &&
                    event.keyboard.keycode == ALLEGRO_KEY_SPACE)
                {
                    // Reinicia todas as missoes
                    resetar_mercado();
                    resetar_casa();
                    resetar_missao_ruinas();
                    resetar_interacao();
                    resetar_personagem();
                    resetar_curiosidades();

                    // Fecha as imagens do templo
                    fechar_templo();

                    // Volta ao menu principal
                    estado_atual = ESTADO_MENU;

                    // Reinicia a abertura
                    carta_esta_aberta = false;
                    tempo_carta = 0;
                    tempoInstrucaoSetas = 300;
                    tempoPulsoInteracao = 0;
                    opacidadeInteracao = 0;
                    mostrar_colisoes = false;

                    redraw = true;
                }
                else
                {
                    // Na pergunta, recebe 1, 2 ou 3
                    responder_enigma_esfinge(
                        event.keyboard.keycode);
                }

                continue; // interrope a interação do while e volta o laço do começo
            }
            // Interacao com as descobertas historicas
            if (estado_atual == ESTADO_MAPA)
            {
                float px = personagem_centro_x();
                float py = personagem_centro_y();

                bool livre =
                    !interacao_aberta() &&
                    !mercado_aberto() &&
                    !casa_aberta() &&
                    !missao_ruinas_aberta() &&
                    !jogador_perto_interacao(px, py);

                // Verifica a tecla pressionada e se a interação esta disponivel
                if (curiosidades_tecla(
                        event.keyboard.keycode, px, py, livre))
                {
                    continue;
                }
            }

            // Verifica se o jogador pressionou esc e fecha o jogo ou volta ao mapa principal
            if (event.keyboard.keycode == ALLEGRO_KEY_ESCAPE)
            {
                if (missao_ruinas_aberta())
                {
                    fechar_missao_ruinas();
                }
                // Verifica se a tela do mercado esta aberta
                else if (mercado_aberto())
                {
                    // Fecha apenas o mercado e volta ao mapa
                    fechar_mercado();
                }
                else if (casa_aberta())
                {
                    fechar_casa();
                }
                else
                {
                    // Se nao estiver no mercado, encerra o jogo
                    running = false;
                }
            }
            // Precionar espaço com a carta aberta
            else if (event.keyboard.keycode == ALLEGRO_KEY_SPACE)
            {
                if (estado_atual == ESTADO_JOGO && carta_esta_aberta)
                {
                    carta_esta_aberta = false;
                    estado_atual = ESTADO_MAPA;
                    printf("Entrou no mapa do egito \n");
                }
            }

            // Liga ou desliga as hitboxes ao apertar F3
            else if (event.keyboard.keycode == ALLEGRO_KEY_F3 && estado_atual == ESTADO_MAPA)
            {
                mostrar_colisoes = !mostrar_colisoes;

                printf("DEBUG COLISOES: %s\n",
                       mostrar_colisoes ? "LIGADO" : "DESLIGADO");
            }

            // Registra a tecla pressionada no mapa
            if (estado_atual == ESTADO_MAPA)
            {
                personagem_tecla(event.keyboard.keycode, true);

                interacao_tecla(
                    event.keyboard.keycode,
                    personagem_centro_x(),
                    personagem_centro_y());
            }
        }

        // impedir o persongem de continuar andando ao soltar a tecla
        else if (event.type == ALLEGRO_EVENT_KEY_UP)
        {
            if (estado_atual == ESTADO_MAPA)
            {
                personagem_tecla(event.keyboard.keycode, false);
                // verifica a resposta do enigma
                responder_enigma_casa(event.keyboard.keycode);
            }
        }

        // Detecta movimento do mouse
        else if (event.type == ALLEGRO_EVENT_MOUSE_AXES) // evento que identifica os movimentos do mouse
        {
            // se o mercador estiver abertas as coordenadas sao enviadas
            if (estado_atual == ESTADO_MAPA && mercado_aberto())
            {
                mover_peca_mercado(event.mouse.x, event.mouse.y);
            }
        }

        // Clique do botão JOGAR e mouse
        else if (event.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN)
        {
            if (event.mouse.button == 1)
            {
                int mx = event.mouse.x;
                int my = event.mouse.y; // recebem as coordenadas do clique

                if (estado_atual == ESTADO_MAPA && casa_aberta())
                {
                    // Clique nos objetos do interior da casa quando a casa estiver aberta
                    clique_objetos_casa(mx, my);
                }

                // Verifica se o jogador esta dentro do mercado
                else if (estado_atual == ESTADO_MAPA && mercado_aberto())
                {
                    clique_objetos_mercado(mx, my);

                    // verifica se clicou na peça do painel
                    iniciar_arraste_mercado(mx, my);
                }

                // Clique do botão JOGAR
                else if (estado_atual == ESTADO_MENU)
                {
                    if (mx >= btn_x &&
                        mx <= btn_x + btn_largura &&
                        my >= btn_y &&
                        my <= btn_y + btn_altura)
                    {
                        estado_atual = ESTADO_JOGO;
                        printf("Entrando no jogo...\n");
                    }
                }

                // Clique da carta
                else if (estado_atual == ESTADO_JOGO && carta)
                {
                    if (carta_esta_aberta)
                    {
                        // Fecha a carta ao clicar no X
                        if (mx >= 915 && mx <= 965 &&
                            my >= 135 && my <= 185)
                        {
                            carta_esta_aberta = false;
                        }
                    }
                    else
                    {
                        // Caucula o tamanho e a posição da carta e verifica de clicou dentro dela
                        float largura_carta = 150;
                        float altura_carta = largura_carta *
                                             al_get_bitmap_height(carta) /
                                             al_get_bitmap_width(carta);

                        float carta_x = (LARGURA_TELA - largura_carta) / 2;
                        float carta_y = 510 + sinf(tempo_carta * 2.0f) * 12.0f; // produz valores -1 e 1, criando movimento periodico

                        if (mx >= carta_x &&
                            mx <= carta_x + largura_carta &&
                            my >= carta_y &&
                            my <= carta_y + altura_carta)
                        {
                            carta_esta_aberta = true;
                            printf("Carta misteriosa aberta!\n");
                        }
                    }
                }
            }
        }

        // Quando o jogador soltar o botao do mouse
        else if (event.type == ALLEGRO_EVENT_MOUSE_BUTTON_UP)
        {
            if (event.mouse.button == 1 &&
                estado_atual == ESTADO_MAPA &&
                mercado_aberto())
            {
                soltar_peca_mercado(
                    event.mouse.x,
                    event.mouse.y);
            }
        }

        // Desenho das telas redraw tem que ser verdadeiro indicando uma atualização pendente
        if (redraw && al_is_event_queue_empty(event_queue)) // verifica se a fila de eventos ta vazia
        {
            redraw = false;

            // Desenha a pergunta da Esfinge ou o final no museu
            if (templo_ativo())
            {
                desenhar_templo();
            }

            // Desenha o menu
            else if (estado_atual == ESTADO_MENU)
            {
                // Tela inicial
                if (fundo)
                {
                    al_draw_scaled_bitmap(
                        fundo, // imagem que sera desenhada
                        0, 0,  // posição inicial
                        al_get_bitmap_width(fundo),
                        al_get_bitmap_height(fundo), // tamanho da area original utilizada
                        0, 0,                        // posoção de destino na janela
                        LARGURA_TELA,
                        ALTURA_TELA, // dimensões finais do desenho
                        0);          // nenhuma opção especial de inversão
                }
                else
                {
                    al_clear_to_color(al_map_rgb(25, 45, 80)); // desenha cor do fundo se a imagem nao estiver disponivel
                }
            }

            // Desenha abertura do jogo
            else if (estado_atual == ESTADO_JOGO)
            {
                // Desenha o templo egipcio
                // Ps: esse codigo faz carregar a imagem do templo no cenario
                if (templo)
                {
                    al_draw_scaled_bitmap(
                        templo,
                        0, 0,
                        al_get_bitmap_width(templo),
                        al_get_bitmap_height(templo),
                        0, 0,
                        LARGURA_TELA,
                        ALTURA_TELA,
                        0);
                }
                else
                {
                    al_clear_to_color(al_map_rgb(25, 25, 35));
                }

                // Adiciona o personagem no templo
                if (personagem)
                {
                    al_draw_scaled_bitmap(
                        personagem,
                        0, 0,
                        al_get_bitmap_width(personagem),
                        al_get_bitmap_height(personagem),
                        180, 430, 260, 320, // Posicao do personagem
                        0);
                }

                // Desenho da carta fechada no templo - e a posicao dela
                if (carta)
                {
                    float largura_carta = 150;

                    float altura_carta = largura_carta *
                                         al_get_bitmap_height(carta) /
                                         al_get_bitmap_width(carta);

                    // Faz a carta subir e descer
                    float movimento = sinf(tempo_carta * 1.2f) * 8.0f; // retorna -1 e 1, resultado é multiplicado por 8, produzindo 8,-8

                    float carta_x = (LARGURA_TELA - largura_carta) / 2;
                    float carta_y = 510 + movimento; // posição vertical muda fazendo a imagem flutuar

                    al_draw_scaled_bitmap(
                        carta,
                        0, 0,
                        al_get_bitmap_width(carta),
                        al_get_bitmap_height(carta),
                        carta_x, carta_y,
                        largura_carta, altura_carta,
                        0);
                }

                // Essa estapa mostra a abertura da carta
                if (carta_esta_aberta && carta_aberta)
                {
                    // Escurece o templo
                    al_draw_filled_rectangle(
                        0, 0,
                        LARGURA_TELA, ALTURA_TELA,
                        al_map_rgba(0, 0, 0, 170));

                    // Mostra a carta aberta no centro

                    al_draw_scaled_bitmap(
                        carta_aberta,
                        0, 0,
                        al_get_bitmap_width(carta_aberta),
                        al_get_bitmap_height(carta_aberta),
                        275, 80, 750, 640,
                        0);

                    // desenhar texto da carta
                    if (fonte_carta)
                    {
                        ALLEGRO_COLOR cor_texto = al_map_rgb(75, 45, 25);

                        al_draw_text(fonte_carta, cor_texto,
                                     650, 265, ALLEGRO_ALIGN_CENTER,
                                     "CARO EXPLORADOR,");

                        al_draw_text(fonte_carta, cor_texto,
                                     650, 310, ALLEGRO_ALIGN_CENTER,
                                     "Voce chegou ao Antigo Egito.");

                        al_draw_text(fonte_carta, cor_texto,
                                     650, 335, ALLEGRO_ALIGN_CENTER,
                                     "Explore e descubra seus misterios.");

                        al_draw_text(fonte_carta, cor_texto,
                                     650, 360, ALLEGRO_ALIGN_CENTER,
                                     "Encontre as pistas para voltar.");

                        al_draw_text(fonte_carta, cor_texto,
                                     650, 410, ALLEGRO_ALIGN_CENTER,
                                     "Sua aventura começa agora!");

                        al_draw_text(
                            fonte_carta,
                            al_map_rgb(0, 0, 0),
                            650, 480,
                            ALLEGRO_ALIGN_CENTER,
                            "Pressione ESPAÇO para iniciar");
                    }
                }
            }

            // Desenha o mapa do Egito e das informações
            else if (estado_atual == ESTADO_MAPA)
            {
                // Desenha o mapa
                desenhar_mapa(
                    posicaoCameraX(),
                    posicaoCameraY());

                // Instrucao de movimentacao do personagem
                // Animação do tut
                if (fonte_carta != NULL &&
                    tempoInstrucaoSetas > 0 &&
                    !interacao_aberta() &&
                    !mercado_aberto() &&
                    !casa_aberta() &&
                    !missao_ruinas_aberta())
                {
                    int transparenciaTexto = 255;
                    int transparenciaFundo = 220;

                    // No ultimo segundo, desaparece suavemente
                    if (tempoInstrucaoSetas <= 60)
                    {
                        transparenciaTexto =
                            tempoInstrucaoSetas * 255 / 60;

                        transparenciaFundo =
                            tempoInstrucaoSetas * 220 / 60;
                    }

                    // Fundo marrom transparente
                    al_draw_filled_rectangle(
                        390, 740, 910, 785,
                        al_map_rgba(
                            60, 40, 25,
                            transparenciaFundo));

                    // Texto dourado
                    al_draw_text(
                        fonte_carta,
                        al_map_rgba(
                            255, 215, 120,
                            transparenciaTexto),
                        650, 745,
                        ALLEGRO_ALIGN_CENTER,
                        "Use SETAS ou WASD para se movimentar");
                }

                // Mostra as colisoes dos objetos
                if (mostrar_colisoes)
                {
                    desenhar_colisoes(
                        posicaoCameraX(),
                        posicaoCameraY());
                }

                // Desenha o personagem
                desenha_personagem(
                    posicaoCameraX(),
                    posicaoCameraY());

                // Mostra a tecla E quando o personagem esta perto de um local

                // Animação aparecendo suavemente
                if (fonte_carta != NULL &&
                    opacidadeInteracao > 0.0f &&
                    !interacao_aberta() &&
                    !mercado_aberto() &&
                    !casa_aberta() &&
                    !missao_ruinas_aberta())
                {
                    // Brilho dourado pulsante
                    float pulso =
                        (sinf(tempoPulsoInteracao * 4.0f) + 1.0f) / 2.0f; // Pulso ocila entre valores de 0 e 1

                    int brilhoBorda = 110 + (int)(145 * pulso);
                    int brilhoTexto = 190 + (int)(65 * pulso);

                    // Aplica o fade-in e fade-out ao brilho
                    int alphaFundo = (int)(210 * opacidadeInteracao);
                    int alphaBorda = (int)(brilhoBorda * opacidadeInteracao);
                    int alphaTexto = (int)(brilhoTexto * opacidadeInteracao);

                    // Fundo marrom
                    al_draw_filled_rounded_rectangle(
                        530, 30, 770, 75,
                        10, 10,
                        al_map_rgba(60, 40, 25, alphaFundo));

                    // Borda dourada pulsante
                    al_draw_rounded_rectangle(
                        530, 30, 770, 75,
                        10, 10,
                        al_map_rgba(255, 215, 120, alphaBorda),
                        2.5f);

                    // Texto do aviso
                    al_draw_text(
                        fonte_carta,
                        al_map_rgba(255, 215, 120, alphaTexto),
                        650, 38,
                        ALLEGRO_ALIGN_CENTER,
                        "[E] Interagir");
                }

                // Mostra a hitbox dos pes
                if (mostrar_colisoes)
                {
                    desenhar_colisao_personagem(
                        posicaoCameraX(),
                        posicaoCameraY());
                }
                // Desenha as mensagens por cima do mapa
                desenhar_interacao();
                // desenha o mercado por cima do mapa
                desenhar_mercado();
                // desenha o interior da casa por cima do mapa
                desenhar_casa();
                // Mostra a missao das ruinas sobre o mapa
                desenhar_missao_ruinas();

                // Contador de chaves do templo
                if (fonte_carta != NULL &&
                    !mercado_aberto() &&
                    !casa_aberta() &&
                    !missao_ruinas_aberta() &&
                    !interacao_aberta())
                {
                    desenhar_contador_chaves(fonte_carta);
                }
                // NOVO: Descobertas ilustradas, Desenhar curiosidade
                {
                    float px = personagem_centro_x();
                    float py = personagem_centro_y();

                    bool livre =
                        !interacao_aberta() &&
                        !mercado_aberto() &&
                        !casa_aberta() &&
                        !missao_ruinas_aberta() &&
                        !jogador_perto_interacao(px, py);

                    desenhar_curiosidades(fonte_carta, livre);
                }
            }

            // atualiza a imagem
            al_flip_display();
        }
    }

    // Liberação dos recursos
    if (fundo)
    {
        al_destroy_bitmap(fundo);
    }
    // Libera as imagens da Esfinge e do museu
    fechar_templo();

    // libera a fila de eventos e o temporizador
    al_destroy_event_queue(event_queue);
    al_destroy_timer(timer);

    // libera os modulos
    liberar_mapa();
    liberar_personagem_mapa();
    liberar_interacao();
    liberar_mercado();
    liberar_casa();
    liberar_missao_ruinas();
    liberar_curiosidades();

    // Distroe a janela
    al_destroy_display(display);

    // Libera a imagem do templo - Esse comando evita que a imagem ocupa a memória depos que o jogo fechar
    if (templo)
    {
        al_destroy_bitmap(templo);
    }

    // Libera a imagem da personagem
    if (personagem)
    {
        al_destroy_bitmap(personagem);
    }

    // Libera a imagem da carta
    if (carta)
    {
        al_destroy_bitmap(carta);
    }

    // Libera a imagem da carta aberta
    if (carta_aberta)
    {
        al_destroy_bitmap(carta_aberta);
    }

    // liberar musica
    if (musica)
    {
        al_destroy_sample(musica);
    }
    // Desinstala o sistema de audio do allegro
    al_uninstall_audio();
    return 0;
}
