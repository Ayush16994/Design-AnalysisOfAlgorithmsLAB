#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int binarySearch(int arr[], int size, int target) {
    if (size <= 0) return -1;
    int low = 0, high = size - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid] == target) return mid;
        else if (arr[mid] < target) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

void fillSortedArray(int arr[], int size, int start) {
    for (int i = 0; i < size; i++) {
        arr[i] = start + i;
    }
}

void fillArrayWithDuplicates(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = i / 3;
    }
}

void bestCaseTest(int size) {
    int *arr = malloc(size * sizeof(int));
    fillSortedArray(arr, size, 0);
    int target = arr[size / 2];

    clock_t start = clock();
    binarySearch(arr, size, target);
    clock_t end = clock();

    printf("Best case with %d elements: target is in the middle.\n", size);
    printf("Time taken: %.10lf seconds\n\n", ((double)(end - start)) / CLOCKS_PER_SEC);
    free(arr);
}

void worstCaseTest(int size, int mode) {
    int *arr = malloc(size * sizeof(int));
    fillSortedArray(arr, size, 0);
    int target;

    if (mode == 0) {
        target = -9999;
        printf("Worst case with %d elements: target is not in the array.\n", size);
    } else if (mode == 1) {
        target = arr[size - 1];
        printf("Worst case with %d elements: target is at the very end.\n", size);
    } else {
        target = arr[0];
        printf("Worst case with %d elements: target is at the very start.\n", size);
    }

    clock_t start = clock();
    binarySearch(arr, size, target);
    clock_t end = clock();

    printf("Time taken: %.10lf seconds\n\n", ((double)(end - start)) / CLOCKS_PER_SEC);
    free(arr);
}

void averageCaseTest(int size) {
    int *arr = malloc(size * sizeof(int));
    fillSortedArray(arr, size, -size / 2);
    int target = arr[rand() % size];

    printf("Average case with %d elements: target is somewhere in the middle region.\n", size);

    clock_t start = clock();
    binarySearch(arr, size, target);
    clock_t end = clock();

    printf("Time taken: %.10lf seconds\n\n", ((double)(end - start)) / CLOCKS_PER_SEC);
    free(arr);
}

void edgeCaseTests() {
    int arrEmpty[1];
    printf("Edge case (empty array): result index = %d\n", binarySearch(arrEmpty, 0, 5));

    int arrOne[1] = {42};
    printf("Edge case (one element, found): result index = %d\n", binarySearch(arrOne, 1, 42));
    printf("Edge case (one element, not found): result index = %d\n", binarySearch(arrOne, 1, 99));

    int arrNeg[5] = {-10, -5, 0, 5, 10};
    printf("Edge case (negative numbers, search -5): result index = %d\n", binarySearch(arrNeg, 5, -5));

    int arrDup[10];
    fillArrayWithDuplicates(arrDup, 10);
    printf("Edge case (duplicates, search 2): result index = %d\n", binarySearch(arrDup, 10, 2));
}

int main() {
    srand(time(NULL));
    printf("Binary Search Performance Testing\n");

    printf("\n--- Edge Cases ---\n");
    edgeCaseTests();

    int sizes[5] = {10, 100, 1000, 5000, 10000};

    printf("\n--- Best Cases ---\n");
    for (int i = 0; i < 5; i++) {
        bestCaseTest(sizes[i]);
    }

    printf("\n--- Worst Cases ---\n");
    for (int i = 0; i < 5; i++) {
        worstCaseTest(sizes[i], i % 3);
    }

    printf("\n--- Average Cases ---\n");
    for (int i = 0; i < 5; i++) {
        averageCaseTest(sizes[i]);
    }

    printf("\nAll tests completed. You can now plot the results.\n");
    return 0;
}
