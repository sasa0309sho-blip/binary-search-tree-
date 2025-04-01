#include "header.h"
void listTree(BinSTreeNode *rootNode, int *count, char** words){
  if(rootNode == NULL){
    return;
  }
  listTree(rootNode->left,count,words);
  words[*count] = (char*)malloc(sizeof(char)* (1+mystrlen(rootNode->word)));
  if(words[*count] == NULL){
    return;
  }
  mystrcpy(words[*count],rootNode->word);
  (*count)++;
  listTree(rootNode->right,count,words);
}
