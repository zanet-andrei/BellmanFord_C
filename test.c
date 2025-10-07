#include <CUnit/CUnit.h>
#include <CUnit/Basic.h>
#include "tests/get_max_test.c"
#include "tests/get_path_test.c"
#include "tests/bellman_ford_tests.c"
#include "tests/file_reading_tests.c"


// Initialisation des données pour test_get_path


int main(int argc, char *argv[]) {
    if (CUE_SUCCESS != CU_initialize_registry())
        return CU_get_error();
    
    // Tests get_path
    //Cree un objet de type CU_pSuite qui se nomme get_path_Suite
    CU_pSuite get_path_Suite = NULL;
    //Cree la suite 'Suite_get_path' et vérifie les error
    
    get_path_Suite = CU_add_suite("Suite_get_path", NULL, NULL);
    if (NULL == get_path_Suite) {
        CU_cleanup_registry();
        return CU_get_error();
    }
    
    if ((NULL == CU_add_test(get_path_Suite, "Test assert true", test_get_path_simple)),
        (NULL == CU_add_test(get_path_Suite, "Test assert true", test_get_max)))
    {
        CU_cleanup_registry();
        return CU_get_error();
    }
    // Fin tests get_path
    
    // Debut tests Bellman-Ford
    CU_pSuite bellman_ford_Suite = NULL;
    bellman_ford_Suite = CU_add_suite("Suite_bellman_ford", NULL, NULL);
    if (bellman_ford_Suite == NULL) {
        CU_cleanup_registry();
        return CU_get_error();  
    }

    if ((NULL == CU_add_test(bellman_ford_Suite, "Testing Bellman - Source 0", test_bellman_S0)),
        NULL == CU_add_test(bellman_ford_Suite, "Testing Bellman - Source 1", test_bellman_S1),
        NULL == CU_add_test(bellman_ford_Suite, "Testing Bellman - Source 2", test_bellman_S2),
        NULL == CU_add_test(bellman_ford_Suite, "Testing Bellman - Source 3", test_bellman_S3)) {
        CU_cleanup_registry();
        return CU_get_error();  
    }
    // Fin tests Bellman

    // Debut tests file_reading
    CU_pSuite file_reading_Suite = NULL;
    file_reading_Suite = CU_add_suite("Suite file_reading.c", NULL, NULL);
    if (file_reading_Suite == NULL) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    if ((NULL == CU_add_test(file_reading_Suite, "Testing file_reading.c - binary_to_int", binary_to_int_test)),
        NULL == CU_add_test(file_reading_Suite, "Testing file_reading.c - init_file_contents", init_file_contents_test),
        NULL == CU_add_test(file_reading_Suite, "Testing file_reading.c - read_binary", read_binary_test),
        NULL == CU_add_test(file_reading_Suite, "Testing file_reading.c - init_matrix", init_matrix_test),
        NULL == CU_add_test(file_reading_Suite, "Testing file_reading.c - get_file_infos", get_file_infos_test),
        NULL == CU_add_test(file_reading_Suite, "Testing file_reading.c - read_graph", read_graph_test)) {
            CU_cleanup_registry();
            return CU_get_error();
    }
    
    // Fin tests file_reading

    //Run toutes les suite et affiche un resumé
    CU_basic_run_tests();
    CU_basic_show_failures(CU_get_failure_list());
}
