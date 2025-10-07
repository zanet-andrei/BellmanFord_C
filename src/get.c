#include "../headers/get.h"

int32_t get_len_path(int32_t dest, int32_t source, int32_t* path, int32_t len_path) {
    int32_t len = 1;
    int32_t incr = len_path-1;
    int32_t i = dest;
    
    while (i != source) {
        len++;
        i = path[i];
        incr--;
    }

    return len;
}

struct get_path_struct* get_path(int32_t dest, int32_t source, int32_t* path, int32_t len_path) {
    // initialization of the structure
    struct get_path_struct* s_path = malloc(sizeof(struct get_path_struct));
    if (s_path == NULL) {
        return NULL;
    }

    s_path->len = get_len_path(dest, source, path, len_path);
    s_path->buffer = malloc(sizeof(int32_t)*s_path->len);
    //printf("len : %d\n", s_path->len);
    if (s_path->len == 1) {
        s_path->buffer[0] = source;
        return s_path;
    }
    
    int32_t incr = 1;
    int32_t i = dest;
    int32_t buf[s_path->len];
    
    while (i != source){
        buf[incr] = path[i];
        i = path[i];
        incr++;
    }
    buf[0] = dest;

    for (int32_t i = 0; i < s_path->len ; i++) {
        s_path->buffer[i] = buf[s_path->len-i-1];
    }

    return s_path;
}


struct maximum* get_max(int32_t* dist, int32_t len_dist, int32_t s) {
    // initialization of the structure
    struct maximum* res = malloc(sizeof(struct maximum));
    if (res == NULL) {
        return NULL;
    }

    res->max_cost = INT_MIN;
    res->max_node = s;
    
    for (int node_idx = 0; node_idx < len_dist; node_idx++) {
        if (node_idx != s && dist[node_idx] != INT_MAX && 
        dist[node_idx] >= res->max_cost) {
            if (dist[node_idx] == res->max_cost && res->max_node < node_idx) {
                continue;
            } else {
                res->max_cost = dist[node_idx];
                res->max_node = node_idx;
            }
        }
    }
    
    if (res->max_cost == INT_MIN) {
        if (dist[s] != INT_MAX && dist[s] >= res->max_cost) {
            res->max_cost = dist[s];
        }
    }
    
    return res;
}
