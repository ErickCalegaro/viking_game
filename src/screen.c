/**
 * \file    screen.c
 * \version 0.0.1
 * \date    07/03/2024
 * \author  Erick Calegaro
 */

/*****************************************************************************
 * Includes
 *****************************************************************************/

#include "main.h"
#include "screen.h"
#include "control.h"

/*****************************************************************************
 * Preprocessor Macros and Defines
 *****************************************************************************/


/*****************************************************************************
 * Typedefs and Variable Definitions
 *****************************************************************************/

static int              giCount = 0;
static SDL_Window      *gptWindow;
SDL_Renderer           *gptRenderer;

// Caracteristicas do personagem
t_GameObject gtPlayerObject;

// Caracteristicas do inimigo
t_GameObject gtEnemyObject;

/*****************************************************************************
 * Private Function Prototypes
 *****************************************************************************/

/**
 * \brief Pinta a tela com a cor de fundo default.
 * \param void
 * \returns RET_OK - Caso sucesso; 
 *          RET_SDL_ERROR - Caso falhe; 
 */
static e_Ret screen_DrawBackground(void); 

/**
 * \brief Cria a textura do personagem principal.
 * \param void
 * \returns RET_OK - Caso sucesso; 
 *          RET_SDL_ERROR - Caso falhe; 
 */
static e_Ret screen_CreatePlayer(void);

/**
 * \brief Cria a textura do inimigo da fase.
 * \param void // !TODO: Passar e_State como parametro para alterar o asset
 * \returns RET_OK - Caso sucesso; 
 *          RET_SDL_ERROR - Caso falhe; 
 */
static e_Ret screen_CreateEnemy(void);

/*****************************************************************************
 * Private Function Definitions
 *****************************************************************************/

static e_Ret screen_DrawBackground(void)
{
    e_Ret eRet = RET_OK;
    eRet = SDL_SetRenderDrawColor(gptRenderer, 31, 31, 31, 255);
    if (eRet < RET_OK) {
        printf("Nao foi possivel definir a cor de fundo! SDL_Error: %s\n", SDL_GetError());
        return RET_SDL_ERROR;
    }

    // eRet = screen_Render();
    // if (eRet) {
    //     printf("Nao foi possivel renderizar a tela!\n");
    //     return RET_SDL_ERROR;
    // }

    return RET_OK;
}

static e_Ret screen_CreatePlayer(void)
{
    e_Ret eRet = RET_OK;
    
    memset(&gtPlayerObject, 0x00, sizeof(gtPlayerObject));

    eRet = object_Create(&gtPlayerObject, TEXTURE_PLAYER, gtPlayerObject.tSourceRect.x, gtPlayerObject.tSourceRect.y);
    if (eRet){
        printf("Nao foi possivel criar o objeto Player!\n");
        return RET_INIT_ERROR;
    }

    //Dados de vetor do personagem
    gtPlayerObject.tSourceRect.h = 64;
    gtPlayerObject.tSourceRect.w = 64;
    gtPlayerObject.tSourceRect.x = 0;
    gtPlayerObject.tSourceRect.y = 0;

    //Dados de animação do personagem
    gtPlayerObject.tSprite.eAnimation = ANIM_IDLE;

    ghPlayerHandle = entity_Create();
    if (ghPlayerHandle == RET_NEGATIVE){
        printf("Nao foi possivel criar a entidade Player!\n");
        return RET_INIT_ERROR;
    }

    t_Position tPosition;
    tPosition.hEntityID = ghPlayerHandle;
    tPosition.iPosX     = 1;
    tPosition.iPosY     = 1;
    eRet = entity_UpdatePosition(&tPosition);
    if (eRet){
        printf("Nao foi possivel definir posicoes iniciais para entidade!\n");
        return RET_POS_ERROR;
    }

    t_Scale tScale;
    tScale.hEntityID = ghPlayerHandle;
    tScale.iHeight   = 64;
    tScale.iWidth    = 64;
    eRet = entity_UpdateScale(&tScale);
    if (eRet){
        printf("Nao foi possivel definir escala inicial para entidade!\n");
        return RET_POS_ERROR;
    }

    //A colisão geralmente é menor que o sprite
    t_Collision tCollision; 
    tCollision.hEntityID = ghPlayerHandle;

    //Posição de inicio do personagem no sprite
    tCollision.iPosX    = 12;
    tCollision.iPosY    = 21;

    //Tamanho total do personagem no sprite
    tCollision.iHeight  = 41;
    tCollision.iWidth   = 47;

    eRet = entity_UpdateCollision(&tCollision);
    if (eRet){
        printf("Nao foi possivel definir escala inicial para entidade!\n");
        return RET_POS_ERROR;
    }
    
    return RET_OK;
}

