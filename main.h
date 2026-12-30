#ifndef MAIN
#define MAIN

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#define SUCCESS 0
#define FAILURE -1
#define RED 0
#define BLACK 1

typedef struct tree_node
{
    int data;
    int color;
    struct tree_node* left;
    struct tree_node* right, *parent;
}Tree_t;

// Function Prototypes

void  display_tree(Tree_t*root);
int insert_BST(Tree_t** root,int data);
void insert_fix(Tree_t **root, Tree_t *new);
void rotate_left(Tree_t **root, Tree_t *new);
void rotate_right(Tree_t **root, Tree_t *new);
int delete_BST(Tree_t **root, int data);
void delete_fix(Tree_t **root, Tree_t *new, Tree_t *prev, int is_left);
Tree_t *find_minimum(Tree_t *first);
Tree_t *find_max(Tree_t *first);
void transplant(Tree_t **root, Tree_t *first, Tree_t *temp);
int search_BST(Tree_t*root,int data);


#endif