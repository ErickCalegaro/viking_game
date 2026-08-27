/**
 * \file    physics.c
 * \version 0.0.1
 * \date    28/05/2025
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

static float gfVelocityY  = 0.0f;
static float gfAccumY     = 0.0f;
static bool  gbIsGrounded = false;

/*****************************************************************************
 * Private Function Prototypes
 *****************************************************************************/


/*****************************************************************************
 * Private Function Definitions
 *****************************************************************************/


/*****************************************************************************
 * Public Function Definitions
 *****************************************************************************/

void physics_Init(void)
{
    gfVelocityY  = 0.0f;
    gfAccumY     = 0.0f;
    gbIsGrounded = false;
}

bool physics_IsGrounded(void)
{
    return gbIsGrounded;
}

void physics_Jump(void)
{
    if (gbIsGrounded)
    {
        gfVelocityY                       = -JUMP_FORCE;
        gbIsGrounded                      = false;
        gtPlayerObject.tSprite.eAnimation = ANIM_JUMP;
    }
}

e_Ret physics_Update(void)
{
    t_Position tPos;
    tPos.hEntityID = ghPlayerHandle;

    if (entity_CheckPosition(&tPos))
        return RET_POS_ERROR;

    // Acumula gravidade apenas quando no ar
    if (!gbIsGrounded)
    {
        gfVelocityY += GRAVITY;
        if (gfVelocityY > MAX_FALL_SPEED)
            gfVelocityY = MAX_FALL_SPEED;
    }

    // Converte velocidade acumulada em pixels inteiros (sub-pixel accumulation)
    gfAccumY += gfVelocityY;
    int iPixels = (int)gfAccumY;
    gfAccumY -= (float)iPixels;

    // Move pixel a pixel para evitar tunelamento em tiles
    if (iPixels != 0)
    {
        int iDir   = (iPixels > 0) ? 1 : -1;
        int iSteps = (iPixels > 0) ? iPixels : -iPixels;

        for (int i = 0; i < iSteps; i++)
        {
            t_Position tNext = tPos;
            tNext.iPosY += iDir;

            if (collision_CheckVector(&tNext))
            {
                if (iDir > 0)   // Colidiu descendo: tocou o chão
                {
                    gbIsGrounded                      = true;
                    gtPlayerObject.tSprite.eAnimation = ANIM_IDLE;
                }
                gfVelocityY = 0.0f;
                gfAccumY    = 0.0f;
                break;
            }

            tPos.iPosY += iDir;
            entity_UpdatePosition(&tPos);
        }
    }

    // Verifica se o jogador saiu de uma plataforma (caiu da borda)
    if (gbIsGrounded)
    {
        t_Position tBelow = tPos;
        tBelow.iPosY += 1;
        if (!collision_CheckVector(&tBelow))
            gbIsGrounded = false;
    }

    return RET_OK;
}
