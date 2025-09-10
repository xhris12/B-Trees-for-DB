#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bf.h"
#include "bp_file.h"
#include "record.h"
#include "bp_indexnode.h"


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

/*Create a new block and Initialize it as an empty*/
int CreateIndexBlock( int fd ,BF_Block* block ) { 
    BPLUS_INDEX_NODE* indexnode ; 
    CALL_BF(BF_AllocateBlock(fd , block)) ;
    indexnode = (BPLUS_INDEX_NODE*)(BF_Block_GetData(block)); 
    indexnode->isleaf = 0; 
    indexnode->curr_keys = 0 ; 
    return 0 ; 
}

/*Split the contents of the left node to the right node and 
Return the key that needs to go to the parent node 
Arguments are the data of the left , right node , the key,child that should be inserted and also the idx the 
index that they should be inserted --> In a recursive approach that we have implemented we already know it */
int SplitIndexNode(BPLUS_INFO* bplus_info , BPLUS_INDEX_NODE* leftnode , BPLUS_INDEX_NODE* rightnode , int newkey , int newchild, int idx){ 
    /*It cant fit */
    if (bplus_info->indices_per_block > leftnode->curr_keys ){ 
        printf("The block can keep more keys --> Split should not have been called here\n"); 
        return -1; 
    }
    int maxkey , maxchild , mid_idx; 

    if (idx == bplus_info->indices_per_block ){ 
        maxkey = newkey ; 
        maxchild = newchild ; 
    }
    else { 
        maxkey = leftnode->keys[bplus_info->indices_per_block - 1 ]; 
        maxchild = leftnode->child[bplus_info->indices_per_block]; 
        for(int i = bplus_info->indices_per_block - 1 ; i > idx  ; --i ){ 
            leftnode->keys[i] = leftnode->keys[i-1]; 
            leftnode->child[i+1] = leftnode->child[i]; 
        }
        leftnode->keys[idx] = newkey; 
        leftnode->child[idx+1] = newchild;
    }
    /*Copy the right values of the left node to the right node */
    mid_idx = (leftnode->curr_keys + 1)/2 ; 
    int j = 0 ;
    for(int i = mid_idx + 1 ; i < leftnode->curr_keys ; ++i){ 
        rightnode->keys[j] = leftnode->keys[i]; 
        rightnode->child[j] = leftnode->child[i];
        j++;  
    }
    rightnode->child[j] = leftnode->child[leftnode->curr_keys]; 
    rightnode->keys[j] = maxkey ; 
    rightnode->child[j+1] = maxchild ; 
    
    leftnode->curr_keys = (leftnode->curr_keys + 1 ) / 2 ; 
    rightnode->curr_keys = j+1 ; 
    return leftnode->keys[mid_idx]; //return the key that should go to the parent node  
}

/* This function Inserts a key-child into an Index node .It takes as arguments 
the header , a pointer to the data , and a key , child that should be inserted. 
As last argument it takes the place that the new values should be inserted . (In all the cases we will know. )*/
int InsertKey_Child(BPLUS_INFO* bp_info , BPLUS_INDEX_NODE* index_node , int key , int child , int child_idx){
    if (bp_info->indices_per_block <= index_node->curr_keys){ 
        printf("There is no place to insert the key--SplitBlock should have been called instead\n"); 
        return -1; 
    }
    int i ; 
    for(i = index_node->curr_keys ; i > child_idx ; --i ){ 
        index_node->keys[i] = index_node->keys[i-1]; 
        index_node->child[i+1]  = index_node->child[i]; 
    }
    index_node->keys[child_idx] = key ; 
    index_node->child[child_idx + 1] = child; 
    (index_node->curr_keys)++ ; 
    return 1;  
}


int find_subtree(BPLUS_INDEX_NODE* indexnode , int key){ 
    int i ;  
    for(i = 0 ; i < indexnode->curr_keys ; i++ ){ 
        if (key < indexnode->keys[i]){ 
            return i ; 
        }
    }
    return i ; //if key is bigger than all then the subtree we need to go is the biggest 
}


int CheckIfKeyIdExists(BPLUS_INDEX_NODE* index_node , int id){
    for(int i = 0 ; i < index_node->curr_keys ; ++i){ 
        if (index_node->keys[i] == id ){ 
            return 1; 
        }
    }
    return 0 ; 
}