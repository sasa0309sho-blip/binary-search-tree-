int find_space(char *str,int start,int len){
  int i = start;
  while(i < len){
    if(str[i] == ' '){
      return i;
    }
    i++;
  }
  return len;
}
