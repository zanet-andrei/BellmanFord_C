#include "../headers_mt/get_mt.h"
#include "../headers/get.h"

void* get_max_mt(void* args) {
    struct get_max_inputs* in = (struct get_max_inputs*) args;

    for (int source = in->start; source < in->start + in->workLength; source = source + 1) {
        in->max_cost[source] = INT_MIN;
        in->max_node[source] = source;
        for (int node_idx = 0; node_idx < in->nb_nodes; node_idx++) {
            if (node_idx != source && in->dist[source][node_idx] != INT_MAX && 
            in->dist[source][node_idx] >= in->max_cost[source]) {
                if (in->dist[source][node_idx] == in->max_cost[source] && in->max_node[source] < node_idx) {
                    continue;
                } else {
                    in->max_cost[source] = in->dist[source][node_idx];
                    in->max_node[source] = node_idx;
                }
            }
        }
        if (in->max_cost[source] == INT_MIN) {
            if (in->dist[source][source] != INT_MAX && in->dist[source][source] >= in->max_cost[source]) {
                in->max_cost[source] = in->dist[source][source];
            }
        }
    }

    return NULL;
}

void* get_path_mt(void* args) {
    struct get_path_inputs* in = (struct get_path_inputs*) args;
    
    for (int source = in->start; source < in->start + in->workLength; source = source + 1) {
        in->len[source] = get_len_path(in->dest[source], source, in->path[source], in->nb_nodes);
        in->buffer[source] = malloc(sizeof(int32_t)*in->len[source]);
        if (in->len[source] == 1) {
            in->buffer[source][0] = source;
            continue;
        }
        int incr = 1;
        int i = in->dest[source];
        int buf[in->len[source]];
        while (i != source) {
            buf[incr] = in->path[source][i];
            i = in->path[source][i];
            incr++;
        }
        buf[0] = in->dest[source];
        for (int32_t i = 0; i < in->len[source]; i++) {
            in->buffer[source][i] = buf[in->len[source]-i-1];
        }
    }

    return NULL;
}