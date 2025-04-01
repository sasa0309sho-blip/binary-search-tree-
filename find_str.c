#include "header.h"
int find_str(char *str,char *name,int start){//strのstart以降から中からnameを探しそのインデックスを返す。なかったら-1を返す。
  int i;
  int len_str = mystrlen(str);
  int len_name = mystrlen(name);
  for(i = start; i <= len_str - len_name; i++){
    if(mystrnmcmp(str,name,i,len_name) == 0){
      return i;
    }
  }
  return -1;
}
