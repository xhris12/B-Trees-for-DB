#ifndef BP_DATANODE_H
#define BP_DATANODE_H
#include "record.h"
#include "bf.h"
#include "bp_file.h"
#include "bp_indexnode.h"

#define DataSize ((BF_BLOCK_SIZE - 3*sizeof(int))/sizeof(Record))


typedef struct {
    int isleaf; //if it is a data node isleaf should be 1 , otherwise 0 
    int records_in_Node; 
    int next_node; //points to the next data node (-1 if this node is the last one) 
    Record rec_data[DataSize]; 
} BPLUS_DATA_NODE;

/*Declaration of helper functions*/

 
BF_ErrorCode CreateNewDataNode(int fd,BF_Block* block); 

int SplitInsert(BPLUS_INFO* bp_info , BPLUS_DATA_NODE* left_node, BPLUS_DATA_NODE* right_node  , Record record); 

int InsertKeyDataNode(BPLUS_INFO*  , BPLUS_DATA_NODE*  , Record );

int CheckRecordIdExists(BPLUS_DATA_NODE* data_node , int id ); 

int SearchDataNode (BPLUS_DATA_NODE *data_node , int id , Record **record); 

#endif 