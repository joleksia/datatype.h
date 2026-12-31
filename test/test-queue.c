#define DATATYPE_IMPLEMENTATION
#include "./../datatype.h"
#
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    /* alloc. 'queue' */
    queue_t *queue = calloc(1, sizeof(queue_t));
    if (!queue) { return (1); }

    /* create integer 'queue' */
    dt_queue_create(queue, sizeof(int));

    /* push new values to 'queue' */
    for (int i = 0; i < 32; i++) {
        dt_queue_push(queue, &i);
        printf("datatype.h: pushed %d to the queue\n", i);
    }

    /* pop few values from 'queue' */
    for (int i = 0; i < 16; i++) {
        /* read and pop the 'head' value of the 'queue' */
        int value = *(int *) dt_queue_head(queue);
        dt_queue_pop(queue);

        printf("datatype.h: popped %d from the queue\n", value);
    }


    /* release 'queue' */
    dt_queue_delete(queue), free(queue);
    return (0);
}
