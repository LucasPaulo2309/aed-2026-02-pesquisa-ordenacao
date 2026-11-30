#ifndef ORDENACAO_H
#define ORDENACAO_H

/* Interface do modulo de ordenacao (TAD / biblioteca de funcoes) */
void bubble_sort(int v[], int n);
void insertion_sort(int v[], int n);
void selection_sort(int v[], int n);
void merge_sort(int v[], int n);
void quick_sort_ingenuo(int v[], int n);
void quick_sort_m3(int v[], int n);
void counting_sort(int v[], int n, int k);

#endif
