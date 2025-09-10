#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <bf.h>
#include "bp_file.h"
#include "record.h"
#include "bp_datanode.h"
#include "bp_indexnode.h"
#include <stdbool.h>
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


int recInsert(int file_desc , BPLUS_INFO* bplus_info , int block_num , Record record , int* key , int* child); 

int BP_CreateFile(char *fileName)
{
  int fd; 
  CALL_BF( BF_CreateFile(fileName) ) ;
  CALL_BF(BF_OpenFile(fileName , &fd)) ; 
  BF_Block* block ; 
  BF_Block_Init(&block);
  BF_AllocateBlock(fd ,block ); // allocate the block for the file with file descriptor file_desc
  
  BPLUS_INFO info; //we create a struct 
  info.isBPLUS = 1  ; 
  info.records_per_block = DataSize ; 
  info.indices_per_block = IndexSize;
  info.tree_dpth = 0  ; 
  info.root = -1; 
  info.records = 0 ; 
  char* data = BF_Block_GetData(block);
     
  memcpy(data , &info , sizeof(BPLUS_INFO)) ; //save the data at the block 
  //do the necessary things to close the block 
  BF_Block_SetDirty(block); 
  CALL_BF(BF_UnpinBlock(block)); 
  BF_Block_Destroy(&block); 
  BF_CloseFile(fd); 


  return 0;
}


BPLUS_INFO* BP_OpenFile(char *fileName, int *file_desc)
{
    BPLUS_INFO* bpinfo;
    BF_ErrorCode code; 
    code = BF_OpenFile(fileName , file_desc);
    if (code != BF_OK){ 
      BF_PrintError(code);    
      return NULL; 
    }
    BF_Block* block ;
    BF_Block_Init(&block);
    code = BF_GetBlock(*file_desc ,0 , block);//we get the first block 
    if (code != BF_OK){ 
      BF_PrintError(code);    
      return NULL; 
    }
    char* data = BF_Block_GetData(block);
    BF_Block_Destroy(&block); 
    bpinfo = (BPLUS_INFO*)data ; 
    return bpinfo;
}

int BP_CloseFile(int file_desc,BPLUS_INFO* info)
{ 

   if(info->isBPLUS != 1 ){ 
    printf("Its not a bplus tree\n");
    return -1 ; 
   }
  BF_Block *block ; 
  BF_Block_Init(&block);
  CALL_BF(BF_GetBlock(file_desc , 0 , block)); 
  BF_Block_SetDirty(block);
  CALL_BF(BF_UnpinBlock(block)); 
  BF_Block_Destroy(&block);
  BF_CloseFile(file_desc);
  return 0;
}

int BP_InsertEntry(int file_desc,BPLUS_INFO *bplus_info, Record record)
{ 
   if(bplus_info->isBPLUS != 1 ){ 
    printf("Its not a bplus tree\n");
    return -1 ; 
   }
   if (bplus_info->root == -1 ){ 
      BF_Block* block; 
      BPLUS_DATA_NODE* data_node; 
      
      BF_Block_Init(&block); 
      CreateNewDataNode(file_desc , block); 

      data_node = (BPLUS_DATA_NODE*)BF_Block_GetData(block); 
      if ( InsertKeyDataNode(bplus_info , data_node , record ) ) { 
        printf("Error when Inserting \n"); 
        return -1 ; 
      } 
      BF_Block_SetDirty(block); 
      CALL_BF( BF_UnpinBlock(block) ) ; 
      BF_Block_Destroy(&block); 
      bplus_info->root =1 ; 
      bplus_info->tree_dpth = 1 ;
      return 0 ; 
   }
   int key , child , flg; 
   flg = recInsert(file_desc , bplus_info , bplus_info->root , record, &key , &child); 
   if (flg == 0  ){
    (bplus_info->records)++;  
    return flg ; 
   }
   if (flg == 1 ){
    (bplus_info->records)++;  
   }
   else if (flg == -1){ 
    return flg; 
   }
   BF_Block* block ; BPLUS_INDEX_NODE* index_node ; 
   BF_Block_Init(&block); 
   CreateIndexBlock(file_desc , block); 
   index_node =(BPLUS_INDEX_NODE*) BF_Block_GetData(block); 
   index_node->curr_keys = 1 ; 
   index_node->keys[0] = key ;
   index_node->child[0] = bplus_info->root ; 
   index_node->child[1] = child ; 
   int block_num ; 
   BF_GetBlockCounter(file_desc , &(block_num) ); 
   bplus_info->root = block_num - 1 ; 
   ( bplus_info->tree_dpth )++; 
   BF_Block_SetDirty(block); BF_UnpinBlock(block); BF_Block_Destroy(&block);  
   return 0 ; 

}
/*Helper functions for Insert */

