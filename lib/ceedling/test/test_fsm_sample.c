#include "unity.h"

#define TEST_CASE(...)
#define TEST_RANGE(...)

#include "fsm.h"
#include "fsm_sample.h"
#include "mock_test_fsm_sample.h"

#include <stdlib.h>
#include <string.h>
#include <stddef.h>

fsm_t *f;
fsm_sample_args_t args;

#define MAX_MALLOC_LOG 2
void* g_ptr[MAX_MALLOC_LOG];

#define SAMPLE_ELEMENTS	5

int test_buffer[SAMPLE_ELEMENTS];

/**
 * @file test_fsm_sample.c
 * @author 
 * @author 
 * @brief Tests to develop new generic fsm_sample
 * @version 0.1
 * @date 2024-11-25
 * 
 */


/**
 * @brief Function called before each test to setup the common data: default value in args and 0 in sample buffer
 */
void setUp(void)
{
    f = (fsm_t*)1;

    args.system_id = 0;
    args.sample = test_sample;
    args.sample_args = NULL;
    args.write = test_write;
    args.write_args = NULL;
    args.timeout = 5;
    args.sample_bytes = SAMPLE_ELEMENTS*sizeof(int);

    memset(test_buffer, 0, sizeof(int)*SAMPLE_ELEMENTS);
}

/**
 * @brief Function called after each test to clean up everything.
 */
void tearDown(void)
{
}

/**
 * @brief Stub or Callback for fsm_malloc that calls real malloc. 
 * 
 * @param[in] s Amount of bytes to allocate
 * @param[in] n Amount of calls to this function
 * 
 * @return pointer to allocated memory if success; NULL if fails
 * 
 */
static void* cb_malloc(size_t s, int n) {
    return malloc(s);
}

/**
 * @brief Stub or Callback for fsm_malloc that calls real malloc and logs the allocated memory pointers. 
 * 
 * @param[in] s Amount of bytes to allocate
 * @param[in] n Amount of calls to this function
 * 
 * @return pointer to allocated memory if success; NULL if fails
 * 
 */
static void* cb_malloc_log(size_t s, int n) {
    if (n < MAX_MALLOC_LOG) {
        for (int i=n; i>0; i--) {
            g_ptr[i] = g_ptr[i-1];
        }
        g_ptr[0] = malloc(s);
        return g_ptr[0];
    } else {
        return malloc(s);
    }
}

/**
 * @brief Stub or Callback for fsm_malloc that returns once the result of malloc, and then NULL. 
 * 
 * @param[in] s Amount of bytes to allocate
 * @param[in] n Amount of calls to this function
 * 
 * @return pointer to allocated memory if success; NULL if fails
 * 
 */
static void* cb_malloc_once(size_t s, int n) {
    if (n >= 1) {
        return NULL;
    }
    return malloc(s);
}

/**
 * @brief Stub or Callback for fsm_free that calls real free. 
 * 
 * @param[in] p Pointer to allocated memory to free
 * @param[in] n Amount of calls to this function
 * 
 */
static void cb_free(void* p, int n) {
    return free(p);
}

/**
 * @brief Stub or Callback sample function that fills buffer with sequential data. 
 * 
 * @param[in] p Pointer to buffer memory
 * @param[in] args Arguments for sample function
 * @param[in] n Amount of calls to this function
 * 
 */
void stub_sample(void* buffer, void* args, int n) {
    int i;

    //Fake of sample: fill with consecutive values
    int* int_buffer = (int*)buffer;
    for (i=0; i<SAMPLE_ELEMENTS; i++) {
        int_buffer[i] = i+1;
    }
}

/**
 * @brief Stub or Callback sample function that copies sampled data to test_buffer. 
 * 
 * @param[in] p Pointer to allocated memory to free
 * @param[in] n Amount of calls to this function
 * 
 */
void stub_write(void* buffer, void* args, int n) {
    //Fake of write: copy sample buffer content to our test_buffer
    memcpy(test_buffer, buffer, sizeof(int)*SAMPLE_ELEMENTS);
}

// /**
//  * @brief Comprueba que la funcion de fsm_sample_new devuelve NULL si no tiene argumentos sin reservar memoria
//  *
//  */
// void test_fsm_sample_new_nullWhenNullArgumentsNoFsmMallocCall(void)
// {
//     f = (fsm_t*)1;

//     fsm_sample_ll_get_time_IgnoreAndReturn(0);
//     fsm_sample_ll_get_system_status_IgnoreAndReturn(0);

