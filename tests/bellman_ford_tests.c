#include <CUnit/CUnit.h>
#include <CUnit/Basic.h>
#include "../src/bellman_ford.c"

#define NB_NODES 4
#define NB_LINKS 5


void CU_compareArrays(int a[], int b[], int n) {
    for (int i = 0; i < n; i = i + 1) {
        //printf("N:%d PY:%d C:%d\n", i, a[i], b[i]);
        CU_ASSERT_EQUAL(a[i], b[i]);
    }
    return;
}


/// Rename to _bis (avoid redefinition of function in test.c)
void free_matrix_bis(int32_t** matrix, uint32_t rows) {
    // First free arrays within matrix
    for (int i = 0; i < rows; i = i + 1) {
        free(matrix[i]);
    }
    free(matrix);
}

/// Rename to _bis (avoid redefinition of function in test.c)
int32_t** init_matrix_bis(uint32_t rows, uint32_t columns) {
    // Check input
    if (columns == 0 || rows == 0) {
        return NULL;
    }
    // Initialize matrix memory
    int32_t** arr = malloc(sizeof(int32_t*)*rows);
    if (arr == NULL) {
        return NULL;
    }
    // Assign memory to each array within matrix
    for (int i = 0; i < rows; i = i + 1) {
        arr[i] = malloc(sizeof(int32_t)*columns);
        if (arr[i] == NULL) {
            free_matrix_bis(arr, i);
            return NULL;
        }
    }
    return arr;
}

// C doesn't allow int[][] instead of int** as parameter
// or int** as static type
// Free with free_matrix(matrix, columns) after every use
int32_t** testing_matrix() {
    int32_t** ret = init_matrix_bis(NB_LINKS, NB_NODES);
    // Matrix taken from small_instance.h
    ret[0][0] = 0;
    ret[0][1] = 1;
    ret[0][2] = 3;

    ret[1][0] = 0;
    ret[1][1] = 2;
    ret[1][2] = -1;
    
    ret[2][0] = 2;
    ret[2][1] = 3;
    ret[2][2] = 1;

    ret[3][0] = 3;
    ret[3][1] = 0;
    ret[3][2] = 1503;

    ret[4][0] = 3;
    ret[4][1] = 2;
    ret[4][2] = 4;
    return ret;
}

// Compared values come from source Python code
void test_bellman_S0(void){
    // Source node = 0
    int32_t bellman_dist0[NB_NODES] = {0, 3, -1, 0};
    int32_t bellman_path0[NB_NODES] = {-1, 0, 0, 2};

    int32_t** links = testing_matrix();
    if (links == NULL) {
        return;
    }
    struct ford_return* ret_s0 = bellman_ford(links, 0, 1, NB_LINKS, NB_NODES);
    CU_compareArrays(bellman_dist0, ret_s0->dist, NB_NODES);
    CU_compareArrays(bellman_path0, ret_s0->path, NB_NODES);
    free_ford_return(ret_s0);
    free_matrix_bis(links, NB_LINKS);

    return;

}
void test_bellman_S1(void){
    // Source node = 1
    int32_t bellman_dist1[NB_NODES] = {INT_MAX, 0, INT_MAX, INT_MAX};
    int32_t bellman_path1[NB_NODES] = {-1, -1, -1, -1};

    int32_t** links = testing_matrix();
    if (links == NULL) {
        return;
    }
    struct ford_return* ret_s1 = bellman_ford(links, 1, 1, NB_LINKS, NB_NODES);
    CU_compareArrays(bellman_dist1, ret_s1->dist, NB_NODES);
    CU_compareArrays(bellman_path1, ret_s1->path, NB_NODES);
    free_ford_return(ret_s1);
    free_matrix_bis(links, NB_LINKS);

    return;
}
void test_bellman_S2(void){
    // Source node = 2
    int32_t bellman_dist2[NB_NODES] = {1504, 1507, 0, 1};
    int32_t bellman_path2[NB_NODES] = {3, 0, -1, 2};

    int32_t** links = testing_matrix();
    if (links == NULL) {
        return;
    }
    struct ford_return* ret_s2 = bellman_ford(links, 2, 1, NB_LINKS, NB_NODES);
    CU_compareArrays(bellman_dist2, ret_s2->dist, NB_NODES);
    CU_compareArrays(bellman_path2, ret_s2->path, NB_NODES);
    free_ford_return(ret_s2);
    free_matrix_bis(links, NB_LINKS);

    return;
}
void test_bellman_S3(void){
    // Source node = 3
    int32_t bellman_dist3[NB_NODES] = {1503, 1506, 4, 0};
    int32_t bellman_path3[NB_NODES] = {3, 0, 3, -1};
  
    int32_t** links = testing_matrix();
    if (links == NULL) {
        return;
    }
    struct ford_return* ret_s3 = bellman_ford(links, 3, 1, NB_LINKS, NB_NODES);
    CU_compareArrays(bellman_dist3, ret_s3->dist, NB_NODES);
    CU_compareArrays(bellman_path3, ret_s3->path, NB_NODES);
    free_ford_return(ret_s3);
    free_matrix_bis(links, NB_LINKS);

    return;
}

void test_bellman_S_OOB(void){
    // sOURCE OOB
    int32_t** links = testing_matrix();
    if (links == NULL) {
        return;
    }
    struct ford_return* ret_S_OOB = bellman_ford(links, 4, 1, NB_LINKS, NB_NODES);
    CU_ASSERT_EQUAL(ret_S_OOB, NULL);
    free_matrix_bis(links, NB_LINKS);
    return;
}
