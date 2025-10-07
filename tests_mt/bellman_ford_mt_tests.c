#include <CUnit/CUnit.h>
#include <CUnit/Basic.h>
#include "../src_mt/bellman_ford_mt.c"
#include "../src/bellman_ford.c"
#include "../src/file_reading.c"

#define NB_THREADS 4 // RPi thread count

pthread_t threads[NB_THREADS];

void CU_compareArrays(int a[], int b[], int n) {
    for (int i = 0; i < n; i = i + 1) {
        //printf("N:%d C_TEST:%d C_MT:%d\n", i, a[i], b[i]);
        CU_ASSERT_EQUAL(a[i], b[i]);
    }
    return;
}

void test_bellman_mt(void){
    struct ford_inputs_s inputs_bf[NB_THREADS];

    FILE* graph1 = fopen("graph/graph_01.bin", "rb");
    struct file_contents* contents = read_binary(graph1);
    int32_t* n_e = get_file_infos(contents->bin, 4);
    int32_t** arr = read_graph(contents->bin, 4);
    int32_t** dist = init_matrix(n_e[0], n_e[0]);
    int32_t** path = init_matrix(n_e[0], n_e[0]);

    for (int i = 0; i < n_e[0]; i = i + 1) {
        for (int j = 0; j < n_e[0]; j = j + 1) {
            dist[i][j] = INT_MAX;
            path[i][j] = -1;
        }
        dist[i][i] = 0;
    }

    int32_t** path_mono = init_matrix(n_e[0], n_e[0]);
    int32_t** dist_mono = init_matrix(n_e[0], n_e[0]);
    for (int s = 0; s < n_e[0]; s = s + 1) {
        struct ford_return* ret = bellman_ford(arr, s, 0, n_e[1], n_e[0]);
        for (int i = 0; i < n_e[0]; i = i + 1) {
            path_mono[s][i] = ret->path[i];
            dist_mono[s][i] = ret->dist[i];
        }
        free_ford_return(ret);
    }
    for (int t_id = 0; t_id < NB_THREADS; t_id = t_id + 1) {
        inputs_bf[t_id].verbose = 0;
        inputs_bf[t_id].dist = dist;
        inputs_bf[t_id].path = path;
        inputs_bf[t_id].links_list = arr;
        inputs_bf[t_id].nb_nodes = n_e[0];
        inputs_bf[t_id].nb_links = n_e[1];
        inputs_bf[t_id].start = t_id*(n_e[0]/NB_THREADS);
        inputs_bf[t_id].workLength = n_e[0]/NB_THREADS;
        
        if (t_id == NB_THREADS - 1) {
            
            inputs_bf[t_id].workLength += n_e[0] % NB_THREADS;
        }
        pthread_create(&threads[t_id], NULL, &ford_calc_dist_s, &inputs_bf[t_id]);
    }
    for (int i = 0; i < NB_THREADS; i = i + 1) {
        pthread_join(threads[i], NULL);
    }
    // Prepare inputs
    for (int i = 0; i < n_e[0]; i = i + 1) {
        CU_compareArrays(dist_mono[i], dist[i], n_e[0]);
        CU_compareArrays(path_mono[i], path[i], n_e[0]);
    }
    free_matrix(dist, n_e[0]);
    free_matrix(path, n_e[0]);
    free_matrix(arr, n_e[1]);
    free_matrix(path_mono, n_e[0]);
    free_matrix(dist_mono, n_e[0]);
    free_file_contents(contents);
    free(n_e);

    return;

}