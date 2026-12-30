#include"main.h"
 
// Function definition to print Tree in INORDER
void display_tree(Tree_t*root)
{
    if(root == NULL )
        return;
    display_tree(root->left);
    printf("(%d)--(%s) ",root->data,root->color == 1?"Black->1":"Red->0");
    display_tree(root->right);
}

// Function definition for to perform Insert operation
int insert_BST(Tree_t **root, int data)
{
    // creating node and insert element
    Tree_t *new = malloc(sizeof(Tree_t));
    new->data = data; 
    new->color = RED;
    new->left = new->right = new->parent = NULL;

    Tree_t *prev = NULL, *first = *root;
    while (first != NULL) 
    {
        prev = first;
        if (data < first->data) 
            first = first->left;
        else if (data > first->data) 
            first = first->right;
        else { 
            free(new); 
            return FAILURE; 
        }
    }
    new->parent = prev;
    if (prev == NULL) 
        *root = new;
    else if (data < prev->data) 
        prev->left = new;
    else 
        prev->right = new;
    printf("\nTree before Balancing : \n--------------------------\n");
    display_tree(*root);
    printf("\n");
    insert_fix(root, new);           
    return SUCCESS;
}

// Function definition for balance the the tree after insert
void insert_fix(Tree_t **root, Tree_t *new)
{
    while (new->parent && new->parent->color == RED)
    {
        Tree_t *first = new->parent;       
        Tree_t *prev  = first->parent;      

        if (first == prev->left)             
        {
            Tree_t *uncle = prev->right;     

            if (uncle && uncle->color == RED)  
            {
                first->color = BLACK;
                uncle->color  = BLACK;
                prev->color  = RED;
                new = prev;                
            }
            else                            
            {
                if (new == first->right)     
                {
                    new   = first;
                    rotate_left(root, new);
                    first = new->parent;
                    prev  = first->parent;
                }
                first->color = BLACK;        
                prev->color  = RED;
                rotate_right(root, prev);
            }
        }
        else                              
        {
            Tree_t *uncle = prev->left;     

            if (uncle && uncle->color == RED)  
            {
                first->color = BLACK;
                uncle->color  = BLACK;
                prev->color  = RED;
                new = prev;
            }
            else                             
            {
                if (new == first->left)     
                {
                    new   = first;
                    rotate_right(root, new);
                    first = new->parent;
                    prev  = first->parent;
                }
                first->color = BLACK;        
                prev->color  = RED;
                rotate_left(root, prev);
            }
        }
    }
    (*root)->color = BLACK;
}

// Function definition to perform rotate left
void rotate_left(Tree_t **root, Tree_t *new)
{
    Tree_t *y = new->right;          
    Tree_t *temp = y->left;         
    new->right = temp;                
    if (temp != NULL)
        temp->parent = new;

    y->parent = new->parent;        
    if (new->parent == NULL)
        *root = y;                 
    else if (new == new->parent->left)
        new->parent->left = y;
    else
        new->parent->right = y;

    y->left = new;                    
    new->parent = y;
}

// Function definition to perform rotate right
void rotate_right(Tree_t **root, Tree_t *new)
{
    Tree_t *x = new->left;           
    Tree_t *temp = x->right;        

    new->left = temp;              
    if (temp != NULL)
        temp->parent = new;

    x->parent = new->parent;         
    if (new->parent == NULL)
        *root = x;                  
    else if (new == new->parent->left)
        new->parent->left = x;
    else
        new->parent->right = x;

    x->right = new;                  
    new->parent = x;
}

// Find minimum node in a subtree 
Tree_t *find_minimum(Tree_t *root)
{
    if (root == NULL)
        return NULL;
    while (root->left != NULL)
        root = root->left;
    return root;
}

// Replace subtree rooted at first with subtree rooted at temp 
void transplant(Tree_t **root, Tree_t *first, Tree_t *temp)
{
    if (first->parent == NULL)
        *root = temp;
    else if (first == first->parent->left)
        first->parent->left = temp;
    else
        first->parent->right = temp;

    if (temp != NULL)
        temp->parent = first->parent;
}

