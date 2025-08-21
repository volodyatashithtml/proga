#pragma once

#include <string.h>
#include <stdlib.h>
#include <stdio.h>

void merge_sort_start(int *arr, int n);

void merge_sort(int *arr, int *tmp, int left, int right);

void merge(int *arr, int *tmp, int left, int right, int endRight);

