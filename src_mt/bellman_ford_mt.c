#include "../headers_mt/bellman_ford_mt.h"

void* ford_calc_dist(void* args) {
    struct ford_inputs* in = (struct ford_inputs*) args;

    // Parse args
    int32_t* dist = in->dist;
    int32_t* path = in->path;
    int32_t** links_list = in->links_list;  
    uint32_t nb_links = in->nb_links;
    uint32_t nb_nodes = in->nb_nodes;
     
    for (int i = 0; i < nb_nodes-1; i = i + 1) {
        for (int k = 0; k < nb_links; k = k + 1) {
            uint32_t node_from = (uint32_t) links_list[k][0];
            uint32_t node_to = (uint32_t) links_list[k][1];
            int32_t cost = (int32_t) links_list[k][2];
            if (dist[node_from] != INT_MAX && dist[node_to] > dist[node_from] + cost) {
                dist[node_to] = dist[node_from] + cost;
                path[node_to] = node_from;
            }   
        }
    }

    return NULL;
}

void* ford_neg_cycles(void* args) {
    struct ford_inputs* in = (struct ford_inputs*)args;

    // Parse args
    int32_t* dist = in->dist;
    int32_t* path = in->path;
    int32_t** links_list = in->links_list;
    uint32_t nb_nodes = in->nb_nodes;    
    uint32_t nb_links = in->nb_links;
    int verbose = in->verbose;
    uint32_t s = in->s;

    for (int k = 0; k < nb_links; k = k + 1) {
        uint32_t node_from = (uint32_t) links_list[k][0];
        uint32_t node_to = (uint32_t) links_list[k][1];
        int32_t cost = (int32_t) links_list[k][2]; 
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

    return NULL;
}

void* ford_calc_dist_s(void* args) {
    struct ford_inputs_s* in = (struct ford_inputs_s*) args;
    struct ford_inputs arg;
    arg.nb_links = in->nb_links;
    arg.nb_nodes = in->nb_nodes;
    arg.verbose = in->verbose;
    arg.links_list = in->links_list;

    for (int i = in->start; i < in->start+in->workLength; i = i + 1) {
        arg.path = in->path[i];
        arg.dist = in->dist[i];
        arg.s = i;
        ford_calc_dist(&arg);
        ford_neg_cycles(&arg);
    }

    return NULL;
}