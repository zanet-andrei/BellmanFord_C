#include <pthread.h>
#include <stdint.h>
#include <stdlib.h>
#include <limits.h>
#include <stdio.h>

/*
* Inputs for get_path_mt and get_max_mt
*/
typedef struct get_max_inputs{
    int32_t** dist;
    int nb_nodes;
    int* max_cost;
    int* max_node;
    int start;
    int workLength;
} get_max_inputs;

typedef struct get_path_inputs{
    int32_t* dest;
    int32_t** path;
    int nb_nodes;
    int start;
    int workLength;
    int32_t** buffer;
    int32_t* len;
} get_path_inputs;

/*
* IN  : get_path_inputs struct cast as void pointer

* OUT : none

* Max_cost and max_node filled appropriately
*/
void* get_path_mt(void* args);

/*
* IN  : get_max_inputs struct cast as void pointer
* OUT : none

* Max_cost and max_node filled appropriately
*/
void* get_max_mt(void* args);