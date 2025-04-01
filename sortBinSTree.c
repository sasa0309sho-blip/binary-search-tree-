#include "header.h"
void sortBinSTree(BinSTreeNode *rootNode){
  int num_Node = countNode(rootNode);
  char **words;
  words = (char**)malloc(sizeof(char*)*num_Node);
  if(words == NULL){
    return;
  }
  int count = 0;
  listTree(rootNode,&count,words);
  clearBinSTree(rootNode);
  rootNode = createNode(words[0]);
  free(words[0]);
  if(num_Node >= 2){
    for(int i = 1; i< num_Node; i++){
      addNode(rootNode, createNode(words[i]));
      free(words[i]);
    }
  }
  free(words);
}
