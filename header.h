#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define N 1000
//define BinSTreeNode
typedef struct _BinSTreeNode{
  char *word;
  struct _BinSTreeNode *left;
  struct _BinSTreeNode *right;
  struct _BinSTreeNode *pare;
}BinSTreeNode;

//required functions
BinSTreeNode* createNode(const char *word);
void addNode(BinSTreeNode *rootNode, BinSTreeNode *node);
void printTree(BinSTreeNode *rootNode, int order);
int substString(BinSTreeNode *rootNode, const char *sstr, const char *rstr);
void sortBinSTree(BinSTreeNode *rootNode);
void clearBinSTree(BinSTreeNode *rootNode);

//your additional functions
char* mystrcpy(char* s1,const char* s2);
int mystrcmp(const char* s1,const  char* s2);//-1ならs1<s2
char* mystrsubst(char* s1,const char* s2,const char* s3);//s1からs2を探してs3に置換して何回置換したかを返す
int mystrlen(const char* str);
int mystrnmcmp(const char* s1, const char* s2, int n, int m);
int countNode(BinSTreeNode *rootNode);
void listTree(BinSTreeNode *rootNode, int *count, char** words);
int find_space(char *str,int start,int len);
char* mystrnmcpy(char* s1,char* s2, int n, int m);
int count_space(char *str,int start);
char** SortList(char **str,const int n);
char* chomp(char* str);
char** filetolist(FILE *input);
int find_str(char *str,char *name,int start);
char** stdintolist(void);
void removeNode(BinSTreeNode *rootNode,char *word,int delall);
void singleNode(BinSTreeNode *rootNode);
void freeoptions(char **options,int num_options,int start);
void Options(char **options,int* num_options, int size,char* str);
char** cat_list(char**a,char**b,int a_len,int b_len);
