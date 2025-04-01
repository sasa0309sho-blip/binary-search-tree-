#include "header.h"
BinSTreeNode* createNode(const char *word){
  BinSTreeNode *tmp;
  tmp = (BinSTreeNode*)malloc(sizeof(BinSTreeNode));
  if(tmp == NULL){
    return NULL;
  }
  tmp->word = (char*)malloc(sizeof(char) *( mystrlen(word) + 1));
  if(tmp->word == NULL){
    return NULL;
  }
  mystrcpy(tmp->word,word);
  tmp->left = NULL;
  tmp->right = NULL;
  tmp->pare = NULL;
  return tmp;
}
