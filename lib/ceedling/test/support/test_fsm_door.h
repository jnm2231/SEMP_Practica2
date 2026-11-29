#ifndef _TEST_FSM_DOOR_H
#define _TEST_FSM_DOOR_H

#include "fsm_door.h"

uint32_t fsm_door_ll_get_time();
bool fsm_door_ll_get_pressed_data(uint32_t* pressed_id, uint32_t* duration);
void fsm_door_ll_set_reader(bool status);
void* fsm_door_ll_get_read_userid();
void fsm_door_ll_clear_read_userid();
bool fsm_door_ll_check_valid_userid(void* userid);
void fsm_door_ll_add_valid_userid(void* userid);
void fsm_door_ll_reset_valid_userid();
void fsm_door_ll_locker_set(bool status);
bool fsm_door_ll_locker_get();
void fsm_door_ll_set_status_indicator(fsm_door_status_t status);
void fsm_door_ll_set_alarm_indicator(bool status);
void fsm_door_ll_set_vibration_monitoring(bool status);
bool fsm_door_ll_check_vibration();
void fsm_door_ll_clear_vibration();

#endif
