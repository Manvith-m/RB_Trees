/**
 * Copyright 2026 Manvith
 */

#include"tree.h"
#include"helper.h"


int main()
{

    // Initialise the tree with a null root
    Tree_t *root = NULL;
    Tree_t *Res = NULL;

    // result var to take result from the operation
    int result;

    // declare variables
    int option, data;

    while(1)
    {
        printf("\n\n1. insert RBT\n2. Display RBT\n3. RB_Search\n4. Find minimum\n5. Find maximum\n6. Delete Node\n7. Delete minimum\n8. Delete maximum\n9. Delete Tree\n");
        printf("Enter the option: \n");

        scanf("%d",&option);
        switch (option)
        {
        case 1:
            /* Reading the data from the user */
            printf("Enter the data to insert into the BST : \n");
            scanf("%d", &data);

            /* Calling the function to insert the element */
            if ((result = RB_insert(&root, data)) == DUPLICATE)
            {
                printf("INFO : Duplicate found\n");
            }
            else if (result == FAILURE)
            {
                printf("INFO : Node not created\n");
            }
            break;
        case 2:
            printf("%d \n", root->data);
            RB_display_2D(root, 0);
            break;
        case 3 :
            printf("Enter the data to search from the tree : \n");
            scanf("%d", &data);
            
            if((Res = H_Search(root, data)) == NULL)
            {
                printf("INFO : Element Not Found\n");
            }
            else{
                printf("INFO : Element -> %d Found in Tree", Res->data);
            }
            break;  
        case 4:
            Res = H_Find_Min(root);
            printf("INFO : Min Element -> %d \n", Res->data);
            break;
        case 5:
            Res = H_Find_Max(root);
            printf("INFO : Max Element -> %d \n", Res->data);
            break;
        case 6:
            printf("Enter the data to delete from the tree : \n");
            scanf("%d", &data);

            /* Calling the function to delete the element */
            if ((result = RB_Delete(&root, data)) == NOELEMENT)
            {
                printf("INFO : No ELEMENT found\n");
            }
            else if (result == FAILURE)
            {
                printf("INFO : Node not created\n");
            }
            break;
        case 7:
            printf("Deleting Minimum Value Node..\n");
            Tree_t *MinNode = H_Find_Min(root);
            RB_Delete(&root, MinNode->data);
            break;
        case 8:
            printf("Deleting Maximum Value Node..\n");
            Tree_t *MaxNode = H_Find_Max(root);
            RB_Delete(&root, MaxNode->data);
            break;
        case 9:
            printf("Deleting the tree..\n");
            RB_Delete_Tree(&root);
            break;
        default:
            break;
        }

    }
}