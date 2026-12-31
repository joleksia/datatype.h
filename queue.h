#if defined (__cplusplus)
# pragma once
#endif
#
#if !defined (_queue_h_)
# define _queue_h_ 1
#
# /* Define platform macros */
# if defined (__linux__) || \
     defined (__gnu_linux__)
#  define QUEUE_PLATFORM "linux"
#  define QUEUE_PLATFORM_LINUX 1
#
# elif defined (__APPLE__) || \
       defined (__MACH__)
#  define QUEUE_PLATFORM "apple"
#  define QUEUE_PLATFORM_APPLE 1
#
# elif defined (_WIN16)      || \
       defined (_WIN32)      || \
       defined (_WIN64)      || \
       defined (__MINGW32__) || \
       defined (__MINGW64__) || \
       defined (__CYGWIN__)  || \
       defined (__MSYS__)
#  define QUEUE_PLATFORM "windows"
#  define QUEUE_PLATFORM_WINDOWS 1
#
# elif defined (__bsdi__)       || \
       defined (__FreeBSD__)    || \
       defined (__NetBSD__)     || \
       defined (__DragonFly__)  || \
       defined (__MidnightBSD__)
#  define QUEUE_PLATFORM "bsd"
#  define QUEUE_PLATFORM_BSD 1
#
# else
#  error /* No valid platform found */
# endif
#
# /* Standard C library */
# include <stdint.h>
# include <stddef.h>
#
# if defined (__cplusplus)

extern "C" {

# endif /* __cplusplus */

typedef struct queue_s queue_t;

struct queue_s {
    
    /* 'q_cnt' : queue's data count */
    size_t q_cnt;

    /* 'q_tsz' : queue's type size (in bytes) */
    size_t q_tsz;

    /* 'q_top' : head of the queue
     * 'q_bot' : tail of the queue
     * */
    void *q_top,
         *q_bot;

};

/* ctor */

extern int dt_queue_create(queue_t *, size_t);

/* dtor */

extern int dt_queue_delete(queue_t *);

/* insertion */

extern int dt_queue_push(queue_t *, void *);

/* extraction */

extern int dt_queue_pop(queue_t *);

/* access */

extern void *dt_queue_head(queue_t *);

extern void *dt_queue_tail(queue_t *);

# if defined (__cplusplus)

}

# endif /* __cplusplus */
#
#endif /* _queue_h_ */

#if defined (DATATYPE_IMPLEMENTATION) ||\
    defined (QUEUE_IMPLEMENTATION)
# if !defined (_queue_impl_h_)
#  define _queue_impl_h_ 1
#
#  /* Standard C library */
#  include <stdlib.h>
#  include <string.h>
#
#  /* 'queue.h' macros */
#  if !defined (DS_QUEUE_DEFAULT_CAPACITY)
#   define DS_QUEUE_DEFAULT_CAPACITY 1
#  endif
#
#  if defined (__cplusplus)

extern "C" {

#  endif /* __cplusplus */

typedef struct q_node_s q_node_t;

struct q_node_s {

    /* 'qn_data' : data held by the node */
    void *qn_dat;

    /* 'qn_nxt' : ref. to the next node
     * 'qn_prv' : ref. to the previous node
     * */
    q_node_t *qn_nxt,
             *qn_prv;
};


/* ctor */

extern int dt_queue_create(queue_t *self, size_t q_tsz) {
    /* null-check */
    if (!self) { return (0); }

    /* size-check */
    if (!q_tsz) { return (0); }

    /* setup 'self' */
    *self = (queue_t) {
        .q_cnt = 0,
        .q_tsz = q_tsz,
        .q_top = 0,
        .q_bot = 0
    };

    /* success */
    return (1);
}

/* dtor */

extern int dt_queue_delete(queue_t *self) {
    /* null-check */
    if (!self) { return (0); }

    /* pop every node from 'self' */
    while (self->q_cnt) { dt_queue_pop(self); }

    /* clear 'self' */
    memset(self, 0, sizeof(*self));

    /* success */
    return (0);
}

/* insertion */

extern int dt_queue_push(queue_t *self, void *data) {
    /* null-check */
    if (!self) { return (0); }

    /* alloc. 'node' */
    q_node_t *node = (q_node_t *) calloc(1, sizeof(q_node_t));
    if (node) {
        /* alloc. 'qn_dat' */
        void *qn_dat = (void *) calloc(1, self->q_tsz);
        if (!qn_dat) {
            free(node);
            return (0);
        }

        /* setup 'node' */
        node->qn_dat = memmove(qn_dat, data, self->q_tsz);
    }

    /* push 'node' to 'self' */
    q_node_t **head = (q_node_t **) &self->q_top,
             **tail = (q_node_t **) &self->q_bot;
    switch (self->q_cnt) {
        case (0): {
            self->q_cnt = 1;
            (*head) = node;
            (*tail) = node;
        } break;

        default: {
            self->q_cnt++;
            (*tail)->qn_nxt = node;
            (*tail) = node;
        } break;
    }

    /* success */
    return (1);
}

/* extraction */

extern int dt_queue_pop(queue_t *self) {
    /* null-check */
    if (!self) { return (0); }
    
    /* pop 'node' to 'self' */
    q_node_t *node = (q_node_t *) self->q_top;
    switch (self->q_cnt) {
        case (0): return (0);
        case (1): {
            self->q_cnt = 0;
            self->q_top = 0;
            self->q_bot = 0;
        } break;

        default: {
            self->q_cnt--;
            self->q_top = node->qn_nxt;
        } break;
    }

    /* release 'node' */
    if (node) {
        /* release 'data' */
        void *data = node->qn_dat;
        if (data) {
            free(data);
        }
        free(node);
    }

    /* success */
    return (1);
}

/* access */

extern void *dt_queue_head(queue_t *self) {
    /* null-check */
    if (!self) { return (0); }

    /* get 'head' */
    q_node_t *head = (q_node_t *) self->q_top;
    if (!head) { return (0); }

    /* return 'head' */
    return (head->qn_dat);
}

extern void *dt_queue_tail(queue_t *self) {
    /* null-check */
    if (!self) { return (0); }

    /* get 'tail' */
    q_node_t *tail = (q_node_t *) self->q_bot;
    if (!tail) { return (0); }

    /* return 'tail' */
    return (tail->qn_dat);

}

#  if defined (__cplusplus)

}

#  endif /* __cplusplus */
#
# endif /* _queue_impl_h_ */
#endif /* QUEUE_IMPLEMENTATION */

