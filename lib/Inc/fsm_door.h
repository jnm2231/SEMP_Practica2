/**
 * @file fsm_door.h
 * @brief Header for fsm_door.c file.
 * @author Teacher from the Departamento de Ingeniería Electrónica. Original author: Pedro J. Malagón.
 * @date 2026-11-10
 */

#ifndef FSM_DOOR_H_
#define FSM_DOOR_H_

/* Includes ------------------------------------------------------------------*/
/* Standard C includes */
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

/* FSM include */
#include "fsm.h"

/* Typedefs --------------------------------------------------------------------*/

/**
 * @brief Type of fsm_door_status_t
 */
typedef enum {
	STATUS_OFF,        /*!< Default status of the system. OFF, not controlling the locker nor monitoring vibration nor reading identifications */
	STATUS_ON,         /*!< System working, controlling the locker, monitoring vibration and reading identifications. An alarm keeps the status and waits for valid identification to clear it */
    STATUS_MANAGEMENT  /*!< System in user identifier management mode */
} fsm_door_status_t;

#define DOOR_MGMT_PRESSED_DURATION			1000
#define DOOR_RESET_IDS_PRESSED_DURATION		5000

/* Function prototypes -----------------------------------------------------------------*/

/**
 * @brief Returns allocated memory for the only door state machine.
 *
 * @retval Pointer to the struct storing the fsm_t and the other fields required for fsm_door
 */
fsm_t *fsm_door_getInstance();

/**
 * @brief It initializes the door system to default values
 *
 * @param p_fsm Pointer to the memory address where the new state machine is located
 */
void fsm_door_init(fsm_t *p_fsm);

/**
 * \section Low-level functions of fsm_door
 * 
 *  These functions are used by fsm_door to access low level details
 *  required to complete its functionality.
 * 
 *  They must be implemented by the user of fsm_door, as they depend on specific low level firmware.
 **/

/**
 * @brief Get the current time in any time unit
 *
 * @return uint32_t Current time
 */
uint32_t fsm_door_ll_get_time();

/**
 * @brief Get the last button press info
 *
 * @param pressed_id Address to store the id of the last button press
 * @param duration Address to store the duration of the last button press (active or not)
 * 
 * @return bool Current status of button. true indicates an active button press is going on.
 */
bool fsm_door_ll_get_pressed_data(uint32_t* pressed_id, uint32_t* duration);

/**
 * @brief Set the reader status.
 *
 * @param status True to turn it on and false to turn it off.
 */
void fsm_door_ll_set_reader(bool status);

/**
 * @brief Get the first remaining user identified read, if any.
 *
 * @return void* Address to the user identifier or NULL y there is none. Memory allocation is not managed by this module.
 */
void* fsm_door_ll_get_read_userid();

/**
 * @brief Clear the remaining user identified read, if any
 *
 */
void fsm_door_ll_clear_read_userid();

/**
 * @brief Check if a user identifier is valid
 *
 * @param userid Address to the user identifier.
 * 
 * return bool Indicates if it is valid (true) or not (false)
 */
bool fsm_door_ll_check_valid_userid(void* userid);

/**
 * @brief Add a user identifier to the valid identifier list
 *
 * @param userid Address to the user identifier.
 * 
 */
void fsm_door_ll_add_valid_userid(void* userid);

/**
 * @brief Empty the valid identifier list
 *
 */
void fsm_door_ll_reset_valid_userid();

/**
 * @brief Set the status of the locker
 * 
 * @param status New status of the locker. Active (true) or inactive (false)
 *
 */
void fsm_door_ll_locker_set(bool status);

/**
 * @brief Get the status of the locker
 * 
 * @return bool Current status of the locker. Active (true) or inactive (false)
 */
bool fsm_door_ll_locker_get();

/**
 * @brief Set the status of the system status indicator
 * 
 * @param status System status of type @ref fsm_door_status_t: STATUS_OFF, STATUS_ON, STATUS_MANAGEMENT
 */
void fsm_door_ll_set_status_indicator(fsm_door_status_t status);

/**
 * @brief Set the alarm
 * 
 * @param status Alarm on (true) or off (false)
 */
void fsm_door_ll_set_alarm_indicator(bool status);

/**
 * @brief Turn on the vibration monitoring system
 * 
 * @param status Vibration monitoring system on (true) or off (false)
 */
void fsm_door_ll_set_vibration_monitoring(bool status);

/**
 * @brief Check if the vibration monitoring system has detected an anomaly
 * 
 * @return bool True if an anomaly has been detected and false if not
 */
bool fsm_door_ll_check_vibration();

/**
 * @brief Clear the flag indicating vibration has been detected
 * 
 */
void fsm_door_ll_clear_vibration();

#endif /* FSM_DOOR_H_ */
