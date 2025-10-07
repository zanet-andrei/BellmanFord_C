#include <stdio.h>
#include <limits.h>
#include <stdlib.h>
#include <stdint.h>
#include <pthread.h>

/*
* Inputs for ford_calc_dist and ford_neg_cycles
*/
typedef struct ford_inputs_s {
    int verbose;
    int32_t** dist;
    int32_t** path;
    int32_t** links_list;
    uint32_t s;
    uint32_t nb_nodes;
    uint32_t nb_links;
    int start;
    int workLength;
} ford_inputs_s;

typedef struct ford_inputs {
    int verbose;
    int32_t* dist;
    int32_t* path;
    uint32_t s;
    uint32_t nb_nodes;
    uint32_t nb_links;
    int32_t** links_list;
} ford_inputs;

/*
* IN  : ford_inputs_s struct cast as void*

* OUT : none

* in->dist[s] and in->path[s] filled
  checked for negative cycles
*/
void* ford_calc_dist_s(void* args);

/*
* IN  : ford_inputs struct cast as void*

* OUT : none

* in->dist and in->path filled
  not checked for negative cycles
*/
void* ford_calc_dist(void* args);

/*
* IN  : ford_inputs struct cast as void*

* OUT : none

* in->dist and in->path checked
  for negative cycles
*/
void* ford_neg_cycles(void* args);