int recInsert(int file_desc , BPLUS_INFO* bplus_info , int block_num , Record record , int* key , int* child) { 
  
  BF_Block* block ; int isleaf ; char* data; 
  BF_Block_Init(&block);
  BF_GetBlock(file_desc , block_num , block); 
  data = BF_Block_GetData(block); 

  memcpy(&isleaf , data , sizeof(int) ); 

  if(isleaf == 1 ){ //We are in a data node  
    BPLUS_DATA_NODE* data_node = (BPLUS_DATA_NODE*)data ;
    if (CheckRecordIdExists(data_node , record.id)){ 
      printf("Record with id : %d already exists \n",record.id); 
      BF_UnpinBlock(block); BF_Block_Destroy(&block);
      return -1; 
    }
      
    if (data_node->records_in_Node >= bplus_info->records_per_block ){ 
      BF_Block* rightblock; BF_Block_Init(&rightblock); 
      CreateNewDataNode(file_desc , rightblock); //create a new data block

      BPLUS_DATA_NODE* right_node = (BPLUS_DATA_NODE* )BF_Block_GetData(rightblock); 
     
      (*key) = SplitInsert(bplus_info , data_node , right_node , record ); 
      BF_GetBlockCounter(file_desc , child); 
      //Inform the nodes about the next nodes 
      right_node->next_node = data_node->next_node ; 
      data_node->next_node = (*child)-1; 
      
      (*child)--;
      BF_Block_SetDirty(block); BF_UnpinBlock(block); BF_Block_Destroy(&block); 
      BF_Block_SetDirty(rightblock); BF_UnpinBlock(rightblock); BF_Block_Destroy(&rightblock); 

      return 1 ; //we splitted so lets go up 
    } 
     
    InsertKeyDataNode(bplus_info , data_node , record); 
    BF_Block_SetDirty(block); BF_UnpinBlock(block); BF_Block_Destroy(&block);
    return 0 ; //didnt split so dont care to do anything 
  } 
  else { 
      int flg; 
      BPLUS_INDEX_NODE* index_node = (BPLUS_INDEX_NODE*)data; 
      if (CheckIfKeyIdExists(index_node , record.id )){ 
        printf("Record with id : %d already exists \n",record.id); 
        BF_UnpinBlock(block); BF_Block_Destroy(&block); 
        return -1 ; 
      }
      int child_idx = find_subtree(index_node , record.id); //search for the new node to go 
      int next_node = index_node->child[child_idx]; 
      flg = recInsert(file_desc , bplus_info , next_node , record , key , child); 
      
      if (flg == 0 || flg == -1 ){ 
        BF_UnpinBlock(block); 
        BF_Block_Destroy(&block); 
        return flg ; 
      }
      //split happened at lower level 

      if (index_node->curr_keys < bplus_info->indices_per_block ){ 
        InsertKey_Child(bplus_info , index_node , (*key), (*child) , child_idx); 
        BF_Block_SetDirty(block); 
        BF_UnpinBlock(block); 
        BF_Block_Destroy(&block); 
        return 0 ; 
      }

      BF_Block* right_block; BPLUS_INDEX_NODE* right_node ; 
      BF_Block_Init(&right_block); 
      CreateIndexBlock(file_desc , right_block ); 
      right_node = (BPLUS_INDEX_NODE* )BF_Block_GetData(right_block); 
      (*key) = SplitIndexNode(bplus_info , index_node , right_node , (*key) , (*child) , child_idx); 
      BF_GetBlockCounter(file_desc , child); 
      (*child)--;
      BF_Block_SetDirty(block); BF_UnpinBlock(block); BF_Block_Destroy(&block);
      BF_Block_SetDirty(right_block); BF_UnpinBlock(right_block); BF_Block_Destroy(&right_block);
      return 1 ; 
      
      
  }

}




int BP_GetEntry(int file_desc,BPLUS_INFO *bplus_info, int id ,Record** record)
{  

   if(bplus_info->isBPLUS != 1 ){ 
      printf("Its not a bplus tree\n");
      return -1 ; 
   }
  *record = NULL; 
  if (bplus_info->root == -1){
    printf("Tree is empty\n");
    return -1 ;
  }

  /*we start at the root of the bplus tree*/
  int cur_block = bplus_info->root ; 
  /*Initialize block*/
  BF_Block* block ; 
  BF_Block_Init(&block);
  while (1){
    char *data ; 
    int isleaf ;

    CALL_BF(BF_GetBlock(file_desc , cur_block , block ));
    data = BF_Block_GetData(block); 

    /*check if the node is a leaf or an index node */
    memcpy(&isleaf , data, sizeof(int) ); 

    if (isleaf){
      BPLUS_DATA_NODE *data_node = (BPLUS_DATA_NODE *)data ; 
      int result = SearchDataNode(data_node , id , record );
      BF_UnpinBlock(block);
      BF_Block_Destroy(&block);
      return result ; 
    }
    else {
      BPLUS_INDEX_NODE *index_node = (BPLUS_INDEX_NODE *)data; 
      int child_idx = find_subtree(index_node , id );
      cur_block = index_node->child[child_idx];
      BF_UnpinBlock(block);
    }
  }
  BF_Block_Destroy(&block);
  return -1;
}










void printBlock(BF_Block* block){ 
  printf("--------------------------------------\n");
  int isleaf ; 
  char* data = BF_Block_GetData(block); 
  memcpy(&isleaf , data , sizeof(int)); //at the beginning of the struct we keep if the node is leaf or not
  if(isleaf == 1 ){ 
    BPLUS_DATA_NODE* data_node = (BPLUS_DATA_NODE*)data ; 
    printf("Data Node\n");
    printf("Next Node %d \n", data_node->next_node); 
    printf("Records in Block : %d \n", data_node->records_in_Node); 
    for(int i = 0 ; i < data_node->records_in_Node ;++i ){ 
      printf("%d : ",i); 
      printRecord(data_node->rec_data[i]); 
    }
  }
  else { 
    printf("Index Node \n");
    BPLUS_INDEX_NODE* index_node = (BPLUS_INDEX_NODE*)data ;
    printf("Keys : %d\n",index_node->curr_keys);
    for(int i = 0 ; i < index_node->curr_keys ; ++i){ 
      printf("%d , " , index_node->keys[i]); 
    }
    printf("\n"); 
     for(int i = 0 ; i <= index_node->curr_keys ; ++i){ 
      printf("%d , " , index_node->child[i]); 
    }
    printf("\n"); 
  }
}