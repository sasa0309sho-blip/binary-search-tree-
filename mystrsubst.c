#include"header.h"
char* mystrsubst(char* s1,const char* s2,const char* s3){
  char* s4;
  int len_s1,len_s2,len_s3,max_len;
  len_s1 = mystrlen(s1);
  len_s2 = mystrlen(s2);
  len_s3 = mystrlen(s3);
  max_len = 0;
  if(len_s2 != 0){
    max_len = (len_s3 - len_s2)*len_s1/len_s2 + len_s1;
  }
  if(max_len < len_s1){
    max_len = len_s1;
  }
  if(len_s2 == 0){
    max_len = len_s1;
    s4 = (char*)malloc(sizeof(char) * (max_len + 1));
    mystrcpy(s4,s1);
    return s4;
  }
  s4 = (char*)malloc(sizeof(char) * (max_len + 1));
  int j = 0;
  for(int i = 0; i < len_s1; i++){
    if((i + len_s2) <= len_s1 && mystrnmcmp(s1,s2,i,len_s2) == 0){
      for(int k = 0;k < len_s3; k++){
        s4[j] = s3[k];
        j++;
      }
      i = i + len_s2-1;
    }else{
      s4[j] = s1[i];
      j++;
    }
  }
  s4[j] = '\0';
  return s4;
}

