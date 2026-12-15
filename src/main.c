#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include <image.h>

#include "RAG.h"
#include "merge.h"

static void print_usage(const char *prog)
{
    fprintf(stderr, "Usage: %s <image.ppm|pgm> <ncols> <nrows> <threshold> [output.ppm]\n", prog);
    fprintf(stderr, "  ncols     : number of blocks per line (n)\n");
    fprintf(stderr, "  nrows     : number of blocks per column (m)\n");
    fprintf(stderr, "  threshold : max fusion cost (quadratic error increase)\n");
    fprintf(stderr, "  output    : output file (default: stdout PPM/PGM stream)\n");
}

int main(int argc, char *argv[])
{
    image img;
    image out;
    RAG rag;
    int ncols, nrows;
    double threshold;
    const char *output = NULL;
    int err;
    clock_t t0, t1, t2, t3;

    if (argc < 5 || argc > 6) {
        print_usage(argv[0]);
        return 1;
    }

    ncols = atoi(argv[2]);
    nrows = atoi(argv[3]);
    threshold = atof(argv[4]);
    if (argc == 6) output = argv[5];

    if (ncols <= 0 || nrows <= 0) {
        fprintf(stderr, "ncols and nrows must be > 0\n");
        return 1;
    }

    img = FAIRE_image();
    err = image_charger(img, argv[1]);
    if (err < 0) {
        fprintf(stderr, "Failed to load image '%s' (error %d)\n", argv[1], err);
        DEFAIRE_image(img);
        return 1;
    }

    fprintf(stderr, "Image: %dx%d, dim=%d\n", image_give_largeur(img), image_give_hauteur(img), image_give_dim(img));
    fprintf(stderr, "Blocks: %d x %d = %d, threshold=%g\n", ncols, nrows, ncols * nrows, threshold);

    t0 = clock();
    rag = create_RAG(img, ncols, nrows);
    t1 = clock();

    perform_merge(rag, threshold);
    t2 = clock();

    RAG_normalize_parents(rag);
    out = create_output_image(rag);
    t3 = clock();

    fprintf(stderr, "create_RAG: %.3fs\n", (double)(t1 - t0) / (double)CLOCKS_PER_SEC);
    fprintf(stderr, "perform_merge: %.3fs\n", (double)(t2 - t1) / (double)CLOCKS_PER_SEC);
    fprintf(stderr, "output: %.3fs\n", (double)(t3 - t2) / (double)CLOCKS_PER_SEC);

    if (output != NULL) {
        image_sauvegarder(out, (char *)output);
        fprintf(stderr, "Saved: %s\n", output);
    } else {
        image_to_stream(out, stdout);
    }

    DEFAIRE_image(out);
    RAG_free(rag);
    DEFAIRE_image(img);

    return 0;
}
