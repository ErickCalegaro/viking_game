#ifndef __PHYSICS_H__
#define __PHYSICS_H__
/*****************************************************************************
 * Includes
 *****************************************************************************/


/*****************************************************************************
 * Preprocessor Macros and Defines
 *****************************************************************************/

#define GRAVITY         0.5f
#define JUMP_FORCE      10.0f
#define MAX_FALL_SPEED  15.0f

/*****************************************************************************
 * Typedefs and Variable Definitions
 *****************************************************************************/


/*****************************************************************************
 * Public Function Prototypes
 *****************************************************************************/

/**
 * \brief Reseta o estado do modulo de física.
 * \param void
 * \returns void
 */
void physics_Init(void);

/**
 * \brief Aplica gravidade e resolve movimento vertical do jogador a cada frame.
 * \param void
 * \returns RET_OK - Caso sucesso;
 *          RET_POS_ERROR - Caso falhe na leitura de posição;
 */
e_Ret physics_Update(void);

/**
 * \brief Aplica impulso de pulo ao jogador se ele estiver no chão.
 * \param void
 * \returns void
 */
void physics_Jump(void);

/**
 * \brief Informa se o jogador está apoiado em uma superficie.
 * \param void
 * \returns true se estiver no chão; false caso contrario;
 */
bool physics_IsGrounded(void);

#endif
