#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int count = 10000;  // το αλλάζω κάθε φορά για 10χιλ, 100χιλ, 1εκ, 10εκ
 
    FILE *file = fopen("data.csv", "w");
    if (file == NULL) {
        printf("Δεν ήταν δυνατή η δημιουργία του αρχείου.\n");
        return 1;
    }

    srand(time(NULL));  // Αρχικοποίηση του seed για τυχαίους αριθμούς

    for (int i = 0; i < count; i++) {
        if (i < count - 1) {
            fprintf(file, "%d\n", rand() % 10000);  // Προσθήκη αλλαγής γραμμής εκτός της τελευταίας
        } else {
            fprintf(file, "%d", rand() % 10000);  // Χωρίς αλλαγή γραμμής στο τέλος
        }
    }

    fclose(file);
    printf("Το αρχείο data.csv δημιουργήθηκε επιτυχώς με %d γραμμές τυχαίων αριθμών!\n", count);

    return 0;
}