#ifndef MOMENTS_H
#define MOMENTS_H

#include <image.h>

/*
 * Calcule les moments d'ordre 0, 1 et 2 des pixels du bloc "bloc".
 * n : nombre de blocs par ligne (colonnes de la partition)
 * m : nombre de blocs par colonne (lignes de la partition)
 * M0 : nombre de pixels dans le bloc
 * M1 : somme des intensites/couleurs (taille 3, indice 0 utilise en gris)
 * M2 : somme des carres des intensites/couleurs (taille 3)
 */
extern void give_moments(image img, int bloc, int n, int m,
                             int *M0, double *M1, double *M2);

#endif
