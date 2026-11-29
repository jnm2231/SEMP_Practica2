#ifndef _TEST_FSM_SAMPLE_H
#define _TEST_FSM_SAMPLE_H

#include "fsm_sample.h"

void test_sample(void* buffer, void* args);
void test_write(void* buffer, void* args);
void test_sample2(void* buffer, void* args);
void test_write2(void* buffer, void* args);

uint32_t fsm_sample_ll_get_time();
uint32_t fsm_sample_ll_get_system_status(uint32_t system_id);

void* fsm_malloc(size_t s);
void fsm_free(void*);

#endif