static e_Ret screen_CreateEnemy(void)
{
    e_Ret eRet = RET_OK;
    t_Position  tTempPosition;
    t_Scale     tTempScale;
    
    memset(&gtEnemyObject, 0x00, sizeof(gtEnemyObject));
    
    eRet = object_Create(&gtEnemyObject, TEXTURE_WOLF, 50, 50);
    if (eRet){
        printf("Nao foi possivel criar o objeto Enemy!\n");
        return RET_INIT_ERROR;
    }

    ghEnemyHandle = entity_Create();
    if (ghEnemyHandle == RET_NEGATIVE){
        printf("Nao foi possivel criar a entidade Enemy!\n");
        return RET_INIT_ERROR;
    }

    tTempPosition.hEntityID = ghEnemyHandle;
    tTempPosition.iPosX     = SCREEN_WIDTH;
    tTempPosition.iPosY     = 1;
    eRet = entity_UpdatePosition(&tTempPosition);
    if (eRet){
        printf("Nao foi possivel definir posicoes iniciais para entidade!\n");
        return RET_POS_ERROR;
    }

    tTempScale.hEntityID = ghEnemyHandle;
    tTempScale.iHeight   = 64;
    tTempScale.iWidth    = 64;
    eRet = entity_UpdateScale(&tTempScale);
    if (eRet){
        printf("Nao foi possivel definir escala inicial para entidade!\n");
        return RET_POS_ERROR;
    }
    
    return RET_OK;
}


/*****************************************************************************
 * Public Function Definitions
 *****************************************************************************/

e_Ret screen_InitSDL(void)
{ 
    if (TTF_Init() < RET_OK) {
        printf("Fontes nao puderam ser inicializadas! TTF_Error: %s\n", TTF_GetError());
        return RET_INIT_ERROR;
    }
    
    if (SDL_Init(SDL_INIT_VIDEO) < RET_OK) {
        printf("SDL nao pode ser inicializado! SDL_Error: %s\n", SDL_GetError());
        return RET_INIT_ERROR;
    }

    return RET_OK;
}

e_Ret screen_CreateWindow(bool bFullscreen) 
{
    char sTitle[] = APP_NAME " - " VERSION;
    int iFlags = SDL_WINDOW_SHOWN;
    int iWidth = SCREEN_WIDTH;
    int iHeigth = SCREEN_HEIGHT;
    
    if (bFullscreen){
        iFlags = SDL_WINDOW_FULLSCREEN;
        SDL_DisplayMode DM;
        SDL_GetCurrentDisplayMode(0, &DM);
        iWidth = DM.w;
        iHeigth = DM.h;
    }

    gptWindow = SDL_CreateWindow(sTitle, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, iWidth, iHeigth, iFlags);
    if (gptWindow == NULL) {
        printf("Janela nao pode ser criada! SDL_Error: %s\n", SDL_GetError());
        return RET_INIT_ERROR;
    }
    
    gptRenderer = SDL_CreateRenderer(gptWindow, -1, 0);
    if (gptRenderer == NULL) {
        printf("Renderizador nao pode ser criado! SDL_Error: %s\n", SDL_GetError());
        return RET_INIT_ERROR;
    }

    if (screen_DrawBackground()) {
        printf("Nao foi possivel desenhar o BG!\n");
        return RET_INIT_ERROR;
    }

    if (screen_CreatePlayer()){
        printf("Textura do jogador nao pode ser criada!\n");
        return RET_INIT_ERROR;
    }

    if (screen_CreateEnemy()){
        printf("Textura do inimigo nao pode ser criada!\n");
        return RET_INIT_ERROR;
    }

    return RET_OK;
}

e_Ret screen_Update(void)
{
    e_Ret eRet = RET_OK;
    t_Position tTempPosition;
    giCount++;

    //Posição do jogador
    tTempPosition.hEntityID = ghPlayerHandle;
    eRet = entity_CheckPosition(&tTempPosition);
    if (eRet){
        printf("Nao foi possivel obter as posicoes da entidade!\n");
        return RET_POS_ERROR;
    }
    eRet = object_Update(&gtPlayerObject, &tTempPosition);
    if (eRet){
        printf("Nao foi possivel atualizar o objeto Player!\n");
        return RET_OBJ_ERROR;
    }

    //Posição do inimigo
    tTempPosition.hEntityID = ghEnemyHandle;
    eRet = entity_CheckPosition(&tTempPosition);
    if (eRet){
        printf("Nao foi possivel obter as posicoes da entidade!\n");
        return RET_POS_ERROR;
    }
    eRet = object_Update(&gtEnemyObject, &tTempPosition);
    if (eRet){
        printf("Nao foi possivel atualizar o objeto Enemy!\n");
        return RET_OBJ_ERROR;
    }

    // printf("giCount = [%d]\n", giCount);
    return eRet;
}

e_Ret screen_Render(void)
{
    e_Ret eRet = RET_OK;

    //Limpa a tela
    eRet = SDL_RenderClear(gptRenderer);
    if (eRet < RET_OK) {
        printf("Nao foi possivel limpar o render! SDL_Error: %s\n", SDL_GetError());
        return RET_SDL_ERROR;
    }

    //Renderiza o Mapa
    eRet = map_Draw();
    if (eRet){
        printf("Nao foi possivel desenhar o mapa!\n");
        return RET_INIT_ERROR;
    }

    //Renderiza o jogador
    eRet = object_Render(&gtPlayerObject);
    if (eRet){
        printf("Nao foi possivel renderizar o objeto Player!\n");
        return RET_INIT_ERROR;
    }

    //Renderiza o inimigo
    eRet = object_Render(&gtEnemyObject);
    if (eRet){
        printf("Nao foi possivel renderizar o objeto Enemy!\n");
        return RET_INIT_ERROR;
    }

    //Atualiza o Render
    SDL_RenderPresent(gptRenderer); 

    return RET_OK;
}

e_Ret screen_DestroySDL(void)
{ 
    SDL_DestroyWindow(gptWindow);

    SDL_DestroyRenderer(gptRenderer);

    SDL_Quit();

    return RET_OK;
}