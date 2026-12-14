#include "my_qsort.h"

/*
  Quicksort эрэмбэлэх аргын цааш хуваагдах ёсгүй хэмжээ
*/
#ifndef CUTOFF
#define CUTOFF 10
#endif

static int init_seed = 0;

/*
  Хоёр утгыг хооронд солих функц
*/
static void swap(int *a, int *b)
{
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

/*
  Оруулан эрэмбэлэх функц
*/
static void insertion_sort(int a[], int lo, int hi)
{
    for (int i = lo + 1; i <= hi; i++) {
        int key = a[i];
        int j = i - 1;

        while (j >= lo && a[j] > key) {
            a[j + 1] = a[j];
            j--;
        }

        a[j + 1] = key;
    }
}

/*
  Санамсаргүйгээр холих функц
*/
static void random_shuffle(int a[], int lo, int hi)
{
    if (lo >= hi)
        return;

    if (init_seed == 0) {
        srand(time(NULL));
        init_seed = 1;
    }

    for (int i = hi; i > lo; i--) {
        int j = lo + rand() % (i - lo + 1);
        swap(&a[i], &a[j]);
    }
}

/*
  1-pivot хурдан эрэмбэлэх функц
*/
static void _single_pivot_qsort(int a[], int lo, int hi)
{
    if (hi <= lo)
        return;

    if (hi - lo + 1 <= CUTOFF) {
        insertion_sort(a, lo, hi);
        return;
    }

    int pivot = a[lo];

    int lt = lo;
    int i = lo + 1;
    int gt = hi;

    while (i <= gt) {
        if (a[i] < pivot) {
            swap(&a[lt], &a[i]);
            lt++;
            i++;
        }
        else if (a[i] > pivot) {
            swap(&a[i], &a[gt]);
            gt--;
        }
        else {
            i++;
        }
    }

    _single_pivot_qsort(a, lo, lt - 1);
    _single_pivot_qsort(a, gt + 1, hi);
}

/*
  Dual-pivot хурдан эрэмбэлэх функц
*/
static void _dual_pivot_qsort(int a[], int lo, int hi)
{
    if (hi <= lo)
        return;

    if (hi - lo + 1 <= CUTOFF) {
        insertion_sort(a, lo, hi);
        return;
    }

    if (a[lo] > a[hi])
        swap(&a[lo], &a[hi]);

    int pivot1 = a[lo];
    int pivot2 = a[hi];

    int lt = lo + 1;
    int gt = hi - 1;
    int i = lt;

    while (i <= gt) {

        if (a[i] < pivot1) {
            swap(&a[i], &a[lt]);
            lt++;
        }
        else if (a[i] > pivot2) {
            while (i < gt && a[gt] > pivot2)
                gt--;

            swap(&a[i], &a[gt]);
            gt--;

            if (a[i] < pivot1) {
                swap(&a[i], &a[lt]);
                lt++;
            }
        }

        i++;
    }

    lt--;
    gt++;

    swap(&a[lo], &a[lt]);
    swap(&a[hi], &a[gt]);

    _dual_pivot_qsort(a, lo, lt - 1);
    _dual_pivot_qsort(a, lt + 1, gt - 1);
    _dual_pivot_qsort(a, gt + 1, hi);
}

/*
  Single-pivot wrapper
*/
void single_pivot_qsort(int a[], int lo, int hi)
{
    random_shuffle(a, lo, hi);
    _single_pivot_qsort(a, lo, hi);
}

/*
  Dual-pivot wrapper
*/
void dual_pivot_qsort(int a[], int lo, int hi)
{
    random_shuffle(a, lo, hi);
    _dual_pivot_qsort(a, lo, hi);
}