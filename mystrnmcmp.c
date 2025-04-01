int mystrnmcmp(const char* s1, const char* s2, int n, int m){
  int i = n;
  while(s1[i] != '\0' && s2[i-n] != '\0'&& s1[i]== s2[i-n] &&(i - n) < m-1){
    i++;
  }
  if(s1[i] > s2[i-n]){
    return 1;
  }else if(s1[i] < s2[i-n]){
    return -1;
  }
  return 0;
}