//     f = fsm_sample_new(NULL);

//     TEST_ASSERT_NULL (f);
// }

// /**
//  * @brief Comprueba que la funcion de fsm_sample_new devuelve NULL si no tiene función sample sin reservar memoria
//  *
//  */
// void test_fsm_sample_new_nullWhenNullSampleNoFsmMallocCall(void)
// {
//     f = (fsm_t*)1;
//     args.sample = NULL;

//     fsm_sample_ll_get_time_IgnoreAndReturn(0);
//     fsm_sample_ll_get_system_status_IgnoreAndReturn(0);

//     f = fsm_sample_new(&args);

//     TEST_ASSERT_NULL (f);
// }

// /**
//  * @brief Comprueba que la funcion de fsm_sample_new devuelve NULL si no tiene función write sin reservar memoria
//  *
//  */
// void test_fsm_sample_new_nullWhenNullWriteNoFsmMallocCall(void)
// {
//     f = (fsm_t*)1;
//     args.write = NULL;

//     fsm_sample_ll_get_time_IgnoreAndReturn(0);
//     fsm_sample_ll_get_system_status_IgnoreAndReturn(0);

//     f = fsm_sample_new(&args);

//     TEST_ASSERT_NULL (f);
// }

// /**
//  * @brief Comprueba que la funcion de fsm_sample_new devuelve NULL si sample_bytes es 0 sin reservar memoria
//  *
//  */
// void test_fsm_sample_new_nullWhen0SampleBytesNoFsmMallocCall(void)
// {
//     f = (fsm_t*)1;
//     args.sample_bytes = 0;

//     fsm_sample_ll_get_time_IgnoreAndReturn(0);
//     fsm_sample_ll_get_system_status_IgnoreAndReturn(0);

//     f = fsm_sample_new(&args);

//     TEST_ASSERT_NULL (f);
// }

// /**
//  * @brief Comprueba que la funcion de fsm_sample_new devuelve NULL si timeout es 0 sin reservar memoria
//  *
//  */
// void test_fsm_sample_new_nullWhenTimeoutIs0NoFsmMallocCall(void)
// {
//     f = (fsm_t*)1;
//     args.timeout = 0;

//     fsm_sample_ll_get_time_IgnoreAndReturn(0);
//     fsm_sample_ll_get_system_status_IgnoreAndReturn(0);

//     f = fsm_sample_new(&args);

//     TEST_ASSERT_NULL (f);
// }

// /**
//  * @brief Comprueba que la funcion de fsm_sample_new devuelve NULL si fsm_malloc devuelve NULL
//  *
//  */
// void test_fsm_sample_new_nullWhenFsmMallocNull(void)
// {
//     f = (fsm_t*)1;

//     fsm_sample_ll_get_time_IgnoreAndReturn(0);
//     fsm_sample_ll_get_system_status_IgnoreAndReturn(0);
//     fsm_malloc_ExpectAnyArgsAndReturn(NULL);

//     f = fsm_sample_new(&args);

//     TEST_ASSERT_NULL (f);
// }

// /**
//  * @brief Comprueba que la funcion de fsm_sample_new devuelve NULL si el primer fsm_malloc es correcto y el segundo devuelve NULL.
//  *        Comprueba que libera la memoria del primero llamando a fsm_free
//  */
// void test_fsm_sample_new_nullWhenSecondFsmMallocNullAndFreeFirstFsmMalloc(void)
// {
//     f = (fsm_t*)1;

//     fsm_sample_ll_get_time_IgnoreAndReturn(0);
//     fsm_sample_ll_get_system_status_IgnoreAndReturn(0);
//     fsm_malloc_AddCallback(cb_malloc_once);
//     fsm_malloc_ExpectAnyArgsAndReturn(NULL);    //Ignore rerturn value, there is a callback
//     fsm_malloc_ExpectAnyArgsAndReturn(NULL);    //Ignore rerturn value, there is a callback

//     fsm_free_AddCallback(cb_free);
//     fsm_free_ExpectAnyArgs();

//     f = fsm_sample_new(&args);

//     TEST_ASSERT_NULL (f);
// }

// /**
//  * @brief Comprueba que la funcion de fsm_sample_destroy llama a fsm_free dos veces.
//  */
// void test_fsm_sample_destroy_callsFsmFreeTwiceOnValidFsmSample(void)
// {
//     f = (fsm_t*)1;

