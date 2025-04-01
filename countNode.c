#include "header.h"
int countNode(BinSTreeNode *rootNode){
  if(rootNode == NULL){
    return 0;
  }
  return countNode(rootNode->right) + countNode(rootNode->left) + 1;
}
