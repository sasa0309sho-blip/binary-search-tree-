#include "header.h"
void clearBinSTree(BinSTreeNode *rootNode){
  if(rootNode == NULL){
    return;
  }
  clearBinSTree(rootNode->right);
  clearBinSTree(rootNode->left);
  free(rootNode->word);
  free(rootNode);
}
