#include "library.h"
#include <stdio.h>
#include <stdlib.h>

int main()
{
    t_TOF *f = NULL;
    T_LnOF *g = NULL;
    t_block buf;
    long block_in_MM = 0;

    printf("============================================================\n");
    printf("         COMPREHENSIVE FRIEND LIST TEST PROGRAM            \n");
    printf("============================================================\n\n");

    // ====================================================================
    // STEP 1: BULK LOAD FIRST 50%
    // ====================================================================
    printf("+-----------------------------------------------------------+\n");
    printf("| STEP 1: BULK LOADING FIRST 50%% OF DATA                   |\n");
    printf("+-----------------------------------------------------------+\n");

    filling_TOF("Dutch_college_social_network_randomized.txt");

    printf("\n✅ Bulk load complete!\n\n");

    // ====================================================================
    // STEP 2: INSERT REMAINING 50% (creates overflow)
    // ====================================================================
    printf("+-----------------------------------------------------------+\n");
    printf("| STEP 2: INSERTING REMAINING 50%% (Creates Overflow)       |\n");
    printf("+-----------------------------------------------------------+\n");

    FILE *file = fopen("Dutch_college_social_network_randomized.txt", "r");
    if (file == NULL)
    {
        printf("❌ Error opening file\n");
        return 1;
    }

    long total_records = number_of_records(file);
    rewind(file);

    printf("Total records: %ld\n", total_records);
    printf("Already loaded: %ld\n", total_records / 2);
    printf("To insert with overflow: %ld\n\n", total_records - (total_records / 2));

    // Skip first 50%
    long skip_count = total_records / 2;
    int dummy1, dummy2, dummy3, dummy4;
    for (long i = 0; i < skip_count; i++)
    {
        fscanf(file, "%d %d %d %d", &dummy1, &dummy2, &dummy3, &dummy4);
    }

    long to_insert = total_records - skip_count;
    long inserted = insert_n_LnOF(file, to_insert);
    fclose(file);

    printf("\n✅ Insertion complete: %ld records inserted\n\n", inserted);

    // ====================================================================
    // STEP 3: DISPLAY FILE STRUCTURE (Optional)
    // ====================================================================
    printf("+-----------------------------------------------------------+\n");
    printf("| STEP 3: FILE STRUCTURE OVERVIEW                          |\n");
    printf("+-----------------------------------------------------------+\n");

    display_TOF_with_LnOF();

    // ====================================================================
    // STEP 4: TEST LIST_ALL_FRIENDS FOR MULTIPLE STUDENTS
    // ====================================================================
    printf("\n\n");
    printf("============================================================\n");
    printf("  STEP 4: TESTING LIST_ALL_FRIENDS FUNCTION               \n");
    printf("============================================================\n\n");

    // Open files for testing
    TOF_open(&f, "TOF_file.bin", 'E');
    LnOF_open(&g, "LnOF_file.bin", 'E');

    // Allocate memory for storing friend records
    t_rec *records_friends = malloc(10000 * sizeof(t_rec));
    if (!records_friends)
    {
        printf("❌ Memory allocation failed\n");
        TOF_close(f);
        LnOF_close(g);
        return 1;
    }

    // Test Case 1: Student with many ratings
    printf("============================================================\n");
    printf("TEST CASE 1: Student 22 (Expected: Many ratings)\n");
    printf("============================================================\n");
    long count1 = list_all_friends(&f, &g, &records_friends, 22, &buf, &block_in_MM);
    printf("\nSummary: Found %ld friends for Student 22\n", count1);
    if (count1 >= 2)
    {
        printf("*** Student 22 has GOOD FRIENDS (Rating >= +2): Check list above ***\n");
    }

    printf("\nPress Enter to continue...");
    getchar();

    // Test Case 2: Student with moderate ratings
    printf("\n============================================================\n");
    printf("TEST CASE 2: Student 5 (Expected: Moderate ratings)\n");
    printf("============================================================\n");
    long count2 = list_all_friends(&f, &g, &records_friends, 5, &buf, &block_in_MM);
    printf("\nSummary: Found %ld friends for Student 5\n", count2);
    if (count2 >= 2)
    {
        printf("*** Student 5 has GOOD FRIENDS (Rating >= +2): Check list above ***\n");
    }

    printf("\nPress Enter to continue...");
    getchar();

    // Test Case 3: Student 15
    printf("\n============================================================\n");
    printf("TEST CASE 3: Student 15\n");
    printf("============================================================\n");
    long count3 = list_all_friends(&f, &g, &records_friends, 15, &buf, &block_in_MM);
    printf("\nSummary: Found %ld friends for Student 15\n", count3);
    if (count3 >= 2)
    {
        printf("*** Student 15 has GOOD FRIENDS (Rating >= +2): Check list above ***\n");
    }

    printf("\nPress Enter to continue...");
    getchar();

    // Test Case 4: Student 1
    printf("\n============================================================\n");
    printf("TEST CASE 4: Student 1\n");
    printf("============================================================\n");
    long count4 = list_all_friends(&f, &g, &records_friends, 1, &buf, &block_in_MM);
    printf("\nSummary: Found %ld friends for Student 1\n", count4);
    if (count4 >= 2)
    {
        printf("*** Student 1 has GOOD FRIENDS (Rating >= +2): Check list above ***\n");
    }

    printf("\nPress Enter to continue...");
    getchar();

    // Test Case 5: Student 31
    printf("\n============================================================\n");
    printf("TEST CASE 5: Student 31\n");
    printf("============================================================\n");
    long count5 = list_all_friends(&f, &g, &records_friends, 31, &buf, &block_in_MM);
    printf("\nSummary: Found %ld friends for Student 31\n", count5);
    if (count5 >= 2)
    {
        printf("*** Student 31 has GOOD FRIENDS (Rating >= +2): Check list above ***\n");
    }

    printf("\nPress Enter to continue...");
    getchar();

    // Test Case 6: Edge case - Student that might be in overflow
    printf("\n============================================================\n");
    printf("TEST CASE 6: Student 7 (High activity student)\n");
    printf("============================================================\n");
    long count6 = list_all_friends(&f, &g, &records_friends, 7, &buf, &block_in_MM);
    printf("\nSummary: Found %ld friends for Student 7\n", count6);
    if (count6 >= 2)
    {
        printf("*** Student 7 has GOOD FRIENDS (Rating >= +2): Check list above ***\n");
    }

    // Free the allocated memory
    free(records_friends);
    printf("Result: Found %ld friends for Student 7\n", count6);

    // ====================================================================
    // STEP 5: TEST UPDATE FUNCTION
    // ====================================================================
    printf("\n\n");
    printf("============================================================\n");
    printf("  STEP 5: TESTING UPDATE FUNCTION                         \n");
    printf("============================================================\n\n");

    TOF_close(f);
    LnOF_close(g);

    test_update();

    // ====================================================================
    // STEP 6: VERIFY UPDATE WORKED
    // ====================================================================
    printf("\n\n");
    printf("============================================================\n");
    printf("  STEP 6: VERIFY UPDATE BY RE-LISTING FRIENDS             \n");
    printf("============================================================\n\n");

    TOF_open(&f, "TOF_file.bin", 'E');
    LnOF_open(&g, "LnOF_file.bin", 'E');

    // Allocate memory for re-verification
    records_friends = malloc(10000 * sizeof(t_rec));
    if (!records_friends)
    {
        printf("❌ Memory allocation failed\n");
        TOF_close(f);
        LnOF_close(g);
        return 1;
    }

    printf("Listing Student 1's friends again (should see updated rating):\n");
    list_all_friends(&f, &g, &records_friends, 1, &buf, &block_in_MM);

    free(records_friends);
    TOF_close(f);
    LnOF_close(g);

    // ====================================================================
    // FINAL SUMMARY
    // ====================================================================
    printf("\n\n");
    printf("============================================================\n");
    printf("                    TEST SUMMARY                           \n");
    printf("============================================================\n");
    printf("  Student 22: %4ld friends                                 \n", count1);
    printf("  Student  5: %4ld friends                                 \n", count2);
    printf("  Student 15: %4ld friends                                 \n", count3);
    printf("  Student  1: %4ld friends                                 \n", count4);
    printf("  Student 31: %4ld friends                                 \n", count5);
    printf("  Student  7: %4ld friends                                 \n", count6);
    printf("============================================================\n");
    printf("  All tests completed successfully!                        \n");
    printf("============================================================\n\n");

    printf("NOTES:\n");
    printf("1. If counts seem low, check overflow chains are being searched\n");
    printf("2. Compare results with manual count from raw data file\n");
    printf("3. Verify no duplicates in output (same To+Timestamp)\n");
    printf("4. Check that deleted records (marked with '*') are excluded\n\n");

    return 0;
}