#include <stdio.h>
#include <stdlib.h>

#include "moments.h"

/*
 * Numerotation des blocs (indexation 0) :
 * les blocs sont numerotes de gauche a droite puis de haut en bas.
 * le bloc p (0-based) est a la ligne = p / n, colonne = p % n,
 * ou n est le nombre de blocs par ligne (colonnes) et m le nombre de
 * lignes de blocs.
 *
 * Voisins de p (s'ils existent) :
 *   au-dessus : p - n   (ligne > 0)
 *   en dessous : p + n  (ligne < m-1)
 *   a gauche  : p - 1   (colonne > 0)
 *   a droite  : p + 1   (colonne < n-1)
 *
 * Coordonnees du pixel haut-gauche du bloc p :
 *   largeur_bloc = L / n, hauteur_bloc = H / m
 *   (x0, y0) = (colonne * largeur_bloc, ligne * hauteur_bloc)
 * La derniere colonne/ligne absorbe le reste pour couvrir toute l'image.
 *
 * NOTE sur image_get_pixel(img, i, j) : dans ce module, le premier
 * argument est la ligne (i, 0..hauteur-1) et le second la colonne
 * (j, 0..largeur-1).
 */

void give_moments(image img, int bloc, int n, int m,
                      int *M0, double *M1, double *M2)
{
    int largeur = image_give_largeur(img);
    int hauteur = image_give_hauteur(img);
    int dimension = image_give_dim(img);
    int ligne, colonne;
    int x0, y0, x1, y1;
    int x, y, canal;
    int largeur_bloc, hauteur_bloc;

    if (n <= 0 || m <= 0 || img == NULL) {
        if (M0) *M0 = 0;
        if (M1) { M1[0] = M1[1] = M1[2] = 0.0; }
        if (M2) { M2[0] = M2[1] = M2[2] = 0.0; }
        return;
    }

    ligne = bloc / n;
    colonne = bloc % n;

    largeur_bloc = largeur / n;
    hauteur_bloc = hauteur / m;

    x0 = colonne * largeur_bloc;
    y0 = ligne * hauteur_bloc;
    /* la derniere colonne/ligne absorbe le reste */
    x1 = (colonne == n - 1) ? largeur : (colonne + 1) * largeur_bloc;
    y1 = (ligne == m - 1) ? hauteur : (ligne + 1) * hauteur_bloc;

    *M0 = 0;
    M1[0] = M1[1] = M1[2] = 0.0;
    M2[0] = M2[1] = M2[2] = 0.0;

    for (y = y0; y < y1; y++) {
        for (x = x0; x < x1; x++) {
            /* image_get_pixel attend (ligne, colonne) = (y, x) */
            int *pixel = image_get_pixel(img, y, x);
            (*M0)++;
            for (canal = 0; canal < dimension; canal++) {
                double valeur = (double)pixel[canal];
                M1[canal] += valeur;
                M2[canal] += valeur * valeur;
            }
        }
    }
    /* Pour un niveau de gris (dimension==1), M1[1],M1[2],M2[1],M2[2] restent a 0. */
}
