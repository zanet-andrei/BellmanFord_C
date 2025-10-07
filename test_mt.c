#include <CUnit/CUnit.h>
#include <CUnit/Basic.h>
#include "tests_mt/bellman_ford_mt_tests.c"

int main(int argc, char *argv[]) {
    if (CUE_SUCCESS != CU_initialize_registry())
        return CU_get_error();
    
    CU_pSuite bf_mt_suite = NULL;
    
    bf_mt_suite = CU_add_suite("Suite_BF_MT", NULL, NULL);
    if (NULL == bf_mt_suite) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    if (NULL == CU_add_test(bf_mt_suite, "Testing Bellman Ford MT", test_bellman_mt)) {
        CU_cleanup_registry();
        return CU_get_error();  
    }

    CU_basic_run_tests();
    CU_basic_show_failures(CU_get_failure_list());
}