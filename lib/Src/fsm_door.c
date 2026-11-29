#include "fsm_door.h"

enum {
    IDLE
};

static bool
check_false(fsm_t *p_fsm)
{
    (void)p_fsm;
    return false;
}

static fsm_trans_t 
g_door_tt[] = {
    {IDLE,          check_false,       IDLE,    NULL},
    {-1, NULL, -1, NULL}
};

