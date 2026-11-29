#ifndef _TEST_FSM_BLINK_H
#define _TEST_FSM_BLINK_H

#include "fsm_blink.h"

uint32_t fsm_blink_ll_get_time();
void test_set(void* args, bool status);

void* fsm_malloc(size_t s);
void fsm_free(void*);

#endif
