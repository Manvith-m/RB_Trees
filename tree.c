/**
 * Copyright 2026 Manvith
 */

#include"tree.h"
#include"helper.h"

int RB_insert(Tree_t **root, int data)
{
    

    Tree_t *NewNode = malloc(sizeof(Tree_t));
    if(NewNode == NULL){
        printf("Memory Allocation Failed,\n");
        return FAILURE;
    }
    NewNode->left = NULL;
    NewNode->right = NULL;
    NewNode->parent = NULL;
    NewNode->data = data;
    // printf("Enter the colour of node : ( 1 -> RED     | 0 ->  BLACK \n)");
    // scanf("%d",&(NewNode->colour));
    NewNode->colour = RED; // 1 is red --- 0 is black


    // if tree is empty insert at root and return
    if(*root == NULL)
    {
        *root = NewNode;
        NewNode->colour = BLACK;
        return SUCCESS;
    }

    // else traverse and insert
    Tree_t *temp = *root;
    Tree_t *parent = NULL;
    int dir_flag = 0, rootFlag = 0;
    parent = temp;

    while(temp)
    {
        parent = temp;

        if(data < temp->data)
        {
            dir_flag = 1;
            temp = temp->left;
        }
        else if(data > temp->data)
        {
            dir_flag = 0;
            temp = temp->right;
        }
        else{
            return DUPLICATE;
        }
    }

    if(dir_flag == 0) parent->right = NewNode;
    else parent->left = NewNode;

    NewNode->parent = parent;


    while((NewNode != *root) && ((NewNode->parent)->colour == RED))
    {
        if((NewNode->parent) == (((NewNode->parent)->parent)->left))
        {
            if(((NewNode->parent)->colour == RED) && ( (((NewNode->parent)->parent)->right) != NULL  && ((((NewNode->parent)->parent)->right)->colour == RED) ))
            {
                ((NewNode->parent)->parent)->colour = RED;
                (NewNode->parent)->colour = BLACK;
                (((NewNode->parent)->parent)->right)->colour = BLACK;
                NewNode = ((NewNode->parent)->parent);
            }
            else{

                // check if the target node is the right child of the parent node
                printf("debug : here\n");
                if((NewNode) == (NewNode->parent)->right)
                {
                    NewNode = NewNode->parent;
                    H_RotateLeft(&NewNode);
                }

                // swap colours of parent and grandparent and rotate right
                // parent colour
                    (NewNode->parent)->colour = BLACK;
                
                // grandparent colour
                    ((NewNode->parent)->parent)->colour = RED;
                    
                // rotate right at grandparent
                if((NewNode->parent)->parent = *root)
                {
                    *root = NewNode->parent;
                }
                H_RotateRight(&((NewNode->parent)->parent));
                
                break;
            }
            
        }
        else
        {
            if(((NewNode->parent)->colour == RED) && ((((NewNode->parent)->parent)->left) != NULL && ((((NewNode->parent)->parent)->left)->colour == RED)))
            {
                ((NewNode->parent)->parent)->colour = RED;
                (NewNode->parent)->colour = BLACK;
                (((NewNode->parent)->parent)->left)->colour = BLACK;
                NewNode = ((NewNode->parent)->parent);
            }
            else{

                // check if the target node is the left child of parent node
                if((NewNode) == (NewNode->parent)->left)
                {
                    NewNode = NewNode->parent;
                    H_RotateRight(&NewNode);
                }

                // swap colours of parent and grandparent and rotate right
                // parent colour
                    (NewNode->parent)->colour = BLACK;
                    
                // grandparent colour
                    ((NewNode->parent)->parent)->colour = RED;


                // Rotate left at grandparent
                if((NewNode->parent)->parent = *root)
                {
                    *root = NewNode->parent;
                }
                H_RotateLeft(&((NewNode->parent)->parent));
                break;
            }
            
        }

    }

    if((*root)->colour == RED) (*root)->colour = BLACK;
    return SUCCESS;
    
}

