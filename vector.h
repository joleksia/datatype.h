#if defined (__cplusplus)
# pragma once
#endif
#
#if !defined (_vector_h_)
# define _vector_h_ 1
#
# /* Define platform macros */
# if defined (__linux__) || \
     defined (__gnu_linux__)
#  define VECTOR_PLATFORM "linux"
#  define VECTOR_PLATFORM_LINUX 1
#
# elif defined (__APPLE__) || \
       defined (__MACH__)
#  define VECTOR_PLATFORM "apple"
#  define VECTOR_PLATFORM_APPLE 1
#
# elif defined (_WIN16)      || \
       defined (_WIN32)      || \
       defined (_WIN64)      || \
       defined (__MINGW32__) || \
       defined (__MINGW64__) || \
       defined (__CYGWIN__)  || \
       defined (__MSYS__)
#  define VECTOR_PLATFORM "windows"
#  define VECTOR_PLATFORM_WINDOWS 1
#
# elif defined (__bsdi__)       || \
       defined (__FreeBSD__)    || \
       defined (__NetBSD__)     || \
       defined (__DragonFly__)  || \
       defined (__MidnightBSD__)
#  define VECTOR_PLATFORM "bsd"
#  define VECTOR_PLATFORM_BSD 1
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

typedef struct vector_s vector_t;

struct vector_s {

    /* 'v_cnt' : vector's aray count */
    size_t v_cnt;
    
    /* 'v_cnt' : vector's array capacity */
    size_t v_cap;
    
    /* 'v_cnt' : vector's type size (in bytes) */
    size_t v_tsz;
    
    /* 'v_dat' : vector's data array */
    void *v_dat;

};

/* ctor */

extern int dt_vector_create(vector_t *, size_t, size_t);

/* dtor */

extern int dt_vector_delete(vector_t *);

/* insertion */

extern int dt_vector_push_front(vector_t *, void *);

extern int dt_vector_push_back(vector_t *, void *);

extern int dt_vector_insert(vector_t *, size_t, void *);

extern int dt_vector_assign(vector_t *, size_t, void *);

/* extraction */

extern int dt_vector_pop_front(vector_t *);

extern int dt_vector_pop_back(vector_t *);

extern int dt_vector_erase(vector_t *, size_t);

extern int dt_vector_clear(vector_t *);

/* access */

extern void *dt_vector_get(vector_t *, size_t);

extern void *dt_vector_front(vector_t *);

extern void *dt_vector_back(vector_t *);

extern const void *dt_vector_get_const(vector_t *, size_t);

# if defined (__cplusplus)

}

# endif /* __cplusplus */
#
#endif /* _vector_h_ */

#if defined (DATATYPE_IMPLEMENTATION) ||\
    defined (VECTOR_IMPLEMENTATION)
# if !defined (_vector_impl_h_)
#  define _vector_impl_h_ 1
#
#  /* Standard C library */
#  include <stdlib.h>
#  include <string.h>
#
#  /* 'vector.h' macros */
#  if !defined (DS_VECTOR_DEFAULT_CAPACITY)
#   define DS_VECTOR_DEFAULT_CAPACITY 1
#  endif
#
#  if defined (__cplusplus)

