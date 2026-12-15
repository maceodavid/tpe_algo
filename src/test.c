#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include <image.h>

#include "moments.h"
#include "RAG.h"
#include "merge.h"

static int tests_run = 0;
static int tests_failed = 0;

#define CHECK(cond, msg) do { \
    tests_run++; \
    if (!(cond)) { \
        fprintf(stderr, "FAIL: %s\n", msg); \
        tests_failed++; \
    } else { \
        printf("OK: %s\n", msg); \
    } \
} while(0)

#define CHECK_DOUBLE(expected, actual, eps, msg) do { \
    tests_run++; \
    if (fabs((expected) - (actual)) > (eps)) { \
        fprintf(stderr, "FAIL: %s (expected=%.6f actual=%.6f)\n", msg, (double)(expected), (double)(actual)); \
        tests_failed++; \
    } else { \
        printf("OK: %s\n", msg); \
    } \
} while(0)

static image create_grayscale_image(int width, int height, const int *pixels)
{
    image img = FAIRE_image();
    int x, y;
    image_initialize(img, 1, width, height);
    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            Point p;
            int value[3];
            COORDX(p) = x;
            COORDY(p) = y;
            image_move_to(img, &p);
            value[0] = pixels[y * width + x];
            value[1] = 0;
            value[2] = 0;
            image_ecrire_pixel(img, value);
        }
    }
    return img;
}

static void test_moments_whole_block(void)
{
    /* 2x2 image: 10,20,30,40 => M0=4, M1=100, M2=3000 */
    const int pixels[4] = {10, 20, 30, 40};
    image img = create_grayscale_image(2, 2, pixels);
    int M0 = 0;
    double M1[3] = {0, 0, 0};
    double M2[3] = {0, 0, 0};

    give_moments(img, 0, 1, 1, &M0, M1, M2);

    CHECK(M0 == 4, "moments whole block: M0");
    CHECK_DOUBLE(100.0, M1[0], 1e-6, "moments whole block: M1");
    CHECK_DOUBLE(3000.0, M2[0], 1e-6, "moments whole block: M2");

    DEFAIRE_image(img);
}

static void test_moments_four_blocks(void)
{
    /* 2x2 image split into 2x2 blocks (1 pixel per block) */
    const int pixels[4] = {10, 20, 30, 40};
    image img = create_grayscale_image(2, 2, pixels);
    int M0 = 0;
    double M1[3] = {0, 0, 0};
    double M2[3] = {0, 0, 0};

    give_moments(img, 0, 2, 2, &M0, M1, M2); /* top-left = 10 */
    CHECK(M0 == 1 && M1[0] == 10.0 && M2[0] == 100.0, "moments block 0 (1 pixel)");

    give_moments(img, 1, 2, 2, &M0, M1, M2); /* top-right = 20 */
    CHECK(M0 == 1 && M1[0] == 20.0 && M2[0] == 400.0, "moments block 1 (1 pixel)");

    give_moments(img, 2, 2, 2, &M0, M1, M2); /* bottom-left = 30 */
    CHECK(M0 == 1 && M1[0] == 30.0 && M2[0] == 900.0, "moments block 2 (1 pixel)");

    give_moments(img, 3, 2, 2, &M0, M1, M2); /* bottom-right = 40 */
    CHECK(M0 == 1 && M1[0] == 40.0 && M2[0] == 1600.0, "moments block 3 (1 pixel)");

    DEFAIRE_image(img);
}

static void test_create_rag(void)
{
    /* 2x2 blocks => 4 blocks, initial neighbors: 0->{1,2}, 1->{3}, 2->{3}, 3->{} */
    const int pixels[4] = {10, 20, 30, 40};
    image img = create_grayscale_image(2, 2, pixels);
    RAG rag = create_RAG(img, 2, 2);
    int found;

    CHECK(RAG_give_nb_blocks(rag) == 4, "create_RAG: block count");
    CHECK(RAG_give_nb_cols(rag) == 2, "create_RAG: column count");
    CHECK(RAG_give_nb_rows(rag) == 2, "create_RAG: row count");

    {
        int color[3];
        RAG_give_mean_color(rag, 0, color);
        CHECK(color[0] == 10, "create_RAG: mean color block 0");
        RAG_give_mean_color(rag, 3, color);
        CHECK(color[0] == 40, "create_RAG: mean color block 3");
    }

    {
        int b1 = -1, b2 = -1;
        double cost = RAG_give_closest_region(rag, &b1, &b2);
        found = (b1 >= 0 && b2 >= 0);
        CHECK(found, "create_RAG: adjacent regions found");
        CHECK(cost >= 0.0, "create_RAG: non-negative cost");
    }

    RAG_free(rag);
    DEFAIRE_image(img);
}

static void test_merge_and_mean(void)
{
    /*
     * 2 side-by-side blocks (2x1 blocks on a 2x1 image) with values 10 and 30.
     * After merge, the mean must be 20.
     */
    const int pixels[2] = {10, 30};
    image img = create_grayscale_image(2, 1, pixels);
    RAG rag = create_RAG(img, 2, 1);
    int b1 = -1, b2 = -1;
    double cost;
    int color[3];

    cost = RAG_give_closest_region(rag, &b1, &b2);
    CHECK(b1 == 0 && b2 == 1, "merge: closest pair (0,1)");
    /* cost = (1*1)/(1+1) * (10-30)^2 = 0.5 * 400 = 200 */
    CHECK_DOUBLE(200.0, cost, 1e-6, "merge: expected Ward cost");

    RAG_merge_region(rag, b1, b2);
    RAG_normalize_parents(rag);
    RAG_give_mean_color(rag, 0, color);
    CHECK(color[0] == 20, "merge: mean color after merge");
    RAG_give_mean_color(rag, 1, color);
    CHECK(color[0] == 20, "merge: merged block points to same mean");

    RAG_free(rag);
    DEFAIRE_image(img);
}

static void test_perform_merge_threshold(void)
{
    /*
     * 2x1 blocks, values 10 and 30, cost=200.
     * threshold 100 => no merge. threshold 300 => merge.
     */
    const int pixels_a[2] = {10, 30};
    image img_a = create_grayscale_image(2, 1, pixels_a);
    RAG rag_a = create_RAG(img_a, 2, 1);
    int color[3];

    perform_merge(rag_a, 100.0);
    RAG_normalize_parents(rag_a);
    RAG_give_mean_color(rag_a, 0, color);
    CHECK(color[0] == 10, "threshold low: block 0 not merged");
    RAG_give_mean_color(rag_a, 1, color);
    CHECK(color[0] == 30, "threshold low: block 1 not merged");
    RAG_free(rag_a);
    DEFAIRE_image(img_a);

    {
        const int pixels_b[2] = {10, 30};
        image img_b = create_grayscale_image(2, 1, pixels_b);
        RAG rag_b = create_RAG(img_b, 2, 1);
        perform_merge(rag_b, 300.0);
        RAG_normalize_parents(rag_b);
        RAG_give_mean_color(rag_b, 0, color);
        CHECK(color[0] == 20, "threshold high: blocks merged (mean)");
        RAG_free(rag_b);
        DEFAIRE_image(img_b);
    }
}

int main(void)
{
    printf("Running unit tests...\n");

    test_moments_whole_block();
    test_moments_four_blocks();
    test_create_rag();
    test_merge_and_mean();
    test_perform_merge_threshold();

    printf("\nTests run: %d\n", tests_run);
    printf("Tests failed: %d\n", tests_failed);

    if (tests_failed != 0) {
        return 1;
    }
    printf("All tests passed.\n");
    return 0;
}
