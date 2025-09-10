#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bf.h"
#include "bp_file.h"
#include "record.h"
#include "bp_datanode.h"

#define bplus_ERROR -1 

#define CALL_BF(call)         \
  {                           \
    BF_ErrorCode code = call; \
    if (code != BF_OK)        \
    {                         \
      BF_PrintError(code);    \
      return bplus_ERROR;     \
    }                         \
  }

int find_idx(BPLUS_DATA_NODE* data_node , int id ){ 
    int idx = -1 ; 
    for(int i = 0 ; i < data_node->records_in_Node ; ++i ){ 
        if (id < ( data_node->rec_data[i].id )){ 
            return i ; 
        }
    }
    return data_node->records_in_Node; 
}


/*Initialize a new Node with Values */
BF_ErrorCode CreateNewDataNode(int fd,BF_Block* block){ 
    BPLUS_DATA_NODE* data_node; 
    CALL_BF(BF_AllocateBlock(fd, block )) ;
    data_node = (BPLUS_DATA_NODE*) BF_Block_GetData(block); 
    data_node->isleaf = 1; 
    data_node->records_in_Node = 0 ;  
}

/*Perform the shift to free a spot */
void perform_shift(BPLUS_DATA_NODE* data_node , int idx_tofree){ 
    for(int i = data_node->records_in_Node ; i > idx_tofree ; --i ){ 
        data_node->rec_data[i] = data_node->rec_data[i-1]; 
    }
}


/*Insert the record When the block Is already Full */
int SplitInsert(BPLUS_INFO* bp_info , BPLUS_DATA_NODE* left_node, BPLUS_DATA_NODE* right_node  , Record record){ 
    Record maxRecord ; //record with the max id 
    int idx; 
    idx = find_idx(left_node , record.id); 
     
    if (idx == left_node->records_in_Node){ 
        maxRecord = record ; 
    }
    else { 
        maxRecord = left_node->rec_data[left_node->records_in_Node-1]; //the maxRecord Is already here 
        (left_node->records_in_Node) --; 
        perform_shift(left_node , idx); 
        
        left_node->rec_data[idx] = record ; 
        (left_node->records_in_Node)++;
    }
    int mid = (left_node->records_in_Node + 1 )/2 ; 
    int j = 0 ; 
    for(int i = mid + 1 ; i < left_node->records_in_Node ; ++i){ 
        right_node->rec_data[j] = left_node->rec_data[i];
        ++j; 
    }
    right_node->rec_data[j] = maxRecord ; 
    right_node->records_in_Node = j + 1; 
    left_node->records_in_Node = mid+1; 
     
    
    
    return (right_node->rec_data[0].id); //return the id of the first block in the right 
}


/*Insert a record to a block thats not full */
int InsertKeyDataNode(BPLUS_INFO* bp_info , BPLUS_DATA_NODE* data_node , Record record){ 
    //only used for debugging 
    if(bp_info->records_per_block <= data_node->records_in_Node ){ 
        printf("Cannot add any more records in this node->debug \n"); 
        return -1; //cannot add any more data 
    }

    int idx = find_idx(data_node , record.id); 
    perform_shift(data_node , idx ); 
    data_node->rec_data[idx] = record; 
    (data_node->records_in_Node) ++;
    return 0 ;   
}


int CheckRecordIdExists(BPLUS_DATA_NODE* data_node , int id ){ 
    for(int i = 0 ;i < data_node->records_in_Node ; ++i ){ 
        if (data_node->rec_data[i].id == id ){ 
            return 1 ; 
        }
    }
    return 0 ; 
}

int SearchDataNode(BPLUS_DATA_NODE *data_node , int id, Record **record){
    /*go through records in the leaf node*/
    for (int i = 0 ; i< data_node->records_in_Node ; i++){
        if (data_node->rec_data[i].id == id){  //find the key
           (*record) = &data_node->rec_data[i];  
            return 0 ; 
        }
    }
    return -1 ; 
}