#include "header.h"
int substString(BinSTreeNode *rootNode, const char *sstr, const char *rstr){
  if(rootNode == NULL){
    return 0;
  }
  int count_now,count_left,count_right;
  char *oldname,*newname;
  count_now = 0;
  oldname = rootNode->word;
  newname = mystrsubst(rootNode->word,sstr,rstr);
  if(mystrcmp(newname,"") == 0){
    mystrcpy(newname," ");
    }
  if(mystrcmp(oldname,newname) != 0){
    count_now ++;
    free(rootNode->word);
    rootNode->word = (char*)malloc(sizeof(char)*(mystrlen(newname)+1));
    if(rootNode->word == NULL){
      return -1;
    }
    mystrcpy(rootNode->word,newname);
  }
  free(newname);
  count_right = substString(rootNode->right,sstr,rstr);
  count_left = substString(rootNode->left,sstr,rstr);
  return count_now+count_right+count_left;
}

