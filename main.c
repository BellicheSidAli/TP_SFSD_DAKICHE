#include "library.h"
#include <stdio.h>
#include <stdlib.h>
#include <windows.h> 
int main()
{
    // Step 1: Fill TOF with first 50% of records
    printf("=== STEP 1: BULK LOADING FIRST 50%% ===\n");
    filling_TOF("Dutch_college_social_network_randomized.txt");

    // Step 2: Open file and skip to the second 50%
    printf("\n=== STEP 2: INSERTING REMAINING 50%% ===\n");
    FILE *file = fopen("Dutch_college_social_network_randomized.txt", "r");
    if (file == NULL)
    {
        printf("Error opening file\n");
        return 1;
    }

    // Count total records
    long total_records = number_of_records(file);
    rewind(file);

    printf("Total records in file: %ld\n", total_records);
    printf("Already loaded: %ld\n", total_records / 2);
    printf("To insert: %ld\n\n", total_records - (total_records / 2));

    // Skip the first 50% (already loaded)
    long skip_count = total_records / 2;
    int dummy1, dummy2, dummy3, dummy4;
    for (long i = 0; i < skip_count; i++)
    {
        fscanf(file, "%d %d %d %d", &dummy1, &dummy2, &dummy3, &dummy4);
    }

    printf("Skipped %ld records. Starting insertion...\n\n", skip_count);

    // Insert the remaining 50%
    long to_insert = total_records - skip_count;
    long inserted = insert_n_LnOF(file, to_insert);

    fclose(file);

    printf("\n=== INSERTION COMPLETE ===\n");
    printf("Successfully inserted: %ld records\n", inserted);
    printf("Expected: %ld records\n\n", to_insert);

    // Step 3: Display the results
    printf("\n=== STEP 3: DISPLAYING RESULTS ===\n");
    display_TOF_with_LnOF();
    test_update();

    return 0;
}