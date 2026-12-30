/*
   Project    : Red-Black Tree
   Author     : Vangimalla Naveen Kumar Reddy
   Batch ID   : 26015_092
   Language   : C

   DESCRIPTION
   -----------
         A menu-driven C program that implements a Red-Black Tree — a self-balancing Binary Search Tree. 
    Every insert and delete restores the red-black properties through recoloring and rotation, keeping 
    height at O(log n). Nodes are colored RED or BLACK, and every operation is demonstrated through an interactive 
    menu that prints the tree before and after balancing.

   Node colors: RED (0)  BLACK (1)

   -----------------------------------------------------------------------------
   BUILD
   -----------------------------------------------------------------------------

       $ make          # compiles main.c and fun.c, links to a.out
       $ make clean    # removes object files and a.out

       Makefile:
            ./a.out: main.o fun.o 
                gcc main.o fun.o 
            main.o:	main.c
                gcc -c main.c
            fun.o:	fun.c
                gcc -c fun.c 

   -----------------------------------------------------------------------------
   USAGE
   -----------------------------------------------------------------------------

       $ ./a.out

   Menu:
       1  INSERT              insert a new key and rebalance
       2  DELETE              delete a key and rebalance
       3  SEARCH              look up a key
       4  FIND MINIMUM        leftmost node
       5  DELETE MINIMUM      remove the smallest key
       6  FIND MAXIMUM        rightmost node
       7  DELETE MAXIMUM      remove the largest key
       8  DISPLAY BST         in-order traversal with colors
       9  EXIT                confirm and quit

   -----------------------------------------------------------------------------
   SAMPLE OUTPUT
   -----------------------------------------------------------------------------

   $ ./a.out

       ===========================================     RED BLACK TREE      =====================================

       1. Insert
       2. Delet
       3. Search
       4. Find Minimum
       5. Delete Minimum
       6. Find Maximum
       7. Delete Maximum
       8. Display BST
       9. Exit
       ----------
       Enter the Choise : 1

       Enter the element : 10
       Tree before Balancing :
       (10)--(Red->0)

       Tree after insert & balance:
       (10)--(Black->1)

       Do u want to Continue(y/n) : y

       Enter the element : 20
       Tree before Balancing :
       (10)--(Black->1) (20)--(Red->0)

       Tree after insert & balance:
       (10)--(Black->1) (20)--(Red->0)

       Do u want to Continue(y/n) : y

       Enter the element : 30
       Tree before Balancing :
       (10)--(Black->1) (20)--(Red->0) (30)--(Red->0)

       Tree after insert & balance:
       (10)--(Red->0) (20)--(Black->1) (30)--(Red->0)

       Do u want to Continue(y/n) : n

   Menu : 8  → Display
       (10)--(Red->0) (20)--(Black->1) (30)--(Red->0)

   Menu : 3  → Search
       Enter Element to search : 20
       The Element - '20' Found...

   Menu : 4  → Find Minimum
       The Minimum Element in Tree is : 10

   Menu : 6  → Find Maximum
       The Maximum Element in Tree is : 30

   Menu : 2  → Delete
       Enter the Element to delete : 20
       Element deleted Successfully...
       Tree after delete:
       (10)--(Black->1) (30)--(Black->1)

   Menu : 5  → Delete Minimum
       The element deleted Successfully...

   Menu : 7  → Delete Maximum
       The element deleted Successfully...

   Menu : 9  → Exit
       Conform to exit (Y/N) : y

       Program Terminated Successfully.......

   $ make clean
       rm -f main.o fun.o a.out

   -----------------------------------------------------------------------------
   ERRORS / EDGE CASES HANDLED
   -----------------------------------------------------------------------------

       - Empty tree        : "List is Empty..." for display, min, max, delete
       - Duplicate insert  : rejected with FAILURE, node freed
       - Missing delete    : "Element Not Found..."
       - Invalid menu      : "Choose a Valid Option....."
       - Exit confirmation : Y/N prompt before quitting

   -----------------------------------------------------------------------------
   FILES
   -----------------------------------------------------------------------------

       makefile - build rules (CC, CFLAGS, TARGET, OBJ, all, clean)
       main.c   - menu, user input, calls tree operations
       fun.c    - insert_BST, insert_fix, delete_BST, delete_fix,
                  rotate_left, rotate_right, transplant,
                  find_minimum, find_max, search_BST, display_tree
       main.h   - Tree_t struct, color macros, prototypes
 
*/
#include "main.h"
 
