#include"header.h"
char** cat_list(char**a,char**b,int a_len,int b_len){
  char **new = (char**)malloc(sizeof(char*) * (a_len+b_len+1));
  for(int i = 0;i<a_len;i++){
    new[i] = (char*)malloc(sizeof(char) * (mystrlen(a[i]) + 1));
    mystrcpy(new[i],a[i]);
    free(a[i]);
  }
  if(a!=NULL){
  free(a);
  }
  for(int i = 0; i<b_len;i++){
    new[a_len+i] = (char*)malloc(sizeof(char) * (mystrlen(b[i]) + 1));
    mystrcpy(new[a_len+i],b[i]);
    free(b[i]);
  }
  if(b != NULL){
  free(b);
  }
  new[a_len+b_len] =NULL;
  return new;
}
