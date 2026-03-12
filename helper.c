/**
 * Copyright 2026 Manvith
 */

#include"helper.h"

void H_RotateLeft(Tree_t **Node)
{
    
    Tree_t *CurrNode = (*Node);
    Tree_t *parent = (*Node)->parent;
    Tree_t *sibling = (*Node)->right;
    
    if(sibling == NULL) return; /// if sibling is NULL return

    if(parent == NULL) // if the given node is a root node
    {
        (*Node) = sibling; // update root
        sibling->parent = NULL; 
    }
    else
    {
        sibling->parent = parent; 
        if(parent->left == CurrNode)
            parent->left = sibling;
        else
            parent->right = sibling;
    }

    if(sibling->left != NULL) // create connection between sibling's child and current node
        (sibling->left)->parent = CurrNode;
    CurrNode->right = sibling->left;

    sibling->left = CurrNode; // create connection between sibling and current Node
    CurrNode->parent = sibling;

}

void H_RotateRight(Tree_t **Node)
{
    Tree_t *CurrNode = *Node;
    Tree_t *parent = ((*Node)->parent);
    Tree_t *sibling = ((*Node)->left);

    if(sibling == NULL) return;

    if(parent == NULL) // if the given node is a root node
    {
        (*Node) = sibling; // update the root node
        sibling->parent = NULL;
    }
    else{
        sibling->parent = CurrNode->parent; // create connection between sibling and parent
        if(parent->left == CurrNode)
            parent->left = sibling;
        else
            parent->right = sibling;
    }

    if(sibling->right != NULL) //  make connection btwn sibling's child and current node
        (sibling->right)->parent = CurrNode;
    
    CurrNode->left = sibling->right;

    CurrNode->parent = sibling; // update connection between current node and sibling
    sibling->right = CurrNode;
        
}

Tree_t *H_Search(Tree_t *root, int data)
{
    Tree_t *temp = root;

    while(temp != NULL)
    {
        if(data < temp->data)
            temp = temp->left;
        else if(data > temp->data)
            temp = temp->right;
        else
            return temp;
    }
    return NULL;
}

Tree_t *H_Find_Min(Tree_t *root)
{
    Tree_t *temp = root;
    if(temp == NULL)
        return NULL;
    if(temp->left == NULL)
        return temp;

    while(temp->left != NULL)
    {
        temp = temp->left;
    }
    return temp;
}

Tree_t *H_Find_Max(Tree_t *root)
{
    Tree_t *temp = root;
    
    if(temp == NULL)
        return NULL;
    if(temp->right == NULL)
        return temp;

    while(temp->right != NULL)
    {
        temp = temp->right;
    }
    return temp;

}

int H_Color(Tree_t*node)
{
    if(node == NULL) return BLACK;
    if(node->colour == RED) return RED;
    else return BLACK;
}
