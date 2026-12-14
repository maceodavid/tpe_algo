#include <stdio.h>
#include <stdlib.h>

#include "moments.h"

/*
 * Block numbering (0-based):
 * blocks are numbered left-to-right, top-to-bottom.
 * block p (0-based) is at row = p / n, col = p % n,
 * where n is the number of blocks per row (columns) and m the number of
 * block rows.
 *
 * Neighbors of p (when they exist):
 *   above: p - n   (row > 0)
 *   below: p + n   (row < m-1)
 *   left:  p - 1   (col > 0)
 *   right: p + 1   (col < n-1)
 *
 * Top-left pixel coordinates of block p:
 *   block_width  = L / n, block_height = H / m
 *   (x0, y0) = (col * block_width, row * block_height)
 * The last column/row absorbs the remainder so the whole image is covered.
 *
 * NOTE on image_get_pixel(img, i, j): in this module the first argument
 * is the row (i, 0..height-1) and the second the column (j, 0..width-1).
 */

void give_moments(image img, int block, int n, int m,
                  int *M0, double *M1, double *M2)
{
    int width = image_give_largeur(img);
    int height = image_give_hauteur(img);
    int dim = image_give_dim(img);
    int row, col;
    int x0, y0, x1, y1;
    int x, y, c;
    int block_width, block_height;

    if (n <= 0 || m <= 0 || img == NULL) {
        if (M0) *M0 = 0;
        if (M1) { M1[0] = M1[1] = M1[2] = 0.0; }
        if (M2) { M2[0] = M2[1] = M2[2] = 0.0; }
        return;
    }

    row = block / n;
    col = block % n;

    block_width = width / n;
    block_height = height / m;

    x0 = col * block_width;
    y0 = row * block_height;
    /* last column/row absorbs the remainder */
    x1 = (col == n - 1) ? width : (col + 1) * block_width;
    y1 = (row == m - 1) ? height : (row + 1) * block_height;

    *M0 = 0;
    M1[0] = M1[1] = M1[2] = 0.0;
    M2[0] = M2[1] = M2[2] = 0.0;

    for (y = y0; y < y1; y++) {
        for (x = x0; x < x1; x++) {
            /* image_get_pixel expects (row, col) = (y, x) */
            int *pixel = image_get_pixel(img, y, x);
            (*M0)++;
            for (c = 0; c < dim; c++) {
                double value = (double)pixel[c];
                M1[c] += value;
                M2[c] += value * value;
            }
        }
    }
    /* For grayscale (dim==1), M1[1],M1[2],M2[1],M2[2] remain 0. */
}
