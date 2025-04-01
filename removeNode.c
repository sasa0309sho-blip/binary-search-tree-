#include "header.h"
void removeNode(BinSTreeNode *rootNode,char *word,int delall){
  if(delall == 0){//全部削除
    int num_Node = countNode(rootNode);
    char **words;
    words = (char**)malloc(sizeof(char*)*num_Node);
    if(words == NULL){
      return ;
    }
    int count = 0;
    listTree(rootNode,&count,words);
    clearBinSTree(rootNode);
    int i = 0;
    while(i < num_Node && mystrcmp(words[i],word) == 0){
      free(words[i]);
      i++;
    }
    if(i != num_Node){//ノードがなくなっていなかったら
      rootNode = createNode(words[i]);
      free(words[i]);
      for(int j = i+1; j < num_Node; j++){
        if(mystrcmp(words[j],word) != 0){//wordと一致していたら追加しない
          addNode(rootNode,createNode(words[j]));
        }
        free(words[j]);
      }
    }else{
      free(words);
      rootNode = createNode("");
      return;
    }
    free(words);
  }else{//一番近いのを削除
    int num_Node = countNode(rootNode);
    char **words;
    words = (char**)malloc(sizeof(char*)*num_Node);
    if(words == NULL){
      return ;
    }
    int count = 0;
    listTree(rootNode,&count,words);
    clearBinSTree(rootNode);
    int i = 0;
    int check = 0;
    if(mystrcmp(words[i],word) == 0){//一つ目がwordを含む場合
      free(words[0]);
      i++;
      check ++;
    }
    if(i < num_Node){
      rootNode = createNode(words[i]);
      free(words[i]);
        for(int j = i+1; j < num_Node; j++){
          if(check != 0 || mystrcmp(words[j],word) != 0){
            addNode(rootNode,createNode(words[j]));
          }else{
            check ++;
          }
          free(words[j]);
        }
    }else if(check != 0){
      rootNode = createNode("");
      free(words);
      return;
    }
    free(words);
  }
}