//     fsm_sample_ll_get_time_IgnoreAndReturn(0);
//     fsm_sample_ll_get_system_status_IgnoreAndReturn(0);
//     fsm_malloc_AddCallback(cb_malloc_log);
//     fsm_malloc_ExpectAnyArgsAndReturn(NULL);    //Ignore rerturn value, there is a callback
//     fsm_malloc_ExpectAnyArgsAndReturn(NULL);    //Ignore rerturn value, there is a callback

//     f = fsm_sample_new(&args);

//     TEST_ASSERT_NOT_NULL(f);
//     fsm_free_AddCallback(cb_free);
//     fsm_free_Expect(g_ptr[0]);
//     fsm_free_Expect(g_ptr[1]);

//     fsm_sample_destroy(f);
// }

// /**
//  * @brief Dos creaciones dan direcciones distintas
//  *
//  */
// void test_fsm_sample_new_supportsTwoInstances(void)
// {
//     fsm_t* f2 = (fsm_t*)1;
//     f = (fsm_t*)1;

//     fsm_malloc_StubWithCallback(cb_malloc);
//     fsm_free_StubWithCallback(cb_free);

//     f = fsm_sample_new(&args);
//     f2 = fsm_sample_new(&args);

//     TEST_ASSERT_NOT_EQUAL(f, f2);

//     fsm_sample_destroy(f);
//     fsm_sample_destroy(f2);
// }

// /**
//  * @brief Comprueba que la funcion de fsm_fire con fsm_sample llama a fsm_sample_ll_get_system_status con el argumento system_id
//  *        aunque se haya modificado en la estructura args después (copia propia)
//  *
//  */
// void test_fsm_sample_fsmFireCallsGetSystemStatusWithCorrectArgument(void)
// {
//     fsm_malloc_StubWithCallback(cb_malloc);
//     fsm_free_StubWithCallback(cb_free);

//     args.system_id = 3;
//     fsm_sample_ll_get_time_IgnoreAndReturn(0);
//     fsm_sample_ll_get_system_status_ExpectAndReturn(args.system_id, 1);

//     f = fsm_sample_new(&args);

//     args.system_id = 0;
//     fsm_fire(f);

//     fsm_sample_destroy(f);
// }

// /**
//  * @brief Comprueba que la funcion de fsm_fire con fsm_sample llama a fsm_sample_ll_get_time si el sistema esta encendido
//  *
//  */
// void test_fsm_sample_fsmFireCallsGetTickCalledWhenSystemOn(void)
// {
//     fsm_malloc_StubWithCallback(cb_malloc);
//     fsm_free_StubWithCallback(cb_free);

//     fsm_sample_ll_get_time_ExpectAndReturn(0);
//     fsm_sample_ll_get_system_status_IgnoreAndReturn(1);

//     f = fsm_sample_new(&args);

//     fsm_fire(f);

//     fsm_sample_destroy(f);
// }

// /**
//  * @brief Comprueba que la funcion de fsm_fire con fsm_sample no llama a fsm_sample_ll_get_time si el sistema esta apagado
//  *
//  */
// void test_fsm_sample_fsmFireCallsGetTickNotCalledWhenSystemOff(void)
// {
//     fsm_malloc_StubWithCallback(cb_malloc);
//     fsm_free_StubWithCallback(cb_free);

//     //No fsm_sample_ll_get_time_Ignore to monitor that no call is done to fsm_sample_ll_get_time function
//     fsm_sample_ll_get_system_status_IgnoreAndReturn(0);

//     f = fsm_sample_new(&args);

//     fsm_fire(f);
//     fsm_fire(f);
//     fsm_fire(f);

//     fsm_sample_destroy(f);
// }

// /**
//  * @brief Comprueba que la funcion de fsm_fire con fsm_sample llama test_sample y test_write cuando el tick vale timeout
//  *
//  */
// void test_fsm_sample_fsmFireCallsSampleAndWriteOnceWhenSystemOnAndTimeoutOnce(void)
// {
//     fsm_malloc_StubWithCallback(cb_malloc);
//     fsm_free_StubWithCallback(cb_free);

//     fsm_sample_ll_get_time_IgnoreAndReturn(0);
//     fsm_sample_ll_get_system_status_IgnoreAndReturn(1);

//     //Test monitor that these functions are called, no matter which is the argument value used
//     test_sample_ExpectAnyArgs();
//     test_write_ExpectAnyArgs();

//     f = fsm_sample_new(&args);

//     fsm_fire(f);