extern "C" {

#  endif /* __cplusplus */

/* static API */

static void *__dt_vector_offset(vector_t *, size_t);

/* public API */

/* ctor */

extern int dt_vector_create(vector_t *self, size_t v_cap, size_t v_tsz) {
    /* null-check */
    if (!self) { return (0); }

    /* size-check */
    if (!v_tsz) { return (0); }
    if (!v_cap) {
        return (0);
    }

    /* alloc. 'v_dat' */
    void *v_dat = malloc(v_cap * v_tsz);
    if (!v_dat) { return (0); }

    /* setup 'self' */
    *self = (vector_t) {
        .v_cnt = 0,
        .v_cap = v_cap,
        .v_tsz = v_tsz,
        .v_dat = v_dat,
    };

    /* success */
    return (1);
}

/* dtor */

extern int dt_vector_delete(vector_t *self) {
    /* null-check */
    if (!self) { return (0); }

    /* release 'v_dat' */
    void *v_dat = self->v_dat;
    if (v_dat) {
        free(v_dat);
    }

    /* clear 'self' */
    memset(self, 0, sizeof(*self));

    /* success */
    return (1);
}

/* insertion */

extern int dt_vector_push_front(vector_t *self, void *item) {
    /* null-check */
    if (!self) { return (0); }

    /* self-check */
    if (!self->v_dat) { return (0); }
    if (!self->v_cap) { return (0); }
    if (!self->v_tsz) { return (0); }

    /* size-check */
    while (self->v_cnt >= self->v_cap) {
        size_t v_cap = self->v_cap * 2,
               v_tsz = self->v_tsz;

        /* realloc. 'v_dat' */
        void *v_dat = malloc(v_cap * v_tsz);
        if (!v_dat) { return (0); }

        /* copy old 'v_dat' to new 'v_dat' */
        memmove(v_dat, self->v_dat, self->v_cap * self->v_tsz);

        /* release and reassign 'v_dat' */
        free(self->v_dat), self->v_dat = v_dat,
                           self->v_cap = v_cap;
    }

    /* insert 'item' at 'self's first-index */
    dt_vector_insert(self, 0, item);

    /* success */
    return (1);
}


extern int dt_vector_push_back(vector_t *self, void *item) {
    /* null-check */
    if (!self) { return (0); }

    /* self-check */
    if (!self->v_dat) { return (0); }
    if (!self->v_cap) { return (0); }
    if (!self->v_tsz) { return (0); }

    /* size-check */
    while (self->v_cnt >= self->v_cap) {
        size_t v_cap = self->v_cap * 2,
               v_tsz = self->v_tsz;

        /* realloc. 'v_dat' */
        void *v_dat = malloc(v_cap * v_tsz);
        if (!v_dat) { return (0); }

        /* copy old 'v_dat' to new 'v_dat' */
        memmove(v_dat, self->v_dat, self->v_cap * self->v_tsz);

        /* release and reassign 'v_dat' */
        free(self->v_dat), self->v_dat = v_dat,
                           self->v_cap = v_cap;
    }

    /* insert 'item' at 'self's last-index */
    dt_vector_insert(self, self->v_cnt, item);

    /* success */
    return (1);
}


extern int dt_vector_insert(vector_t *self, size_t index, void *item) {
    /* null-check */
    if (!self) { return (0); }

    /* self-check */
    if (!self->v_dat) { return (0); }
    if (!self->v_cap) { return (0); }
    if (!self->v_tsz) { return (0); }

    /* size-check */
    while (self->v_cnt >= self->v_cap) {
        size_t v_cap = self->v_cap * 2,
               v_tsz = self->v_tsz;

        /* realloc. 'v_dat' */
        void *v_dat = malloc(v_cap * v_tsz);
        if (!v_dat) { return (0); }

        /* copy old 'v_dat' to new 'v_dat' */
        memmove(v_dat, self->v_dat, self->v_cap * self->v_tsz);

        /* release and reassign 'v_dat' */
        free(self->v_dat), self->v_dat = v_dat,
                           self->v_cap = v_cap;
    }

    /* get pointer to 'self[index]' */
    void *ptr0 = __dt_vector_offset(self, index),
         *ptr1 = __dt_vector_offset(self, self->v_cap);
    if (ptr0 >= ptr1) {
        return (0);
    }

    /* 'memmove' 'item' to 'ptr' */
    memmove(ptr0, item, self->v_tsz);

    /* inc. 'v_cnt' */
    self->v_cnt++;

    /* success */
    return (1);
}


extern int dt_vector_assign(vector_t *self, size_t index, void *item) {
    /* null-check */
    if (!self) { return (0); }

    /* get pointer to 'self[index]' */
    void *ptr0 = __dt_vector_offset(self, index),
         *ptr1 = __dt_vector_offset(self, self->v_cap);
    if (ptr0 >= ptr1) {
        return (0);
    }

    /* 'memmove' 'item' to 'ptr' */
    memmove(ptr0, item, self->v_tsz);

    /* success */
    return (1);
}

/* extraction */

extern int dt_vector_pop_front(vector_t *self) { return (dt_vector_erase(self, 0)); }

extern int dt_vector_pop_back(vector_t *self) { return (dt_vector_erase(self, self->v_cnt)); }

extern int dt_vector_erase(vector_t *self, size_t index) {
    /* null-check */
    if (!self) { return (0); }

    /* get pointers at 'self[index]' and 'self[idnex + 1]' */
    void *ptr0 = __dt_vector_offset(self, index),
         *ptr1 = __dt_vector_offset(self, index + 1),
         *ptr2 = __dt_vector_offset(self, self->v_cap);

    /* case : success */
    if (ptr0 < ptr2) {
        /* case : 'ptr0' is the last element of 'v_dat' */
        if (ptr1 == ptr2) {
            memset(ptr0, 0, self->v_tsz);
        }

        /* case : 'ptr0' is not the last element of 'v_dat' */
        else {
            memmove(ptr0, ptr1, (self->v_cnt - index) * self->v_tsz);
        }

        /* dec. 'v_cnt' */
        self->v_cnt--;
    }

    /* case : failure */
    else { return (0); }

    /* success */
    return (1);
}


extern int dt_vector_clear(vector_t *self) {
    /* null-check */
    if (!self) { return (0); }

    /* iterate on 'v_dat' */
    for (size_t i = 0; i < self->v_cnt; i++) {
        dt_vector_erase(self, i);
    }

    /* success */
    return (1);
}

/* access */

extern void *dt_vector_get(vector_t *self, size_t index) { return (__dt_vector_offset(self, index)); }

extern void *dt_vector_front(vector_t *self) { return (__dt_vector_offset(self, 0)); }

extern void *dt_vector_back(vector_t *self) { return (__dt_vector_offset(self, self->v_cnt)); }

extern const void *dt_vector_get_const(vector_t *self, size_t index) { return ((const void *) __dt_vector_offset(self, index)); }

/* static API */

static void *__dt_vector_offset(vector_t *self, size_t index) {
    /* null-check */
    if (!self) { return (0); }

    /* success */
    return (self->v_dat + (index * self->v_tsz));
}

#  if defined (__cplusplus)

}

#  endif /* __cplusplus */
#
# endif /* _vector_impl_h_ */
#endif /* VECTOR_IMPLEMENTATION */

