#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define INPUT_FILENAME "C:/Users/glimp/Desktop/data.csv"
#define BACKUP_FILENAME "backup_numbers.csv"
#define SORTED_FILENAME "sorted_with_counting.csv"
#define STATS_FILENAME "statistics_counting.txt"

// Ορισμός ορίου για το εύρος. 
// Αν το εύρος (max - min + 1) ξεπερνάει αυτόν τον αριθμό, ο αλγόριθμος τερματίζεται.
#define MAX_RANGE_THRESHOLD 1000000

// Global μετρητές για συγκρίσεις και αντιγραφές
long long countingComparisons = 0;
long long countingCopies = 0;

void countingSort(int arr[], int n) {
    if (n <= 0)
        return;

    int i;
    int min = arr[0], max = arr[0];
    // Εύρεση του ελάχιστου και μέγιστου στοιχείου (μετρώντας συγκρίσεις)
    for (i = 1; i < n; i++) {
        countingComparisons++;
        if (arr[i] < min)
            min = arr[i];
        countingComparisons++;
        if (arr[i] > max)
            max = arr[i];
    }
    
    // Υπολογισμός του εύρους
    int range = max - min + 1;
    // Ελέγχουμε αν το εύρος είναι πολύ μεγάλο για να δεσμεύσουμε μνήμη
    if (range > MAX_RANGE_THRESHOLD) {
        fprintf(stderr, "Error: Το εύρος (%d) υπερβαίνει το όριο (%d). Ο αλγόριθμος Counting Sort δεν μπορεί να συνεχίσει για πειραματικούς λόγους.\n", range, MAX_RANGE_THRESHOLD);
        exit(EXIT_FAILURE);
    }
    
    // Δέσμευση πίνακα μετρήσεων για το εύρος των τιμών
    int *count = (int *)calloc(range, sizeof(int));
    if (!count) {
        fprintf(stderr, "Error: Αποτυχία δέσμευσης μνήμης για τον πίνακα count (μέγεθος %d).\n", range);
        exit(EXIT_FAILURE);
    }
    
    // Μέτρηση εμφάνισης κάθε στοιχείου (με μετατόπιση ώστε να ξεκινάει από το 0)
    for (i = 0; i < n; i++) {
        count[arr[i] - min]++;
    }
    
    // Αναδιαμόρφωση του αρχικού πίνακα με ταξινομημένους αριθμούς
    int index = 0;
    for (i = 0; i < range; i++) {
        while (count[i] > 0) {
            countingComparisons++;   // Έλεγχος στη while
            arr[index++] = i + min;
            countingCopies++;
            count[i]--;
        }
        countingComparisons++; // Ο τελικός έλεγχος που αποτυγχάνει για κάθε i
    }
    free(count);
}

int main(void) {
    FILE *inputFile, *backupFile, *sortedFile, *statsFile;
    char buffer[128];
    int number, countNumbers = 0;

    // Άνοιγμα αρχείου εισόδου
    inputFile = fopen(INPUT_FILENAME, "r");
    if (!inputFile) {
        fprintf(stderr, "Error: Δεν είναι δυνατή η ανάγνωση του αρχείου %s\n", INPUT_FILENAME);
        return 1;
    }
    // Μέτρηση των γραμμών που περιέχουν ακέραιες τιμές
    while (fgets(buffer, sizeof(buffer), inputFile) != NULL) {
        if (sscanf(buffer, "%d", &number) == 1)
            countNumbers++;
    }
    fseek(inputFile, 0, SEEK_SET);

    // Δέσμευση δυναμικής μνήμης για τα δεδομένα
    int *data = (int *)malloc(countNumbers * sizeof(int));
    if (!data) {
        fprintf(stderr, "Error: Αποτυχία δέσμευσης μνήμης για τον πίνακα δεδομένων.\n");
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
        fprintf(stderr, "Error: Δεν είναι δυνατή η επαναλειτουργία του αρχείου εισόδου για backup.\n");
        free(data);
        return 1;
    }
    backupFile = fopen(BACKUP_FILENAME, "w");
    if (!backupFile) {
        fprintf(stderr, "Error: Δεν είναι δυνατή η δημιουργία του αρχείου backup %s.\n", BACKUP_FILENAME);
        fclose(inputFile);
        free(data);
        return 1;
    }
    while (fgets(buffer, sizeof(buffer), inputFile) != NULL)
        fputs(buffer, backupFile);
    fclose(inputFile);
    fclose(backupFile);

    // Εκτέλεση του Counting Sort με μέτρηση χρόνου
    clock_t start = clock();
    countingSort(data, countNumbers);
    clock_t end = clock();
    double elapsed = ((double)(end - start)) / CLOCKS_PER_SEC;

    // Εξαγωγή του ταξινομημένου αποτελέσματος σε αρχείο CSV
    sortedFile = fopen(SORTED_FILENAME, "w");
    if (!sortedFile) {
        fprintf(stderr, "Error: Δεν είναι δυνατή η δημιουργία του αρχείου εξόδου %s\n", SORTED_FILENAME);
        free(data);
        return 1;
    }
    for (int i = 0; i < countNumbers; i++)
        fprintf(sortedFile, "%d\n", data[i]);
    fclose(sortedFile);

    // Εγγραφή των στατιστικών στο αρχείο
    statsFile = fopen(STATS_FILENAME, "w");
    if (!statsFile) {
        fprintf(stderr, "Error: Δεν είναι δυνατή η δημιουργία του αρχείου στατιστικών %s\n", STATS_FILENAME);
        free(data);
        return 1;
    }
    fprintf(statsFile, "Χρόνος εκτέλεσης: %f δευτερόλεπτα\n", elapsed);
    fprintf(statsFile, "Αριθμός συγκρίσεων: %lld\n", countingComparisons);
    fprintf(statsFile, "Αριθμός αντιγράφων: %lld\n", countingCopies);
    fclose(statsFile);

    free(data);
    return 0;
}
