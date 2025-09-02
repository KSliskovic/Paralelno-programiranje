#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Deklaracije funkcija prije main-a
int getMax(int arr[], int n);
void countingSort(int arr[], int n, int exp);
void myRadixSort(int arr[], int n);
void generateRandomArray(int arr[], int n, int maxVal);
void printPartialArray(int arr[], int n, int count);

// Definicije funkcija
int getMax(int arr[], int n) {
    int max = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > max)
            max = arr[i];
    }
    return max;
}

void countingSort(int arr[], int n, int exp) {
    int *output = (int *)malloc(n * sizeof(int));
    int count[10] = {0};

    for (int i = 0; i < n; i++)
        count[(arr[i] / exp) % 10]++;

    for (int i = 1; i < 10; i++)
        count[i] += count[i - 1];

    for (int i = n - 1; i >= 0; i--) {
        output[count[(arr[i] / exp) % 10] - 1] = arr[i];
        count[(arr[i] / exp) % 10]--;
    }

    for (int i = 0; i < n; i++)
        arr[i] = output[i];

    free(output);
}

void myRadixSort(int arr[], int n) {
    int m = getMax(arr, n);

    for (int exp = 1; m / exp > 0; exp *= 10)
        countingSort(arr, n, exp);
}

void generateRandomArray(int arr[], int n, int maxVal) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % maxVal;
    }
}

void printPartialArray(int arr[], int n, int count) {
    for (int i = 0; i < count; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    const int n = 100000;
    int *arr1 = (int *)malloc(n * sizeof(int));
    int *arr2 = (int *)malloc(n * sizeof(int));
    int *arr3 = (int *)malloc(n * sizeof(int));

    srand(time(NULL));

    generateRandomArray(arr1, n, 100000);
    generateRandomArray(arr2, n, 1000000);
    generateRandomArray(arr3, n, 10000000);

    printf("Sortiranje niza do 100000...\n");
    myRadixSort(arr1, n);
    printf("Prvih 20 elemenata sortiranog niza:\n");
    printPartialArray(arr1, n, 20);

    printf("Sortiranje niza do 1000000...\n");
    myRadixSort(arr2, n);
    printf("Prvih 20 elemenata sortiranog niza:\n");
    printPartialArray(arr2, n, 20);

    printf("Sortiranje niza do 10000000...\n");
    myRadixSort(arr3, n);
    printf("Prvih 20 elemenata sortiranog niza:\n");
    printPartialArray(arr3, n, 20);

    free(arr1);
    free(arr2);
    free(arr3);

    return 0;
}