// Function definition for delete element
int delete_BST(Tree_t **root, int data)
{
    if (*root == NULL)
        return FAILURE;

    Tree_t *new = *root;
    while (new != NULL && new->data != data)
    {
        if (data < new->data) new = new->left;
        else                  new = new->right;
    }
    if (new == NULL)
        return FAILURE;

    Tree_t *temp = new;
    Tree_t *first = NULL;
    int temp_original_color = temp->color;
    Tree_t *first_parent = NULL;
    int is_left = 0;

    if (new->left == NULL)
    {
        first = new->right;
        first_parent = new->parent;
        is_left = (first_parent != NULL && first_parent->left == new);
        transplant(root, new, new->right);
    }
    else if (new->right == NULL)
    {
        first = new->left;
        first_parent = new->parent;
        is_left = (first_parent != NULL && first_parent->left == new);
        transplant(root, new, new->left);
    }
    else
    {
        temp = find_minimum(new->right);
        temp_original_color = temp->color;
        first = temp->right;

        if (temp->parent == new)
        {
            first_parent = temp;
            is_left = 0; // first is right child of temp
            if (first != NULL)
                first->parent = temp;
        }
        else
        {
            first_parent = temp->parent;
            is_left = (first_parent != NULL && first_parent->left == temp);
            transplant(root, temp, temp->right);
            temp->right = new->right;
            if (temp->right != NULL)
                temp->right->parent = temp;
        }

        transplant(root, new, temp);
        temp->left = new->left;
        if (temp->left != NULL)
            temp->left->parent = temp;
        temp->color = new->color;
    }

    free(new);

    if (temp_original_color == BLACK)
        delete_fix(root, first, first_parent, is_left);

    return SUCCESS;
}

void delete_fix(Tree_t **root, Tree_t *new, Tree_t *prev, int is_left)
{
    while (new != *root && (new == NULL || new->color == BLACK))
    {
        if (prev == NULL) break;

        if (is_left) // Explicitly check the side
        {
            Tree_t *temp = prev->right;
            if (temp != NULL && temp->color == RED)
            {
                temp->color = BLACK;
                prev->color = RED;
                rotate_left(root, prev);
                temp = prev->right;
            }

            if (temp == NULL || ((temp->left == NULL || temp->left->color == BLACK) && (temp->right == NULL || temp->right->color == BLACK)))
            {
                if (temp != NULL) temp->color = RED;
                new = prev;
                prev = new->parent;
                is_left = (prev != NULL && prev->left == new); // Update for next iteration
            }
            else
            {
                if (temp->right == NULL || temp->right->color == BLACK)
                {
                    if (temp->left != NULL) temp->left->color = BLACK;
                    temp->color = RED;
                    rotate_right(root, temp);
                    temp = prev->right;
                }
                temp->color = prev->color;
                prev->color = BLACK;
                if (temp->right != NULL) temp->right->color = BLACK;
                rotate_left(root, prev);
                new = *root;
                break;
            }
        }
        else // Right side case
        {
            Tree_t *temp = prev->left;
            if (temp != NULL && temp->color == RED)
            {
                temp->color = BLACK;
                prev->color = RED;
                rotate_right(root, prev);
                temp = prev->left;
            }

            if (temp == NULL || ((temp->left == NULL || temp->left->color == BLACK) && (temp->right == NULL || temp->right->color == BLACK)))
            {
                if (temp != NULL) temp->color = RED;
                new = prev;
                prev = new->parent;
                is_left = (prev != NULL && prev->left == new); // Update for next iteration
            }
            else
            {
                if (temp->left == NULL || temp->left->color == BLACK)
                {
                    if (temp->right != NULL) temp->right->color = BLACK;
                    temp->color = RED;
                    rotate_left(root, temp);
                    temp = prev->left;
                }
                temp->color = prev->color;
                prev->color = BLACK;
                if (temp->left != NULL) temp->left->color = BLACK;
                rotate_right(root, prev);
                new = *root;
                break;
            }
        }
    }
    if (new != NULL) new->color = BLACK;
}
// Function definition for search element 
int search_BST(Tree_t*root,int data)
{
    while(root != NULL)
    {
        if(root->data == data)
            return SUCCESS;
        else if( root->data > data)
            root=root->left;
        else if(root->data < data)
            root=root->right;
    }   
    return FAILURE;
}

// Function definition for to find Maximum element
Tree_t*find_max(Tree_t*root)
{
    if (root == NULL)
        return NULL;
    while (root->right != NULL)
        root = root->right;
    return root;
}