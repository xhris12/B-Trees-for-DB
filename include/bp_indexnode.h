#ifndef BP_INDEX_NODE_H
#define BP_INDEX_NODE_H
#include <record.h>
#include <bf.h>
#include <bp_file.h>

#define IndexSize ((BF_BLOCK_SIZE - 3*sizeof(int))/ (2* sizeof(int) ) ) // to find how many keys + Children pointers we can keep , we use this define ->We can keep less if we woul like 


typedef struct
{      
       int isleaf ; // if it is a index node isleaf should be 0 , otherwise 1 
       int curr_keys;  //number of keys in this node 
       int keys[IndexSize] ;// keys in this node  
       int child[IndexSize+1]; // pointers to children 
} BPLUS_INDEX_NODE;

int CreateIndexBlock(int fd ,BF_Block* block ) ;

int SplitIndexNode(BPLUS_INFO* bplus_info , BPLUS_INDEX_NODE* leftnode , BPLUS_INDEX_NODE* rightnode , int newkey , int newchild, int idx);

int InsertKey_Child(BPLUS_INFO* bp_info , BPLUS_INDEX_NODE* index_node , int key , int child , int child_idx);

int find_subtree(BPLUS_INDEX_NODE* indexnode , int key); 

int CheckIfKeyIdExists(BPLUS_INDEX_NODE* index_node , int id); 
#endif