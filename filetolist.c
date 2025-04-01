#include "header.h"
char** filetolist(FILE *input){
  char **STR;
  int str_num = 0;
  STR = (char **)malloc(sizeof(char*)*N);
  char *tmp;
  char **str;
  str = (char**)malloc(sizeof(char*) * N);
  tmp = (char*)malloc(sizeof(char) * N);
  int i = 0;
  while(fgets(tmp,N,input) != NULL){
    str[i] = (char*)malloc(sizeof(char) * N);
    mystrcpy(str[i],tmp);
    i++;
  }
  for(int j = 0; j < i; j++){
    int len = mystrlen(str[j]);
    //printf("A;%s\n",str[j]);
    if(mystrcmp(str[j],"\n") != 0){
      int start = 0;
      int check = 0;
      if(str[j][start] == ' '){
        start = count_space(str[j],0);
        //printf("%s:%d\n",str[j],start);
      }
      if(start != -1){
        int space = find_space(str[j],start,len);
        //printf("%d\n",space);
        while(space != len){
          char *str_j = (char*)malloc(sizeof(char)*(N+1));
          mystrnmcpy(str_j,str[j],start,space-start);
          //printf("str:%s\n",str_j);
          STR[str_num] = (char*)malloc(sizeof(char) * (N+1));
          mystrcpy(STR[str_num],str_j);
          //printf("STR_a:%s\n",STR[str_num]);
          str_num++;
          free(str_j);
          int count = count_space(str[j],space);
          //printf("%d\n",count);
          if(count != -1){
            start = space + count;
            space = find_space(str[j],start,len);
          }else if(count == -1){
            check = 1;
            break;
          }
        }
      }
      if(check == 0 && start != -1){
        char *str_j = (char*)malloc(sizeof(char)*(N+1));
        mystrnmcpy(str_j,str[j],start,len-start);
        //printf("check_str:%s\n",str_j);
        STR[str_num] = (char*)malloc(sizeof(char) * (N+1));
        mystrcpy(STR[str_num],chomp(str_j));
        //printf("STR:%s\n",STR[str_num]);
        str_num++;
        free(str_j);
      }
    }
  }
  for(int j = 0;j < i;j++){
    free(str[j]);
  }
  free(str);
  free(tmp);
  return STR;
}
