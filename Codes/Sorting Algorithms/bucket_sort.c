#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define INPUT_FILENAME "C:/Users/glimp/Desktop/data.csv"
#define BACKUP_FILENAME "backup_numbers.csv"
#define SORTED_FILENAME "sorted_with_bucket.csv"
#define STATS_FILENAME "statistics_bucket.txt"

// Δομή για κάθε bucket
typedef struct {
    int *array;
    int count;
    int capacity;
} Bucket;

long long bucketComparisons = 0;
long long bucketCopies = 0;

void bucketSort(int arr[], int n) {
    if (n <= 0)
        return;

    int i;
    int min = arr[0], max = arr[0];
    // Εύρεση ελάχιστου και μέγιστου στοιχείου
    for (i = 1; i < n; i++) {
        bucketComparisons++; // Έλεγχος ελαχίστου
        if (arr[i] < min)
            min = arr[i];
        bucketComparisons++; // Έλεγχος μεγίστου
        if (arr[i] > max)
            max = arr[i];
    }
    int range = max - min + 1;
    
    /* 
       Αντί να χρησιμοποιεί n buckets (που για 10 εκατομμύρια γραμμές θα είναι προβληματικό),
       ορίζουμε έναν σταθερό αριθμό buckets . 
       Επίσης, αν n < 1000, τότε χρησιμοποιούμε n buckets.
    */
    int fixedBuckets = 1000;
    int bucketCount = (n < fixedBuckets ? n : fixedBuckets);

    Bucket *buckets = (Bucket *)malloc(bucketCount * sizeof(Bucket));
    if (!buckets) {
        fprintf(stderr, "Error: Memory allocation failed for buckets.\n");
        exit(EXIT_FAILURE);
    }
    // Αρχικοποίηση buckets
    for (i = 0; i < bucketCount; i++) {
        buckets[i].count = 0;
        buckets[i].capacity = 10;  // Αρχική χωρητικότητα
        buckets[i].array = (int *)malloc(buckets[i].capacity * sizeof(int));
        if (!buckets[i].array) {
            fprintf(stderr, "Error: Memory allocation failed for bucket %d.\n", i);
            exit(EXIT_FAILURE);
        }
    }
    // Διανομή των στοιχείων στα buckets
    for (i = 0; i < n; i++) {
        int index = ((arr[i] - min) * bucketCount) / range;
        if (index >= bucketCount)
            index = bucketCount - 1;
        // Έλεγχος και αύξηση χωρητικότητας του bucket αν χρειάζεται
        if (buckets[index].count == buckets[index].capacity) {
            buckets[index].capacity *= 2;
            buckets[index].array = (int *)realloc(buckets[index].array, buckets[index].capacity * sizeof(int));
            if (!buckets[index].array) {
                fprintf(stderr, "Error: Reallocation failed for bucket %d.\n", index);
                exit(EXIT_FAILURE);
            }
        }
        buckets[index].array[buckets[index].count++] = arr[i];
        bucketCopies++;
    }
    // Ταξινόμηση κάθε bucket με Insertion Sort
    for (i = 0; i < bucketCount; i++) {
        for (int j = 1; j < buckets[i].count; j++) {
            int key = buckets[i].array[j];
            bucketCopies++; // Αντιγραφή του key
            int k = j - 1;
            while (k >= 0) {
                bucketComparisons++;
                if (buckets[i].array[k] > key) {
                    buckets[i].array[k + 1] = buckets[i].array[k];
                    bucketCopies++;
                    k--;
                } else {
                    break;
                }
            }
            buckets[i].array[k + 1] = key;
            bucketCopies++;
        }
    }
    // Ενοποίηση όλων των buckets στον αρχικό πίνακα
    int index = 0;
    for (i = 0; i < bucketCount; i++) {
        for (int j = 0; j < buckets[i].count; j++) {
            arr[index++] = buckets[i].array[j];
            bucketCopies++;
        }
    }
    // Απελευθέρωση μνήμης
    for (i = 0; i < bucketCount; i++)
        free(buckets[i].array);
    free(buckets);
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
    bucketSort(data, countNumbers);
    clock_t end = clock();
    double elapsed = ((double)(end - start)) / CLOCKS_PER_SEC;

    sortedFile = fopen(SORTED_FILENAME, "w");
    if (!sortedFile) {
        fprintf(stderr, "Error: Unable to create sorted output file %s\n", SORTED_FILENAME);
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
    fprintf(statsFile, "Αριθμός συγκρίσεων: %lld\n", bucketComparisons);
    fprintf(statsFile, "Αριθμός αντιγράφων: %lld\n", bucketCopies);
    fclose(statsFile);

    free(data);
    return 0;
}