//     //Update tick returned to simulate the pass of time
//     fsm_sample_ll_get_time_IgnoreAndReturn(args.timeout);
//     fsm_fire(f);

//     fsm_sample_destroy(f);
// }

// /**
//  * @brief Comprueba que la funcion de fsm_fire con fsm_sample llama test_sample y test_write
//  *        con mismo buffer cuando el tick vale timeout 
//  *
//  */
// void test_fsm_sample_fsmFireCallsSampleAndWriteWithBuffer(void)
// {
// 	int expected_buffer[SAMPLE_ELEMENTS];
// 	int i;
// 	for (i=0; i<SAMPLE_ELEMENTS; i++) {
// 		expected_buffer[i] = i+1;
// 	}

//     fsm_malloc_StubWithCallback(cb_malloc);
//     fsm_free_StubWithCallback(cb_free);
//     fsm_sample_ll_get_time_IgnoreAndReturn(0);
//     fsm_sample_ll_get_system_status_IgnoreAndReturn(1);

//     //Use stubs, more complex function implementation than mock. Fill samples with increasing consecutive values
//     test_sample_Stub(stub_sample);
//     test_write_Stub(stub_write);

//     f = fsm_sample_new(&args);

//     fsm_fire(f);

//     //Update tick returned to simulate the pass of time
//     fsm_sample_ll_get_time_IgnoreAndReturn(args.timeout);
//     fsm_fire(f);

//     TEST_ASSERT_EQUAL_INT_ARRAY(expected_buffer, test_buffer, SAMPLE_ELEMENTS);

//     fsm_sample_destroy(f);
// }

// /**
//  * @brief Comprueba que la funcion de fsm_fire con fsm_sample llama test_sample y test_write 
//  *        con argumentos pasados en inicialización cuando el tick vale timeout 
//  *
//  */
// void test_fsm_sample_fsmFireCallsSampleAndWriteWithArgs(void)
// {
//     args.sample_args = (void*)18;
//     args.write_args = (void*)25;

//     fsm_malloc_StubWithCallback(cb_malloc);
//     fsm_free_StubWithCallback(cb_free);
//     fsm_sample_ll_get_time_IgnoreAndReturn(0);
//     fsm_sample_ll_get_system_status_IgnoreAndReturn(1);

//     //Monitor call to test_sample, forgetting about first argument buffer, checking second argument
//     test_sample_Expect(NULL, args.sample_args);
//     test_sample_IgnoreArg_buffer();

//     //Monitor call to test_write, forgetting about first argument buffer, checking second argument
//     test_write_Expect(NULL, args.write_args);
//     test_write_IgnoreArg_buffer();

//     f = fsm_sample_new(&args);

//     fsm_fire(f);

//     //Update tick returned to simulate the pass of time
//     fsm_sample_ll_get_time_IgnoreAndReturn(args.timeout);
//     fsm_fire(f);

//     fsm_sample_destroy(f);
// }

// /**
//  * @brief Comprueba que la funcion de fsm_fire con fsm_sample llama test_sample y test_write
//  *        solo una vez hasta que el tick es el doble, aunque se haya activado tarde
//  *
//  */
// void test_fsm_sample_fsmFireCallsSampleAndWriteOnceAsTickIncreasesToDoubleTimeoutWhereItIsAgain(void)
// {
//     fsm_malloc_StubWithCallback(cb_malloc);
//     fsm_free_StubWithCallback(cb_free);
//     fsm_sample_ll_get_time_IgnoreAndReturn(0);
//     fsm_sample_ll_get_system_status_IgnoreAndReturn(1);
//     test_sample_ExpectAnyArgs();
//     test_write_ExpectAnyArgs();

//     f = fsm_sample_new(&args);

//     fsm_fire(f);

//     //Update tick returned to simulate the pass of time
//     fsm_sample_ll_get_time_StopIgnore();
//     fsm_sample_ll_get_time_IgnoreAndReturn(args.timeout+1);
//     fsm_fire(f);

//     //No llama test_sample ni test_write
//     fsm_sample_ll_get_time_StopIgnore();
//     fsm_sample_ll_get_time_IgnoreAndReturn(2*args.timeout-1);
//     fsm_fire(f);

//     //Update tick returned to simulate the pass of time
//     fsm_sample_ll_get_time_StopIgnore();
//     fsm_sample_ll_get_time_IgnoreAndReturn(2*args.timeout);
//     test_sample_ExpectAnyArgs();
//     test_write_ExpectAnyArgs();

//     fsm_fire(f);

//     fsm_sample_destroy(f);
// }

