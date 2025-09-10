#ifndef BP_FILE_H
#define BP_FILE_H
#include <record.h>
#include <stdbool.h>


/*As metadata we keep important information about the B+ tree*/
typedef struct {
    int isBPLUS ; 
    int records; 
    int records_per_block; 
    int indices_per_block ;
    int tree_dpth ; 
    int root;             //root of B+ tree 
} BPLUS_INFO;


/** BP_CreateFile: This function is used to create and initialize an empty 
 * B+ tree file with the name fileName. When the file is created, the 
 * BP_info metadata is also added to the first block of the file. If the 
 * operation is successful, it returns 0, otherwise it returns -1.**/
int BP_CreateFile(char *fileName);

/** BP_OpenFile: This function opens the B+ tree file with the name 
 * fileName and retrieves its metadata. The BP_info structure is returned 
 * and contains the metadata of the B+ tree. The *file_desc parameter is 
 * the file descriptor obtained from BF_OpenFile.**/
BPLUS_INFO* BP_OpenFile(char *fileName, int *file_desc);

/** BP_CloseFile: This function closes the B+ tree file identified by 
 * file_desc. If successful, it returns 0, otherwise it returns -1. 
 * On successful closure, it also frees the memory occupied by the 
 * BP_info structure, which stores the format of the B+ tree in memory.**/
int BP_CloseFile(int file_desc,BPLUS_INFO* info);

/** BP_InsertEntry: This function inserts a new record into the B+ tree 
 * structure. The file is identified by file_desc, the metadata of the 
 * B+ tree is found in BP_info, and the record to be inserted is defined 
 * by the Record structure. The function locates the appropriate data node 
 * for the key of the record and inserts it, making the necessary changes 
 * to maintain the balance of the tree. If the insertion is successful, 
 * it returns the blockId where the record was inserted, otherwise it 
 * returns -1.**/
int BP_InsertEntry(int file_desc,BPLUS_INFO* bplus_info, Record record);

/** BP_GetEntry: This function searches for a record in a B+ tree with a 
 * key that matches the specified `id`. Starting from the root, it 
 * traverses the B+ tree to locate the leaf where the key would be stored. 
 * If a matching record is found, the function sets `result` to point to 
 * this record and returns `0` to indicate success. If no such record 
 * exists, the function sets `result` to `nullptr` and returns `-1` to 
 * indicate failure.**/
int BP_GetEntry(int file_desc, BPLUS_INFO* header_info, int id, Record** result);

void printBlock(BF_Block* block);


#endif  
