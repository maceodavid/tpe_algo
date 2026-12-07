#ifndef RAG_H
#define RAG_H

#include <image.h>

typedef struct RAG *RAG;

struct moments {
    int M0;
    double M1[3];
    double M2[3];
};

typedef struct cellule *cellule;
typedef struct moments *moments;

struct cellule {
    int bloc;
    cellule suivant;
};

struct RAG {
    int nb_blocs;    /* nombre de blocs (n*m) */
    int nb_lignes;   /* m */
    int nb_colonnes; /* n */
    image img;
    long double erreur_partition; /* erreur quadratique cumulee de la partition */
    moments m;        /* tableau de taille nb_blocs */
    int *pere;        /* tableau de taille nb_blocs */
    cellule *voisins; /* tableau de taille nb_blocs */
};

extern RAG creer_RAG(image img, int n, int m);
extern double RAG_donner_regions_proches(RAG rag, int *b1, int *b2);
extern void RAG_fusionner_regions(RAG rag, int i, int j);
extern void RAG_normaliser_parents(RAG rag);
extern void RAG_donner_couleur_moyenne(RAG rag, int k, int *couleur);
extern int RAG_donner_nb_blocs(RAG rag);
extern int RAG_donner_nb_colonnes(RAG rag);
extern int RAG_donner_nb_lignes(RAG rag);
extern image RAG_donner_image(RAG rag);
extern long double RAG_donner_erreur_partition(RAG rag);
extern void RAG_liberer(RAG rag);

#endif