int main()
{
    // Decleration Root
    Tree_t*root=NULL;
    int op=0, data;
    printf("\n===========================================     RED BLACK TREE      =====================================\n\n");
    do{
        printf("\n1. Insert\n2. Delet\n3. Search\n4. Find Minimum\n5. Delete Minimum\n6. Find Maximum\n7. Delete Maximum\n8. Display BST\n9. Exit\n----------\nEnter the Choise : ");
        scanf("%d",&op);
        switch(op)
        {
            // Function call for Insert Operation
            case 1: char y;
                do{
                    printf("\nEnter the element : ");
                    scanf("%d",&data);
                    if (insert_BST(&root, data) == FAILURE) {
                        printf("Error to insert element..\n");
                    } 
                    else {
                        printf("\nTree after insert & balance:\n--------------------------\n");
                        display_tree(root);
                        printf("\n");
                    }
                    printf("\nDo u want to Continue(y/n) : ");
                    scanf(" %c",&y);
                    
                }while(y == 'y' || y == 'Y');
            break;
            // Function Call for Delete operation
            case 2:
                    printf("Enter the Element to delete : ");
                    scanf("%d", &data);
                    if (delete_BST(&root, data) == FAILURE)
                        printf("Element Not Found...\n");
                    else {
                        printf("Element deleted Successfully...\n");
                        printf("Tree after delete:\n");
                        display_tree(root);
                        printf("\n");
                    } 
            break;
            // Function Call for Search Operation
            case 3:
                printf("Enter Element to search : ");
                scanf("%d",&data);
                if(search_BST(root,data) == SUCCESS)
                {
                    printf("The Element - \'%d\' Found...\n",data);
                }
                else
                    printf("The Element - \'%d\' NOT Found...\n",data);
            break;
            // Function Call for Find Minimum element
            case 4: if (find_minimum(root) == NULL)
                        printf("List is Empty..\n");
                    else
                        printf("The Minimum Element in Tree is : %d\n",(find_minimum(root))->data);
            break;
            // Function call to perform delete minimum element 
            case 5:if(root == NULL){
                        printf("List is Empty...\n");
                        break;
                        }
                    if( delete_BST(&root,find_minimum(root)->data) == SUCCESS)
                        printf("The element deleted Successfully...\n");
                    else
                        printf("Error to deleted  Minimum element...\n");
            break;
            // Function call for Maximim element
            case 6: if (find_max(root) == NULL)
                        printf("List is Empty..\n");
                    else
                        printf("The Maximum Element in Tree is : %d\n", find_max(root)->data);
            break;
            // Function call to perform delete maximum element
            case 7: if(root == NULL){
                        printf("List is Empty...\n");
                        break;
                        }
                    if(delete_BST(&root,find_max(root)->data) == SUCCESS)
                        printf("The element deleted Successfully...\n");
                    else
                        printf("Error to deleted  Maximum element...\n");
            break;
            // Function call to perform Print tree elements
            case 8: if(root==NULL){
                        printf("List is Empty....\n");
                        break;
                    }
                    display_tree(root);
                    printf("\n");
                break;
            case 9: char ans;
                printf("Conform to exit (Y/N) : ");
                scanf(" %c",&ans);
                if(ans =='Y' || ans =='y')
                    break;
                else{
                    printf("Program Termination Cancalled..\n"); 
                    op=-1;
                }
            break;
            default: printf("Choose a Valid Option.....\n");
        }
    }while(op != 9);

    printf("\n\nProgram Terminated Successfully.......\n\n");

    return 0;
}