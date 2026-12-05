#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define INPUT_FILENAME "C:/Users/glimp/Desktop/data.csv"
#define BACKUP_FILENAME "backup_numbers.csv"
#define SORTED_FILENAME "sorted_with_radix.csv"
#define STATS_FILENAME "statistics_radix.txt"

long long radixComparisons = 0;
long long radixCopies = 0;

// Βοηθητική συνάρτηση: Counting Sort για ψηφία LSD Radix Sort.
void countingSortForRadix(int arr[], int n, int exp) {
    int *output = (int *)malloc(n * sizeof(int));
    if (!output) {
        fprintf(stderr, "Error: Memory allocation failed for radix output.\n");
        exit(EXIT_FAILURE);
    }
    int count[10] = {0};
    for (int i = 0; i < n; i++) {
        int digit = (arr[i] / exp) % 10;
        count[digit]++;
    }
    for (int i = 1; i < 10; i++)
        count[i] += count[i - 1];
    for (int i = n - 1; i >= 0; i--) {
        int digit = (arr[i] / exp) % 10;
        output[count[digit] - 1] = arr[i];
        count[digit]--;
        radixCopies++; // Αντιγραφή στο output
    }
    for (int i = 0; i < n; i++) {
        arr[i] = output[i];
        radixCopies++; // Αντιγραφή από το output στον arr
    }
    free(output);
}

void radixSort(int arr[], int n) {
    int max = arr[0];
    for (int i = 1; i < n; i++) {
        radixComparisons++;
        if (arr[i] > max)
            max = arr[i];
    }
    for (int exp = 1; max / exp > 0; exp *= 10) {
        radixComparisons++; // Μέτρηση ελέγχων για κάθε επίπεδο ψηφίου
        countingSortForRadix(arr, n, exp);
    }
}

int main(void) {
    FILE *inputFile, *backupFile, *sortedFile, *statsFile;
    char buffer[128];
    int number, countNumbers = 0;

    // Άνοιγμα αρχείου εισόδου
    inputFile = fopen(INPUT_FILENAME, "r");
    if (!inputFile) {
        fprintf(stderr, "Error: Unable to open input file %s\n", INPUT_FILENAME);
        return 1;
    }
    while (fgets(buffer, sizeof(buffer), inputFile) != NULL) {
        if (sscanf(buffer, "%d", &number) == 1)
            countNumbers++;
    }
    fseek(inputFile, 0, SEEK_SET);

    int *data = (int *)malloc(countNumbers * sizeof(int));
    if (!data) {
        fprintf(stderr, "Error: Memory allocation failed for data array.\n");
        fclose(inputFile);
        return 1;
    }
    int idx = 0;
    while (fgets(buffer, sizeof(buffer), inputFile) != NULL) {
        if (sscanf(buffer, "%d", &number) == 1)
            data[idx++] = number;
    }
    fclose(inputFile);

    // Δημιουργία αντιγράφου του αρχικού αρχείου
    inputFile = fopen(INPUT_FILENAME, "r");
    if (!inputFile) {
        fprintf(stderr, "Error: Unable to reopen input file for backup.\n");
        free(data);
        return 1;
    }
    backupFile = fopen(BACKUP_FILENAME, "w");
    if (!backupFile) {
        fprintf(stderr, "Error: Unable to create backup file %s\n", BACKUP_FILENAME);
        fclose(inputFile);
        free(data);
        return 1;
    }
    while (fgets(buffer, sizeof(buffer), inputFile) != NULL)
        fputs(buffer, backupFile);
    fclose(inputFile);
    fclose(backupFile);

    clock_t start = clock();
    radixSort(data, countNumbers);
    clock_t end = clock();
    double elapsed = ((double)(end - start)) / CLOCKS_PER_SEC;

    sortedFile = fopen(SORTED_FILENAME, "w");
    if (!sortedFile) {
        fprintf(stderr, "Error: Unable to create sorted file %s\n", SORTED_FILENAME);
        free(data);
        return 1;
    }
    for (int i = 0; i < countNumbers; i++)
        fprintf(sortedFile, "%d\n", data[i]);
    fclose(sortedFile);

    statsFile = fopen(STATS_FILENAME, "w");
    if (!statsFile) {
        fprintf(stderr, "Error: Unable to create statistics file %s\n", STATS_FILENAME);
        free(data);
        return 1;
    }
    fprintf(statsFile, "Χρόνος εκτέλεσης: %f δευτερόλεπτα\n", elapsed);
    fprintf(statsFile, "Αριθμός συγκρίσεων: %lld\n", radixComparisons);
    fprintf(statsFile, "Αριθμός αντιγράφων: %lld\n", radixCopies);
    fclose(statsFile);

    free(data);
    return 0;
}
