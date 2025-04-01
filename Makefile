PROG = pjt
# OBJSに実行に必要なオブジェクトファイルを追加
OBJS = pjt_new.o createNode.o addNode.o printTree.o substString.o sortBinSTree.o clearBinSTree.o mystrcpy.o mystrcmp.o mystrsubst.o mystrlen.o mystrnmcmp.o countNode.o listTree.o find_space.o mystrnmcpy.o count_space.o chomp.o filetolist.o find_str.o stdintolist.o removeNode.o singleNode.o freeoptions.o Options.o cat_list.o
CC = gcc
CFLAGS = -Wall -O0 -g
LDFLAGS = -lm
.PHONY: all
all: $(PROG)

.SUFFIXES: .o.c
.c.o:
	$(CC) $(CFLAGS) -c $<
$(PROG): $(OBJS)
	$(CC) -o $@ $^ $(LDFLAGS)
.PHONY: clean
clean:
	rm -f $(PROG) $(OBJS)
