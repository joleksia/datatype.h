#define VECTOR_IMPLEMENTATION
#include "./../datatype.h"
#
#include <stdio.h>

int main(void) {
    /* alloc. 'vector' */
    vector_t *vector = calloc(1, sizeof(vector_t));
    if (!vector) { return (1); }

    /* create integer 'vector' */
    ds_vector_create(vector, 1, sizeof(int));

    /* insert a vew values to 'vector' */
    for (int i = 0; i < 32; i++) {
        ds_vector_push_back(vector, &i);
    }

    /* print elements of the 'vector' */
    printf("[ ");
    for (size_t i = 0; i < vector->v_cap; i++) {
        if (i < vector->v_cnt) {
            printf("%d ", *(int *) ds_vector_get(vector, i));
        }

        else {
            printf("0 ");
        }
    }
    printf("]\n");

    /* release 'vector' */
    ds_vector_delete(vector), free(vector);

    return (0);
}
