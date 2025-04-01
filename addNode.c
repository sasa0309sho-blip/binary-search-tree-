#include "header.h"
void addNode(BinSTreeNode *rootNode, BinSTreeNode *node){
  BinSTreeNode *tmp;
  tmp = rootNode;
  //子供の両方がいなくなるまで下に行く
  while(1){
    int check = mystrcmp(tmp->word,node->word);//追加したいものと現在のものの辞書順
    if(check == -1 || check == 0){//右の子供行く
      if(tmp->right == NULL){
        tmp->right = node;
        node->pare = tmp;
        break;
      }else{
        tmp = tmp->right;
      }
    }else{//左の子供行く
      if(tmp->left == NULL){
        node->pare = tmp;
        tmp->left = node;
        break;
      }else{
        tmp = tmp->left;
      }
    }
  }
}
