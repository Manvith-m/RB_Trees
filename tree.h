#ifndef TREE_H
#define TREE_H

#include<stdio.h>
#include<stdlib.h>


#define SUCCESS 1
#define FAILURE 0

#define DUPLICATE -1
#define NOELEMENT   2


#define O_INSERT   1
#define O_DISPLAY  2

#define RED 1
#define BLACK 0

#define GLOBAL_SPACE 5

typedef struct node{
    int data;
    struct node *left;
    struct node *right;
    int colour;
    struct node *parent;
}Tree_t;

int RB_insert(Tree_t **root, int data);

int RB_Delete(Tree_t **root, int data);

int RB_display(Tree_t *root);

void RB_display_2D(Tree_t *root, int space);

void RB_Delete_Tree(Tree_t **root);

#endif