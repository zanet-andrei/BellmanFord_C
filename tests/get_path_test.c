#include <CUnit/CUnit.h>
#include <CUnit/Basic.h>


//Creation d'un tableau de précédence
void create_tableau_precedence(int* tab){
    for (size_t i = 0; i < 10; i++) {
        tab[i] = 10-i;
  }
}

void test_get_path_simple(void){
    int reponse[10] = {1,2,3,4,5,6,7,8,9,10};
    int buffer[10] = {3,2,1,0};
    struct get_path_struct* res = get_path(0,3,reponse,10);
    for (size_t i = 0; i < 4; i++)
    {
        CU_ASSERT_EQUAL(buffer[i],res->buffer[i]);
    }
}
