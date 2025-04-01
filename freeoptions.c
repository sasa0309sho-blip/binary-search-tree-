#include "header.h"
void freeoptions(char **options,int num_options,int start){
  for(int i = start; i < num_options; i++){
    free(options[i]);
      }
  free(options);
}
