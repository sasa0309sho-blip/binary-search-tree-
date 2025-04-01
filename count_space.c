int count_space(char *str,int start){
  int i = start;
  int count = 0;
  while(str[i] == ' '){
    if(str[i+1] == '\n' || str[i+1] == '\0'){
      return -1;
    }
    i++;
    count++;
  }
  return count;
    }
