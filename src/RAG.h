#ifndef RAG_H
#define RAG_H

#include <image.h>

typedef struct RAG *RAG;

extern RAG create_RAG(image img, int n, int m);
extern double RAG_give_closest_region(RAG rag, int *b1, int *b2);
extern void RAG_merge_region(RAG rag, int i, int j);
extern void RAG_normalize_parents(RAG rag);
extern void RAG_give_mean_color(RAG rag, int k, int *color);
extern int RAG_give_nb_blocks(RAG rag);
extern int RAG_give_nb_cols(RAG rag);
extern int RAG_give_nb_rows(RAG rag);
extern image RAG_give_image(RAG rag);
extern long double RAG_give_partition_error(RAG rag);
extern void RAG_free(RAG rag);

#endif
