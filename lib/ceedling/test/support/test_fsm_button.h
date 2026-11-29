#ifndef _TEST_FSM_BUTTON_H
#define _TEST_FSM_BUTTON_H

#include "fsm_button.h"

bool fsm_button_ll_is_pressed(uint32_t button_id);
bool fsm_button_ll_is_flag(uint32_t button_id);
void fsm_button_ll_clear_flag(uint32_t button_id);
uint32_t fsm_button_ll_get_time();

void button1_cb(fsm_button_t* p_fsm);
void button2_cb(fsm_button_t* p_fsm);

void* fsm_malloc(size_t s);
void fsm_free(void*);

#endif
