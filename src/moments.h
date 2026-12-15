#ifndef MOMENTS_H
#define MOMENTS_H

#include <image.h>

/*
 * Compute moments of order 0, 1 and 2 for pixels in block "block".
 * n: number of blocks per row (partition columns)
 * m: number of blocks per column (partition rows)
 * M0: number of pixels in the block
 * M1: sum of intensities/colors (size 3, index 0 used for grayscale)
 * M2: sum of squared intensities/colors (size 3)
 */
extern void give_moments(image img, int block, int n, int m,
                         int *M0, double *M1, double *M2);

#endif
