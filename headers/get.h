#include <stdint.h>
#include <stdlib.h>
#include <limits.h>
#include <stdio.h>

/*
* Max structure to define the maximum cost and the associated node
*/
typedef struct maximum {
    int32_t max_cost;
    int32_t max_node;
} max;

/*
* Get_path_struct structure containing a buffer who store the path from a node to other node
  and len who store the length of the path
*/
typedef struct get_path_struct {
    int32_t* buffer;
    int32_t len;
} get_path_struct;


/*
* Result structure containing all the information about the graph like
  the number of node
*/
typedef struct result {
    int32_t node_nbr;
    int32_t* sources;
    int32_t* destinations;
    int32_t* cost;
    int32_t* len_chemin;
    int32_t** path;
    int32_t** distances;
    int32_t** result;
} result;

/*
* IN  : dist     (int32_t*), an array containing the distance between all node and `s`
        len_dist (int32_t), the length of the array `dist`
        s        (int32_t), the node for which we wish to have the maximum

* OUT : struct maximum*, a pointer to a struct maximum 

* Return the node's index whose a path of `s` to this node exist and
  the cost of this path is the longest between every node whose have a path from `s` 
*/
struct maximum* get_max(int32_t* dist, int32_t len_dist, int32_t s);

/*
* IN  : dest     (int32_t), the node with de longest path from the node source
        source   (int32_t), the node where we begin the path
        path     (int32_t*), an array containing all the path 
        len_path (int32_t), the length of the array `path`

* OUT : struct get_path_struct*, a pointer to a struct get_path_struct

* Put in the buffer of the struct get_path_struct what we return,
  the path of `source` from `dest` using the array of precedence `path`
*/
struct get_path_struct* get_path(int32_t dest, int32_t source, int32_t* path, int32_t len_path);

/*
* IN  : dest     (int32_t), the node with de longest path from the node source
        source   (int32_t), the node where we begin the path
        path     (int32_t*), an array containing all the path 
        len_path (int32_t), the length of the array `path`

* OUT : int, the length of the final path

* Return the length of the final path
*/
int get_len_path(int32_t dest, int32_t source, int32_t* path, int32_t len_path);
