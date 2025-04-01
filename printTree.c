#include "header.h"
void printTree(BinSTreeNode *rootNode, int order){
  if(order < 0 || order > 2){
     printf("usage:0 <= -p <= 2\n");
     return;
  }
  if(rootNode == NULL){
    return;
  }
    if(order == 0){//全順走査
      printf("%s\n",rootNode->word);
      printTree(rootNode->left,order);
      printTree(rootNode->right,order);
    }else if(order == 1){//間順走査
      printTree(rootNode->left,order);
       printf("%s\n",rootNode->word);
       printTree(rootNode->right,order);
    }else if(order == 2){//後順走査
      printTree(rootNode->left,order);
      printTree(rootNode->right,order);
      printf("%s\n",rootNode->word);
    }
}
