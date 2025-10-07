#include "../headers/bellman_ford.h"

struct ford_return* init_ford_return(int32_t* d, int32_t* p) {
    struct ford_return* ret = malloc(sizeof(ford_return));
    if (ret == NULL) {
        return NULL;
    }

    ret->dist = d;
    ret->path = p;
    
    return ret;
}

void free_ford_return(struct ford_return* f) {
    free(f->dist);
    free(f->path);
    free(f);
}

struct ford_return* bellman_ford(int32_t** links_list, uint32_t s, int verbose, uint32_t nb_links, uint32_t nb_nodes) {
    // Check inputs
    if (s >= nb_nodes) {
        return NULL;
    }
    // Allocate memory for outputs
    int32_t* dist = malloc(sizeof(int32_t)*nb_nodes);
    int32_t* path = malloc(sizeof(int32_t)*nb_nodes);
    if (dist == NULL || path == NULL) {
        return NULL;
    }
    
    // Initialize dist and path
    for (int i = 0; i < nb_nodes; i = i + 1) {
        dist[i] = INT_MAX;
        path[i] = -1;
    }
    dist[s] = 0; // Distance from source node is 0
    for (int j = 0; j < nb_nodes-1; j = j + 1) {
        for (int k = 0; k < nb_links; k = k + 1) {
            // Iterate through links matrix
            uint32_t node_from = (uint32_t)links_list[k][0];
            uint32_t node_to = (uint32_t)links_list[k][1];
            int32_t cost = (int32_t)links_list[k][2];
            if (dist[node_from] != INT_MAX && dist[node_to] > dist[node_from] + cost) {
                // Math magic
                dist[node_to] = dist[node_from] + cost;
                path[node_to] = node_from;
            }
        }
    }

    // Check for negative cycles
    for (int l = 0; l < nb_links; l = l + 1) {
        uint32_t node_from = (uint32_t)links_list[l][0];
        uint32_t node_to = (uint32_t)links_list[l][1];
        int32_t cost = (int32_t)links_list[l][2]; 
        if (dist[node_from] != INT_MAX && dist[node_to] > dist[node_from] + cost) {
            if (verbose) {
                printf("Cycle negatif detecte\n");
            }
            for (int i = 0; i < nb_nodes; i = i + 1) {
                dist[i] = INT_MAX;
                path[i] = -1;
            }
            dist[s] = 0;
        }
    }

    struct ford_return* ret_value = init_ford_return(dist, path);
    if (ret_value == NULL) {
        free(dist);
        free(path);
        return NULL;
    }
	
    return ret_value;
}