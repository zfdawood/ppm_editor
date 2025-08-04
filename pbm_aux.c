/* THIS CODE WAS MY OWN WORK, IT WAS WRITTEN WITHOUT CONSULTING ANY
SOURCES OUTSIDE OF THOSE APPROVED BY THE INSTRUCTOR. Zachariah Dawood */
#include "pbm.h"
#include <stdlib.h>

PPMImage * new_ppmimage( unsigned int w, unsigned int h, unsigned int m )
{
    // all three of these new_p*mimage functions follow a fairly typical constructor pattern
    // the memory is allocated in the heap and then the relevant 
    // fields are assigned based on the input
    PPMImage* ppmimage = (PPMImage*) malloc(sizeof(PPMImage));
    ppmimage -> height = h;
    ppmimage -> width = w;
    ppmimage -> max = m;
    // pixmap[0] corresponds to the red matrix, pixmap[1] corresponds to the green one
    // and pixmap[2] corresponds to the blue one. This becomes relevant when isolating channels
    // other than than, this just allocates the array of pointers that point to arrays of pointers
    // (that represent rows), which themselves point to arrays of integers where the actual values are
    // stored
    for(int i = 0; i < 3; i++){
        ppmimage -> pixmap[i] = (unsigned int**) malloc(h * sizeof(unsigned int*));
        for(int j = 0; j < h; j++){
            ppmimage -> pixmap[i][j] = (unsigned int*) malloc(w * sizeof(unsigned int));
        }
    }
    return ppmimage;
}

PBMImage * new_pbmimage( unsigned int w, unsigned int h )
{
    PBMImage* pbmimage = (PBMImage*) malloc(sizeof(PBMImage));
    pbmimage -> height = h;
    pbmimage -> width = w;
    pbmimage -> pixmap = (unsigned int**) malloc(h * sizeof(unsigned int*));
    // most of this is similar to the pbmimage function but there is only one
    // pointer that points to an array pointing to a representation of rows
    for(int i = 0; i < h; i++){
        pbmimage -> pixmap[i] = (unsigned int*) malloc(w * sizeof(unsigned int));
    }
    return pbmimage;
}

PGMImage * new_pgmimage( unsigned int w, unsigned int h, unsigned int m )
{
    // the only difference between this function and the one above it is the
    // inclusion of the max field.
    PGMImage* pgmimage = (PGMImage*) malloc(sizeof(PGMImage));
    pgmimage -> height = h;
    pgmimage -> width = w;
    pgmimage -> max = m;
    pgmimage -> pixmap = (unsigned int**) malloc(h * sizeof(unsigned int*));
    for(int i = 0; i < h; i++){
        pgmimage -> pixmap[i] = (unsigned int*) malloc(w * sizeof(unsigned int));
    }
    return pgmimage;
}

void del_ppmimage( PPMImage * p )
{
    // frees the struct starting with the most interior pointers (those that point to rows)
    // then frees the pointers that point to the list of rows, then frees the struct itself.
    for(int i = 0; i < 3; i++){
        for(int j = 0; j < p -> height; j++){
            free(p -> pixmap[i][j]);
        }
        free(p -> pixmap[i]);
    }
    free(p);
}

void del_pgmimage( PGMImage * p )
{
    // like above except it only has to free one pointer that points to an array of pointers
    for(int i = 0; i < p -> height; i++){
        free(p -> pixmap[i]);
    }
    free(p -> pixmap);
    free(p);
}

void del_pbmimage( PBMImage * p )
{
    // ibid
    for(int i = 0; i < p -> height; i++){
        free(p -> pixmap[i]);
    }
    free(p -> pixmap);
    free(p);
}