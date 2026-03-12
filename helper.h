#ifndef HELPER_H
#define HELPER_H

#include"tree.h"

int H_Color(Tree_t*node);

void H_RotateLeft(Tree_t **Node);

void H_RotateRight(Tree_t **node);

Tree_t *H_Search(Tree_t *root, int data);

Tree_t *H_Find_Min(Tree_t *root);

Tree_t *H_Find_Max(Tree_t *root);

#endif