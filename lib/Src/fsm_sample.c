#include "fsm_sample.h"

enum {
    IDLE,
    ACTIVE
};

typedef struct {
    fsm_t f;
    fsm_sample_args_t args;
    void *buffer;
    uint32_t next_timeout;
} fsm_sample_t;

static bool check_system_on(fsm_t *p_fsm)
{
    fsm_sample_t *p_sample = (fsm_sample_t *)p_fsm;
    return fsm_sample_ll_get_system_status(p_sample->args.system_id) != 0;
}

static bool check_system_off(fsm_t *p_fsm)
{
    fsm_sample_t *p_sample = (fsm_sample_t *)p_fsm;
    return fsm_sample_ll_get_system_status(p_sample->args.system_id) == 0;
}

static bool check_timeout(fsm_t *p_fsm)
{
    fsm_sample_t *p_sample = (fsm_sample_t *)p_fsm;
    uint32_t now = fsm_sample_ll_get_time();
    return ((int32_t)(now - p_sample->next_timeout) >= 0);
}

static void do_start(fsm_t *p_fsm)
{
    fsm_sample_t *p_sample = (fsm_sample_t *)p_fsm;
    p_sample->next_timeout = fsm_sample_ll_get_time() + p_sample->args.timeout;
}

static void do_sample(fsm_t *p_fsm)
{
    fsm_sample_t *p_sample = (fsm_sample_t *)p_fsm;
    p_sample->args.sample(p_sample->buffer, p_sample->args.sample_args);
    p_sample->args.write(p_sample->buffer, p_sample->args.write_args);
    p_sample->next_timeout += p_sample->args.timeout;
}

static fsm_trans_t g_sample_tt[] = {
    {IDLE,   check_system_on,  ACTIVE, do_start},
    {ACTIVE, check_system_off, IDLE,   NULL},
    {ACTIVE, check_timeout,    ACTIVE, do_sample},
    {-1, NULL, -1, NULL}
};

fsm_t* fsm_sample_new(fsm_sample_args_t* data)
{
    if (data == NULL || data->sample == NULL || data->write == NULL ||
        data->sample_bytes == 0 || data->timeout == 0) {
        return NULL;
    }

    fsm_sample_t *p_fsm = (fsm_sample_t *)fsm_malloc(sizeof(fsm_sample_t));
    if (p_fsm == NULL) {
        return NULL;
    }

    p_fsm->buffer = fsm_malloc(data->sample_bytes);
    if (p_fsm->buffer == NULL) {
        fsm_free(p_fsm);
        return NULL;
    }

    fsm_init((fsm_t *)p_fsm, g_sample_tt);
    p_fsm->args = *data;
    p_fsm->next_timeout = 0;

    return (fsm_t *)p_fsm;
}

void fsm_sample_destroy(fsm_t* f)
{
    if (f != NULL) {
        fsm_sample_t *p_fsm = (fsm_sample_t *)f;
        fsm_free(p_fsm->buffer);
        fsm_free(p_fsm);
    }
}
