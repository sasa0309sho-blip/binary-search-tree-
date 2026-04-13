#include "header.h"
int main(int argc,char* argv[]){
  int check_stdin = 0; //stdinしたかどうか
  int arg = argc;     //stdinした場合に変化するので一時的に格納
  if(argc >= 2){ //標準入力から読み込むが、ここでは読み込むかどうかのみ判断
    if(argv[argc-1][mystrlen(argv[argc-1]) - 1] == '/' || argv[argc-1][0] == '-'){
      argc++;        //stdinした場合もしてない場合と同じで扱うため
      check_stdin ++;  //stdinした印
    }
  }else{//引数ないのでstdinをpする
    argc++; 
    check_stdin++;
  }
  int num_file = 1;
  for(int i = 1; i<argc-2;i++){
    if(argv[i+1][0] != '-' && fopen(argv[i+1],"r") != NULL){
      num_file++;
    }
  }
  int num_p = 0;//何回pしたか
  int num_u = 0;//何回uしたか
  char **options;//どんなオプションがきたかを格納する配列
  int max_option = (argc -2 ) * 2;
  options = (char**)malloc(sizeof(char*) * max_option);
  int num_options = 0; //optionsのインデックス
  for(int i = 1; i < argc-num_file; i++){//どのような処理があるかをoptionsに格納し、エラーなら弾く
    if(mystrcmp(argv[i],"-p") == 0){//pオプション
      if(num_p != 0){//一度pしている場合
        printf("usage:ERROR(-p can be used once)\n");
        freeoptions(options,num_options,0);
        return 0;
      }
      if(i+1 >= argc - num_file){//引数ない場合、間順
        Options(options,&num_options,2,"p");
        Options(options,&num_options,2,"1");
        num_p ++;
      }else{
        if(mystrcmp(argv[i+1],"0") == 0){//全順
          Options(options,&num_options,2,"p");
          Options(options,&num_options,2,"0");
          num_p ++;
          i++;
        }else if(mystrcmp(argv[i+1],"1") == 0){//間順
          Options(options,&num_options,2,"p");
          Options(options,&num_options,2,"1");
          num_p ++;
          i++;
        }else if(mystrcmp(argv[i+1],"2") == 0){//後順
          Options(options,&num_options,2,"p");
          Options(options,&num_options,2,"2");
          num_p ++;
          i++;
        }else if(argv[i+1][0] == '-' || argv[i+1][mystrlen(argv[i+1]) - 1] == '/'){//間順、次が他のオプションの場合
          Options(options,&num_options,2,"p");
          Options(options,&num_options,2,"1");
          num_p ++;
        }else{//エラー
          printf("usage:ERROR(incorrect -p format follow -p [0,1,2,NULL])\n");
          freeoptions(options,num_options,0);
          return 0;
        }
      }
    }
    else if(mystrcmp(argv[i],"-s") == 0){//sオプション
      if(i+1 >= argc - num_file){//引数ない
        printf("usage:ERROR(incorrect -s format follow -s /match/replace/)\n");
        freeoptions(options,num_options,0);
        return 0;
      }
      if(argv[i+1][0] == '/'){//引数を格納
        char *match,*replace;
        int slash_start = find_str(argv[i+1],"/",1);
        if(slash_start == -1){//slashがない場合
          printf("usage:ERROR(incorrect -s format follow -s /match/replace/)\n");
          freeoptions(options,num_options,0);
          return 0;
        }
        match = (char*)malloc(sizeof(char) * slash_start);
        mystrnmcpy(match,argv[i+1],1,slash_start-1);//matchを格納
        int slash_start_new = find_str(argv[i+1],"/",slash_start+1);
        if(slash_start_new == -1){//slashがない場合
          printf("usage:ERROR(incorrect -s format follow -s /match/replace/)\n");
          freeoptions(options,num_options,0);
          free(match);
          return 0;
        }
        replace = (char*)malloc(sizeof(char) * slash_start_new - slash_start);
        mystrnmcpy(replace,argv[i+1],slash_start+1,slash_start_new - slash_start-1);//replaceを格納
        Options(options,&num_options,2,"s");
        Options(options,&num_options,mystrlen(match)+1,match);
        Options(options,&num_options,mystrlen(replace)+1,replace);
        free(match);
        free(replace);
      }else{//形と合わないのでエラー
        printf("usage:ERROR(incorrect -s format follow -s /match/replace/)\n");
        freeoptions(options,num_options,0);
        return 0;
      }
      i++;
    }
    else if(mystrcmp(argv[i],"-u") == 0){//uオプション
      if(num_u != 0){//uが初めてではない
        printf("usage:ERROR(-u can be used once)\n");
        freeoptions(options,num_options,0);
        return 0;
      }
      Options(options,&num_options,2,"u");
      num_u ++;
    }
    else if(mystrcmp(argv[i],"-r") == 0){//rオプション
      if(i+1 >= argc - num_file){//引数ない
        printf("usage:ERROR(incorrect -r format follow -r /removematch/delall/)\n");
        freeoptions(options,num_options,0);
        return 0;
      }else{
        if(argv[i+1][0] == '/'){
          char* removematch,*delall;
          int slash_start = find_str(argv[i+1],"/",1);
          if(slash_start == -1){//slashない
            printf("usage:ERROR(incorrect -r format follow -r /removematch/delall/)\n");
            freeoptions(options,num_options,0);
            return 0;
          }
          removematch = (char*)malloc(sizeof(char) * slash_start);
          mystrnmcpy(removematch,argv[i+1],1,slash_start-1);//matchを格納
          int slash_start_new = find_str(argv[i+1],"/",slash_start+1);
          if(slash_start_new == -1){//slashない
            printf("usage:ERROR(incorrect -r format follow -r /removematch/delall/)\n");
            freeoptions(options,num_options,0);
            free(removematch);
            return 0;
          }
          delall = (char*)malloc(sizeof(char) * slash_start_new - slash_start);
          mystrnmcpy(delall,argv[i+1],slash_start+1,slash_start_new - slash_start-1);//delallを格納
          Options(options,&num_options,2,"r");
          Options(options,&num_options,mystrlen(removematch)+1,removematch);
          Options(options,&num_options,mystrlen(delall)+1,delall);
          free(removematch);
          free(delall);
        }else{//形と合わない
          printf("usage:ERROR(incorrect -r format follow -r /removematch/delall/)\n");
          freeoptions(options,num_options,0);
          return 0;
        }
        i++;
      }
    }else{//それ以外のオプション
      printf("usage:ERROR(options are invalid)\n");
      freeoptions(options,num_options,0);
      return 0;
    }
  }
  char **str;
  if(arg >= 2){
    if(check_stdin != 0){//stdinする
      printf("---standard input---\n");
      str = stdintolist();
    }else{
      FILE *input;
        input = fopen(argv[argc-1],"r");
        if(input == NULL){
          printf("usage:ERROR(File is NULL(readfile))\n");
          fclose(input);
          freeoptions(options,num_options,0);
          return 0;
        }
      str = filetolist(input);//ファイルの単語を切り出す
      fclose(input);
      if(num_file != 1){
        for(int q = 0; q < num_file-1;q++){
          char **tmp_str;
          FILE *inpu;
          inpu = fopen(argv[argc+q-num_file],"r");
          if(input == NULL){
            printf("usage:ERROR(File is NULL(readfile))\n");
            fclose(input);
            freeoptions(options,num_options,0);
            return 0;
          }
          tmp_str = filetolist(inpu);//ファイルの単語を切り出す
          fclose(inpu);
          int a_len = 0;
          int b_len = 0;
          if(sizeof(str) != 0){
            a_len = sizeof(str)/sizeof(str[0]);
          }
          if(sizeof(tmp_str) != 0){
            b_len = sizeof(tmp_str)/sizeof(tmp_str[0]);
          }
          str =cat_list(str,tmp_str,a_len,b_len);
        }
      }
    }
  }else{//stdinする
    printf("---standard input---\n");
    str = stdintolist();
  }
  int num_str = 1;//単語数
  if(str[0] == NULL){//単語がなかった場合
    printf("usage:ERROR(no word in file)\n");
    free(str[0]);
    free(str);
    freeoptions(options,num_options,0);
    return 0;
  }
  while(str[num_str] != NULL){
    num_str++;
  }
  BinSTreeNode *rootNode = createNode(str[0]);
  for(int i = 1;i < num_str;i++){//二分木の作成
    addNode(rootNode,createNode(str[i]));
  }
  for(int i = 0;i < num_str; i++){
    free(str[i]);
  }
  if(argc == 2){//引数がないからpする
    printf("---BinSTree---\n");
    printTree(rootNode,1);
    free(str);
    clearBinSTree(rootNode);
    free(options);
    return 0;
  }
  free(str);
  int is0pri,is1pri,is2pri;
  is0pri = 0;
  is1pri = 0;
  is2pri = 0;
  int up = 0;
  for(int k = 0; k < num_options; k++){//実際に関数を呼び出す
    if(mystrcmp(options[k],"p") == 0){//pオプション
      free(options[k]);
      k++;
      if(mystrcmp(options[k],"0") == 0){//全順
        is0pri =1;
      }else if(mystrcmp(options[k],"1") == 0){//間順
        is1pri=1;
      }else{//後順
        is2pri=1;
      }
      free(options[k]);
      }else if(mystrcmp(options[k],"s") == 0){//sオプション
      
      free(options[k]);
      int space_CHECK = mystrcmp("",options[k+2]);//置換するものが何もなかった場合
      int Num = countNode(rootNode);
      int tmpo = substString(rootNode,options[k+1],options[k+2]);
      sortBinSTree(rootNode);
        if(space_CHECK == 0){
          removeNode(rootNode," ",0);
        }
      free(options[k+1]);
      free(options[k+2]);
      k = k+2;
      if(space_CHECK == 0 && mystrcmp(rootNode->word,"") == 0 && Num == tmpo){//何で置換するのが何もなく、全部置換された場合
        printf("There is no node\n");
        clearBinSTree(rootNode);
        freeoptions(options,num_options,k+1);
        return 0;
      }
    }else if(mystrcmp(options[k],"u") == 0){//uオプション
      free(options[k]);
      up =1;
    }else if(mystrcmp(options[k],"r") == 0){//rオプション
      free(options[k]);
      if(mystrcmp(options[k+2],"0") == 0){
       removeNode(rootNode,options[k+1],0);
      }else{
        removeNode(rootNode,options[k+1],1);
      }
      free(options[k+1]);
      free(options[k+2]);
      k = k+2;
      if(mystrcmp(rootNode->word,"") == 0){//空になっていた場合
        printf("There is no node\n");
        clearBinSTree(rootNode);
        freeoptions(options,num_options,k+1);
        return 0;
      }
    }
  }
  if(up == 1){
     printf("---BinSTree---\n");
     singleNode(rootNode);
  }else if(is0pri == 1){//全順
        printf("---BinSTree---\n");
        printTree(rootNode,0);
      }else if(is1pri == 1){//間順
        printf("---BinSTree---\n");
        printTree(rootNode,1);
   }else if(is2pri == 1){//後順
        printf("---BinSTree---\n");
        printTree(rootNode,2);
   }else{
       printf("---BinSTree---\n");
       printTree(rootNode,1);
       }
  free(options);
  clearBinSTree(rootNode);
  return 0;
}
