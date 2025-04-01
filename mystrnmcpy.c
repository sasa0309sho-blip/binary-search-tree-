char* mystrnmcpy(char* s1,char* s2, int n, int m) {
    int i;
    for (i = 0; i < m && s2[n + i] != '\0'; i++) {
        s1[i] = s2[n + i];
    }
    s1[i] = '\0';
    return s1;
}
