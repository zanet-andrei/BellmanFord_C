#include <CUnit/Basic.h>
#include <CUnit/CUnit.h>
#include "../src/file_reading.c"


char* path_graph_01 = "graph/graph_01.bin";

void init_file_contents_test(void){
    struct file_contents* testing_struct = malloc(sizeof(file_contents));
    if (testing_struct == NULL) {
        return;
    }
    unsigned char bin[] = {0xFA}; // 250
    uint32_t size = sizeof(bin);
    testing_struct->bin = bin;
    testing_struct->size = size;
    struct file_contents* return_value = init_file_contents(bin, size);
    if (return_value == NULL) {
        free(testing_struct);
        return;
    }
    CU_ASSERT_EQUAL(testing_struct->bin, return_value->bin);
    CU_ASSERT_EQUAL(testing_struct->size, return_value->size);

    // Test free with valgrind
    free(return_value);
    free(testing_struct);
    return;
}

void binary_to_int_test(void){
    unsigned char bin_test1[] = {0x0A}; // 10
    unsigned char bin_test2[] = {0xFA}; // 250
    unsigned char bin_test3[] = {0x59, 0xAF, 0x33} ; // 5877555

    int32_t int_test1 = 10;
    int32_t int_test2 = 250;
    int32_t int_test3 = 5877555;

    int32_t int_return1 = binary_to_int(bin_test1, 1, 0);
    int32_t int_return2 = binary_to_int(bin_test2, 1, 0);
    int32_t int_return3 = binary_to_int(bin_test3, 3, 0);

    CU_ASSERT_EQUAL(int_test1, int_return1);
    CU_ASSERT_EQUAL(int_test2, int_return2);
    CU_ASSERT_EQUAL(int_test3, int_return3);
    return;
}

void read_binary_test(void){
    // replace 

    /*
    FILE* fp = fopen(path_graph_bin, "rb");
    if (fp == NULL) {
        printf("Impossible d'ouvrir le fichier binaire.\n");
        CU_ASSERT_EQUAL(0, 1);
        return;
    }

    unsigned char expected_graph[] = {0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0xff, 0xff, 0xff, 0xff, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05, 0xdf, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x04};
    struct file_contents* binary_graph_bin = read_binary(fp);
    for (int i = 0; i < binary_graph_bin->size; i = i + 1) {
        CU_ASSERT_EQUAL(expected_graph[i], binary_graph_bin->bin[i]);
    }    
    free_file_contents(binary_graph_bin);
    */

    FILE* fp_2 = fopen(path_graph_01, "rb");
    if (fp_2 == NULL) {
        printf("Impossible d'ouvrir le fichier binaire.\n");
        CU_ASSERT_EQUAL(0, 1);
        return;
    }
    unsigned char expected_graph_01[] = {0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02,
                                        0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x07,
                                        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x02,
                                        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00,
                                        0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x07,
                                        0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x01,
                                        0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00,
                                        0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x05};
    struct file_contents* binary_graph_01 = read_binary(fp_2);
    for (int i = 0; i < binary_graph_01->size; i = i + 1) {
        CU_ASSERT_EQUAL(expected_graph_01[i], binary_graph_01->bin[i]);

    }    
    free_file_contents(binary_graph_01);
    return;
}

void init_matrix_test(void)
{
    int32_t** matrix_vide_test = init_matrix(0, 1);
    CU_ASSERT_EQUAL(matrix_vide_test, NULL);
    int32_t** matrix_vide_test2 = init_matrix(1, 0);
    CU_ASSERT_EQUAL(matrix_vide_test2, NULL);
    int32_t** matrix_test = init_matrix(3, 2);
    if (matrix_test == NULL) 
    {
        return;             // si erreur au malloc de la fct
    }
    // Assign value in the matrix_test
    matrix_test[0][0] = 1; matrix_test[0][1] = 2; matrix_test[1][0] = 3; matrix_test[1][1] = 4; matrix_test[2][0] = 5; matrix_test[2][1] = 6;
    
    int32_t expected_matrix[3][2] = {{1, 2}, {3, 4}, {5, 6}};

    for (size_t i = 0; i < 3; i++)
    {
        for (size_t j = 0; j <2; j++)
        {
            CU_ASSERT_EQUAL(matrix_test[i][j], expected_matrix[i][j]);
        }
    }
    free_matrix(matrix_test, 3);
    return;
}

void get_file_infos_test(void){
    // Replace
    FILE* fp = fopen(path_graph_01, "rb");
        if (fp == NULL) {
            printf("Impossible d'ouvrir le fichier binaire.\n");
        }


    CU_ASSERT_EQUAL(get_file_infos(NULL, 4), NULL);
    CU_ASSERT_EQUAL(get_file_infos(0, 4), NULL);
    
    int nb_nodes = 5;
    int nb_links = 10;
    struct file_contents* readbinary = read_binary(fp);
    if (readbinary == NULL) {
        return;
    }
    int32_t* n_e = get_file_infos(readbinary->bin, 4);
    CU_ASSERT_EQUAL(get_file_infos(readbinary->bin, 0), NULL);
    CU_ASSERT_EQUAL(n_e[0], nb_nodes);
    CU_ASSERT_EQUAL(n_e[1], nb_links);
    free(n_e);
    free_file_contents(readbinary);
    return;
}
void read_graph_test(void){
    // Replace
    FILE* fp = fopen(path_graph_01, "rb");
        if (fp == NULL) {
            printf("Impossible d'ouvrir le fichier binaire.\n");
        }

    CU_ASSERT_EQUAL(read_graph(NULL, 1), NULL);
    CU_ASSERT_EQUAL(read_graph(0, 1), NULL);
    
    int32_t read_graph_matrix_expected[10][3] = {
                    {0, 2, 4},
                    {0, 4, 7},
                    {0, 1, 4},
                    {2, 0, 3},
                    {1, 0, 9},
                    {1, 4, 7},
                    {1, 3, 10},
                    {1, 2, 2},
                    {4, 0, 9},
                    {3, 2, 5},
                    };
    struct file_contents* readbinary = read_binary(fp);
    if (readbinary == NULL) {
        return;
    }
    CU_ASSERT_EQUAL(read_graph(readbinary->bin, 0), NULL);
    int32_t** retvalue = read_graph(readbinary->bin, 4);
    
    if (retvalue == NULL){
        return;
    }
    for (int i = 0; i < 10; i = i + 1) {
        for (int j = 0; j < 3; j = j + 1) {
            CU_ASSERT_EQUAL(read_graph_matrix_expected[i][j], retvalue[i][j]);
        }
    }
    free_file_contents(readbinary);
    free_matrix(retvalue, 10);
    return;
}
