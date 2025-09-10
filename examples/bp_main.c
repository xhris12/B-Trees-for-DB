#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "bf.h"
#include "bp_indexnode.h"

#define FILE_NAME "data.db"

int main() {
    srand(42);
    BF_Init(LRU);

    // Create and open B+ tree file
    BP_CreateFile(FILE_NAME);
    int file_desc;
    BPLUS_INFO *info = BP_OpenFile(FILE_NAME, &file_desc);

    // Insert 10 records and print them
    Record record;
    for (int i = 0; i < 10; i++) {
        record = randomRecord();      // Generate a random record
        record.id = i;                // Give it a predictable id
        BP_InsertEntry(file_desc, info, record);
        printf("Inserted record with id: %d\n", record.id);
        printRecord(record);
    }

    BP_CloseFile(file_desc, info);
    BF_Close();

    return 0;
}
