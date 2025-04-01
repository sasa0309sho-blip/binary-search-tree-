#include "header.h"
void Options(char **options,int *num_options, int size,char* str){
  options[*num_options] = (char*)malloc(sizeof(char) * size);
  mystrcpy(options[*num_options],str);
  (*num_options)++;
}
