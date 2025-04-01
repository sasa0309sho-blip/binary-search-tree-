#include "header.h"
void singleNode(BinSTreeNode *rootNode){
  int num_Node = countNode(rootNode);
  char **words;
  words = (char**)malloc(sizeof(char*)*num_Node);
  if(words == NULL){
    return;
  }
  int count = 0;
  listTree(rootNode,&count,words);
  printf("%s\n",words[0]);
   for(int i = 1; i< num_Node; i++){
      if(mystrcmp(words[i],words[i-1]) != 0){
        printf("%s\n",words[i]);
      }
    }
   for(int i = 0; i< num_Node; i++){
      free(words[i]);
    }
   free(words);
}


