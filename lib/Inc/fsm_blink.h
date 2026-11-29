/**
 * @file fsm_blink.h
 * @brief Header for fsm_blink.c file.
 * @author Teacher from the Departamento de Ingeniería Electrónica. Original author: Pedro J. Malagón.
 * @date 2026-10-28
 */

#ifndef FSM_BLINK_H_
#define FSM_BLINK_H_

/* Includes ------------------------------------------------------------------*/
/* Standard C includes */
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

/* FSM include */
#include "fsm.h"

/* Typedefs --------------------------------------------------------------------*/

/**
 * @brief Alias to refer to a pointer to a set function.
 */
typedef void (*set_func_t)(void* set_args, bool status);

/**
 * @brief Type of fsm_blink_new argument struct
 */
typedef struct {
	set_func_t set;        /*!< Function of type @ref set_func_t called for setting the target */
	void* set_args;        /*!< Pointer to set function arguments */
  uint32_t period;       /*!< When system is active, sampling period in ticks */
	uint32_t on_time;      /*!< When blinking, on time */
  bool invert;           /*!< When blinking, start period on (false) or off (true) */
} fsm_blink_args_t;

/* Function prototypes -----------------------------------------------------------------*/

/**
 * @brief Allocates memory and create a new blink state machine from a configuration data.
 *
 * Allocates memory and initiates internal values of the blinking state machine.
 *
 * @param data : non-NULL pointer to the @ref fsm_blink_args_t struct with custom values for the new fsm_blink created
 *
 * @retval Pointer to the struct storing the fsm_t and the other fields required for fsm_blink
 */
fsm_t *fsm_blink_new(fsm_blink_args_t* args);

/**
 * @brief It frees the memory previously allocated for the state machine. 
 *        Once this function is called, the state machine becomes unusable.
 *
 * @param p_fsm Pointer to the memory address where the new state machine is located
 */
void fsm_blink_destroy(fsm_t *p_fsm);

/**
 * @brief Set the period time
 * 
 * If blinking, it waits until the current period finishes to update the value
 *
 * @param p_fsm Pointer to the memory address where the state machine is located
 * @param uint32_t New blinking period time
 */
void fsm_blink_set_period(fsm_t *p_fsm, uint32_t period);

/**
 * @brief Set the on time
 *
 * If blinking, it waits until the current period finishes to update the value
 *
 * @param p_fsm Pointer to the memory address where the state machine is located
 * @param uint32_t New on time
 */
void fsm_blink_set_on_time(fsm_t *p_fsm, uint32_t on_time);

/**
 * @brief Start blinking
 *
 * If not blinking, it indicates to start blinking. If already blinking, it does nothing
 * 
 * @param p_fsm Pointer to the memory address where the state machine is located
 */
void fsm_blink_start_blinking(fsm_t *p_fsm);

/**
 * @brief Stop blinking
 *
 * If not blinking, it does nothing. If blinking, it indicates to stop blinking.
 * 
 * @param p_fsm Pointer to the memory address where the state machine is located
 */
void fsm_blink_stop_blinking(fsm_t *p_fsm);

/**
 * \section Low-level functions of fsm_blink
 * 
 *  These functions are used by fsm_blink to access low level details
 *  required to complete its functionality: get the current time.
 * 
 *  They must be implemented by the user of fsm_blink, as they depend on specific low level firmware.
 **/

/**
 * @brief Get the current time in any time unit
 *
 * @return uint32_t Current time
 */
uint32_t fsm_blink_ll_get_time();

#endif /* FSM_BLINK_H_ */
