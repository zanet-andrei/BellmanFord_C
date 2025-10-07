#include <stdio.h>
#include <limits.h>
#include <stdlib.h>
#include <stdint.h>

/*
* Structure used to return the distance and path from each
  execution of bellman_ford
*/
typedef struct ford_return {
    int32_t* dist;
    int32_t* path;
} ford_return;

/*
* IN  : d (int32_t*), an array of integers
        p (int32_t*), an array of integers

* OUT : struct ford_return*, a pointer to a struct ford_return
		NULL if malloc fails

* Ford_return struct malloc'd and with values dist and path
  assigned to d and p respectively
*/
struct ford_return* init_ford_return(int32_t* d, int32_t* p);

/*
* IN  : f (struct ford_return*), struct ford_return

* OUT : none

* Free variables in f and f itself
*/
void free_ford_return(struct ford_return* f);

/*
* IN  : Links    (int32_t**), a matrix
     	s        (uint32_t), source node
     	verbose  (int), an integer considered like a boolean : 0 if false, otherwise true
     	nb_links (uint32_t), links_list max index
     	nb_nodes (uint32_t), node count

* OUT : struct ford_return*, where dist and path are an array of integers
		NULL, if s >= nb_nodes
			  if dist or path are NULL
			  if when the function init_ford_return return NULL

* Computes the shortest paths
*/
struct ford_return* bellman_ford(int32_t** links_list, uint32_t s, int verbose, uint32_t nb_links, uint32_t nb_nodes);