int RB_Delete(Tree_t **root, int data)
{
    Tree_t *temp = *root;
    Tree_t *Dnode = NULL;
    int DB_Flag = 0;

    Tree_t *trgt_Node = H_Search(*root, data);
    
    if(trgt_Node == NULL) 
        return NOELEMENT;
    // instead of deleting the trgt node, replace data and delete the Successor node     
    if(trgt_Node->left == NULL && trgt_Node->right == NULL)
        Dnode = trgt_Node;
    else{
        {
        Dnode = H_Find_Min(trgt_Node->right);
        if(Dnode == NULL)
            Dnode = H_Find_Max(trgt_Node->left);
        trgt_Node->data = Dnode->data;
    }
    }

    if(Dnode->colour == RED) // if the successor is a red node
    {
        // The chances of a red successor having a black or red child are low to none , as it may violate RD_Tree rules
        if(Dnode->left == NULL && Dnode->right == NULL) // Successor is a red leaf node
        {
            printf("Here\n");
            if(Dnode == (Dnode->parent)->left)
                (Dnode->parent)->left = NULL;
            else
                (Dnode->parent)->right = NULL;
            free(Dnode);
            return SUCCESS;
        }
        
    }else{ // The found successor node is black
        Tree_t *X_node = Dnode->right;
        
        // A black successor node can have either a red child or (Black or Nill child)

        // CASE 4 : In this case the node to be deleted has one red child successor
        if(H_Color(X_node) == RED)
        {
            if(Dnode == (Dnode->parent)->left)
                (Dnode->parent)->left = X_node;
            else
                (Dnode->parent)->right = X_node;
            
            X_node->parent = Dnode->parent;
            X_node->colour = BLACK;
            free(Dnode);
            return SUCCESS;            
        }
        else{ // if the successor node has one black child 
            // remove the Z and replace it the double node
            int dir_Flag = 0;
            Tree_t *Parent = Dnode->parent;
            Tree_t *Sibling = NULL;
            if(Dnode == (Dnode->parent)->left)
            {
                (Dnode->parent)->left = X_node;
                Sibling = Parent->right;
                if(X_node != NULL)
                {
                    X_node->parent = Dnode->parent;
                }
                DB_Flag = 1;
                free(Dnode);
            }
            else
            {
                (Dnode->parent)->right = X_node;
                Sibling = Parent->left;
                if(X_node != NULL)
                    X_node->parent = Dnode->parent;
                DB_Flag = 1;
                free(Dnode);
                dir_Flag = 1;
            }

            while ((X_node != *root) && DB_Flag == 1)
            {
                if(X_node)
                {
                    Parent = X_node->parent;
                    if(X_node == Parent->right)
                    {   
                        Sibling = Parent->left;
                        dir_Flag = 1;
                    }                        
                    else
                    {
                        Sibling = Parent->right;
                        dir_Flag = 0;
                    }                        
                }
                
                if(!dir_Flag) // DB is on the left of it's parent node
                {
                    // Case : DB's sibling is black and has black children
                    if((H_Color(Sibling) == BLACK) && ((H_Color(Sibling ? Sibling->left : NULL) == BLACK) && (H_Color(Sibling ? Sibling->right : NULL) == BLACK)))
                    {
                        if(H_Color(Parent) == RED)
                        {
                            // Swap Colours of Sibling and Parent 
                            Parent->colour = BLACK;
                            Sibling->colour = RED;
                            // Remove DB
                            DB_Flag = 0;
                        }
                        // DB's parent is black
                        else{
                            // update sibling colour to red
                            Sibling->colour = RED;
                            // move the db upto parent
                            X_node = Parent;
                        }   
                    }
                    // Case : DB's Sibling is red and has black children
                    else if((H_Color(Sibling) == RED) && ((H_Color(Sibling ? Sibling->left : NULL) == BLACK) && (H_Color(Sibling ? Sibling->right : NULL) == BLACK)))
                    {
                        // swap sibling's and parent's colours
                        Sibling->colour = BLACK;
                        Parent->colour = RED;
                        // rotate right parent's node towards the db
                        if(Parent == *root)
                            H_RotateLeft(root);
                        else if(Parent == (Parent->parent)->left)
                            H_RotateLeft(&((Parent->parent)->left));
                        else if(Parent == (Parent->parent)->right)
                            H_RotateLeft(&((Parent->parent)->right));
                        // update sibling
                        Sibling = Parent->right;
                    }
                    // Case : DB's Sibling is Black and has far black and near red child
                    else if((H_Color(Sibling) == BLACK) && ((H_Color(Sibling ? Sibling->left : NULL) == RED) && (H_Color(Sibling ? Sibling->right : NULL) == BLACK)))
                    {
                        // swap colours of sibling and it's red child
                        Sibling->colour = RED;
                        (Sibling->left)->colour = BLACK;
                        // rotate away from DB
                        Tree_t **Sib = &(Parent->right);
                        H_RotateRight(Sib);
                        Sibling = Parent->right;
                    }
                    // Case : DB's Sibling is Black and has far red and near black child
                    else if((H_Color(Sibling) == BLACK) && ((H_Color(Sibling ? Sibling->left : NULL) == BLACK) && (H_Color(Sibling ? Sibling->right : NULL) == RED)))
                    {
                        // make sibling red child black
                        (Sibling->right)->colour = BLACK;
                        // swap DB's parent and sibling's colours
                        Sibling->colour = Parent->colour;
                        Parent->colour = BLACK;
                        // Rotate at DB's parent towards DB
                        if(Parent == *root)
                            H_RotateLeft(root);
                        else if(Parent == (Parent->parent)->left)
                            H_RotateLeft(&((Parent->parent)->left));
                        else if(Parent == (Parent->parent)->right)
                            H_RotateLeft(&((Parent->parent)->right));
                        // Remove DB
                        DB_Flag = 0;
                    }
                }
                else // DB is on the right of it's parent node
                {
                    // Case : DB's sibling is black and has black children
                    if((H_Color(Sibling) == BLACK) && ((H_Color(Sibling ? Sibling->left : NULL) == BLACK) && (H_Color(Sibling ? Sibling->right : NULL) == BLACK)))
                    {
                        // DB's parent is red
                        if(H_Color(Parent) == RED)
                        {
                            // Swap Colours of Sibling and Parent 
                            Parent->colour = BLACK;
                            Sibling->colour = RED;
                            // Remove DB
                            DB_Flag = 0;
                        }
                        // DB's parent is black
                        else{
                            // update sibling colour to red
                            Sibling->colour = RED;
                            // move the db upto parent
                            X_node = Parent;
                        }
                    }
                    // Case : DB's Sibling is red and has black children
                    else if((H_Color(Sibling) == RED) && ((H_Color(Sibling ? Sibling->left : NULL) == BLACK) && (H_Color(Sibling ? Sibling->right : NULL) == BLACK)))
                    {
                        // swap sibling's and parent's colours
                        Sibling->colour = BLACK;
                        Parent->colour = RED;
                        // rotate right parent's node towards the db
                        if(Parent == *root)
                            H_RotateRight(root);
                        else if(Parent == (Parent->parent)->left)
                            H_RotateRight(&((Parent->parent)->left));
                        else if(Parent == (Parent->parent)->right)
                            H_RotateRight(&((Parent->parent)->right));   
                        // update sibling
                        Sibling = Parent->left;
                    }
                    // Case : DB's Sibling is Black and has far black and near red child
                    else if((H_Color(Sibling) == BLACK) && ((H_Color(Sibling ? Sibling->right : NULL) == RED) && (H_Color(Sibling ? Sibling->left : NULL) == BLACK)))
                    {
                        // swap colours of sibling and it's red child
                        Sibling->colour = RED;
                        (Sibling->right)->colour = BLACK;
                        // rotate away from DB
                        Tree_t **Sib = &(Parent->left);
                        H_RotateLeft(Sib);
                        Sibling = Parent->left;
                    }
                    // Case : DB's Sibling is Black and has far red and near black child
                    else if((H_Color(Sibling) == BLACK) && ((H_Color(Sibling ? Sibling->right : NULL) == BLACK) && (H_Color(Sibling ? Sibling->left : NULL) == RED)))
                    {
                        // make sibling red child black
                        (Sibling->left)->colour = BLACK;
                        // swap DB's parent and sibling's colours
                        Sibling->colour = Parent->colour;
                        Parent->colour = BLACK;
                        // Rotate at DB's parent towards DB
                        if(Parent == *root)
                            H_RotateRight(root);
                        else if(Parent == (Parent->parent)->left)
                            H_RotateRight(&((Parent->parent)->left));
                        else if(Parent == (Parent->parent)->right)
                            H_RotateRight(&((Parent->parent)->right));    
                        // Remove DB
                        DB_Flag = 0;
                    }
                }
            }
            
            (*root)->colour = BLACK;
            DB_Flag = 0;
            
        }

    }
}

int RB_display(Tree_t *root)
{
/* Function to print the data in in order printing */
    if(root == NULL)
        return SUCCESS;
    RB_display(root->left);
    printf("(%d - %d)",root->data, root->colour);
    RB_display(root->right);
}

void RB_display_2D(Tree_t *root, int space)
{
    if(root == NULL) return;
    space = space + GLOBAL_SPACE;
    RB_display_2D(root->right, space);
    printf("\n");
    for(int i = GLOBAL_SPACE; i < space; i++)
        printf(" ");
    printf("(%d-%d)",root->data,root->colour);
    RB_display_2D(root->left, space);

}

void RB_Delete_Tree(Tree_t **root)
{
    if(*root == NULL) return SUCCESS;
    postorder(&((*root)->left));
    postorder(&((*root)->right));
    free(*root)
}