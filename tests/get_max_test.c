#include <CUnit/CUnit.h>
#include <CUnit/Basic.h>
#include "../src/get.c"

// push d'un test faux
void test_get_max(void){

    int dist [5] ={9,13,13,23,0};
    struct maximum* res = get_max(dist,5,4);
    int dest = 3;
    int cout = 23;
    //printf("1 : %d \n 2 : %d \n", res.max_cost , res.max_node);
    CU_ASSERT_EQUAL(res->max_cost, cout);
    CU_ASSERT_EQUAL(res->max_node, dest);
    free(res);

    int dist2[5] = {8,12,5,0,15};
    res = get_max(dist2,5,3);
    dest = 4;
    cout = 15;
    CU_ASSERT_EQUAL(res->max_cost, cout);
    CU_ASSERT_EQUAL(res->max_node, dest);
    free(res);

    int dist3[5] ={3,7,0,17,10};
    res = get_max(dist3,5,2);
    dest = 3;
    cout = 17;
    CU_ASSERT_EQUAL(res->max_cost, cout);
    CU_ASSERT_EQUAL(res->max_node, dest);
    free(res);

    int dist4[5] ={5,0,2,10,7};
    res = get_max(dist4,5,1);
    dest = 3;
    cout = 10;
    CU_ASSERT_EQUAL(res->max_cost, cout);
    CU_ASSERT_EQUAL(res->max_node, dest);
    free(res);
    
    int dist5[5] ={0,4,4,14,7};
    res = get_max(dist5,5,1);
    dest = 3;
    cout = 14;
    CU_ASSERT_EQUAL(res->max_cost, cout);
    CU_ASSERT_EQUAL(res->max_node, dest);
    free(res);
}