// /**
//  * @brief Comprueba que la funcion de fsm_fire con fsm_sample llama test_sample y test_write 
//  *        cuando el tick vale timeout y, al apagar, no se vuelve a llamar
//  *
//  */
// void test_fsm_sample_fsmFireNoCallSampleNorWriteWhenSystemOff(void)
// {
//     fsm_malloc_StubWithCallback(cb_malloc);
//     fsm_free_StubWithCallback(cb_free);

//     fsm_sample_ll_get_time_IgnoreAndReturn(0);
//     fsm_sample_ll_get_system_status_IgnoreAndReturn(1);

//     f = fsm_sample_new(&args);

//     fsm_fire(f);

//     //Update tick returned to simulate the pass of time
//     fsm_sample_ll_get_time_StopIgnore();
//     fsm_sample_ll_get_time_IgnoreAndReturn(args.timeout);
//     test_sample_Expect(NULL, args.sample_args);
//     test_sample_IgnoreArg_buffer();
//     test_write_Expect(NULL, args.write_args);
//     test_write_IgnoreArg_buffer();
//     fsm_fire(f);

//     //No call to test_sample nor test_write expected
//     fsm_fire(f);

//     //Update tick returned to simulate the pass of time
//     fsm_sample_ll_get_time_StopIgnore();
//     fsm_sample_ll_get_time_IgnoreAndReturn(2*args.timeout);
//     fsm_sample_ll_get_system_status_IgnoreAndReturn(0);

//     //No llama test_sample ni test_write
//     fsm_fire(f);

//     fsm_sample_destroy(f);
// }

// /**
//  * @brief Dos creaciones pueden funcionar a la vez
//  *
//  */
// void test_fsm_sample_newSupportsTwoInstancesRunning(void)
// {
//     fsm_t* f2 = (fsm_t*)1;
//     f = (fsm_t*)1;

//     fsm_malloc_StubWithCallback(cb_malloc);
//     fsm_free_StubWithCallback(cb_free);
//     fsm_sample_ll_get_time_IgnoreAndReturn(0);
//     fsm_sample_ll_get_system_status_IgnoreAndReturn(1);

//     //Expect from first

//     f = fsm_sample_new(&args);

//     args.timeout = 8;
//     args.sample = test_sample2;
//     args.sample_args = (void*)1;
//     args.write = test_write2;
//     args.write_args = (void*)1;
//     f2 = fsm_sample_new(&args);

//     fsm_fire(f);
//     fsm_fire(f2);

//     //Update tick returned to simulate the pass of time
//     //1x5 ticks
//     fsm_sample_ll_get_time_IgnoreAndReturn(5);
//     test_sample_Expect(NULL, NULL);
//     test_write_Expect(NULL, NULL);
//     test_sample_IgnoreArg_buffer();
//     test_write_IgnoreArg_buffer();

//     fsm_fire(f);
//     fsm_fire(f2);

//     //1x8 ticks
//     fsm_sample_ll_get_time_IgnoreAndReturn(8);
//     test_sample2_Expect(NULL, (void*)1);
//     test_write2_Expect(NULL, (void*)1);
//     test_sample2_IgnoreArg_buffer();
//     test_write2_IgnoreArg_buffer();
//     fsm_fire(f);
//     fsm_fire(f2);

//     //2x5 ticks
//     fsm_sample_ll_get_time_IgnoreAndReturn(10);
//     test_sample_Expect(NULL, NULL);
//     test_write_Expect(NULL, NULL);
//     test_sample_IgnoreArg_buffer();
//     test_write_IgnoreArg_buffer();
//     fsm_fire(f);
//     fsm_fire(f2);

//     //3x5 ticks
//     fsm_sample_ll_get_time_IgnoreAndReturn(15);
//     test_sample_Expect(NULL, NULL);
//     test_write_Expect(NULL, NULL);
//     test_sample_IgnoreArg_buffer();
//     test_write_IgnoreArg_buffer();
//     fsm_fire(f);
//     fsm_fire(f2);

//     //2x8 ticks
//     fsm_sample_ll_get_time_IgnoreAndReturn(16);
//     test_sample2_Expect(NULL, (void*)1);
//     test_write2_Expect(NULL, (void*)1);
//     test_sample2_IgnoreArg_buffer();
//     test_write2_IgnoreArg_buffer();
//     fsm_fire(f);
//     fsm_fire(f2);

//     fsm_sample_destroy(f);
//     fsm_sample_destroy(f2);
// }



