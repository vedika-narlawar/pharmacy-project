#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/bst.h"

void bst_init(BST* tree) {
    tree->root = NULL;
}

BSTNode* bst_create_node(const char* batch_id, const char* medicine_name, 
                        int quantity, const char* expiry_date) {
    BSTNode* node = (BSTNode*)malloc(sizeof(BSTNode));
    if (!node) {
        printf("Memory allocation failed!\n");
        return NULL;
    }
    
    strcpy(node->batch_id, batch_id);
    strcpy(node->medicine_name, medicine_name);
    node->quantity = quantity;
    strcpy(node->expiry_date, expiry_date);
    node->left = NULL;
    node->right = NULL;
    return node;
}

BSTNode* bst_insert_node(BSTNode* root, BSTNode* new_node) {
    if (root == NULL) {
        return new_node;
    }
    
    if (strcmp(new_node->batch_id, root->batch_id) < 0) {
        root->left = bst_insert_node(root->left, new_node);
    } else if (strcmp(new_node->batch_id, root->batch_id) > 0) {
        root->right = bst_insert_node(root->right, new_node);
    }
    
    return root;
}

void bst_insert(BST* tree, const char* batch_id, const char* medicine_name, 
               int quantity, const char* expiry_date) {
    BSTNode* new_node = bst_create_node(batch_id, medicine_name, quantity, expiry_date);
    if (new_node) {
        tree->root = bst_insert_node(tree->root, new_node);
    }
}

BSTNode* bst_search(BSTNode* root, const char* batch_id) {
    if (root == NULL) {
        return NULL;
    }
    
    int cmp = strcmp(batch_id, root->batch_id);
    if (cmp == 0) {
        return root;
    } else if (cmp < 0) {
        return bst_search(root->left, batch_id);
    } else {
        return bst_search(root->right, batch_id);
    }
}

void bst_inorder(BSTNode* root) {
    if (root != NULL) {
        bst_inorder(root->left);
        printf("%-15s %-25s %-10d %-12s\n",
               root->batch_id,
               root->medicine_name,
               root->quantity,
               root->expiry_date);
        bst_inorder(root->right);
    }
}

void bst_display(BST* tree) {
    if (tree->root == NULL) {
        printf("BST is empty.\n");
        return;
    }
    
    printf("\n=== SORTED MEDICINE LIST (BST) ===\n");
    printf("%-15s %-25s %-10s %-12s\n", "Batch ID", "Medicine", "Quantity", "Expiry");
    printf("--------------------------------------------------------------------\n");
    bst_inorder(tree->root);
}

void bst_free(BSTNode* root) {
    if (root != NULL) {
        bst_free(root->left);
        bst_free(root->right);
        free(root);
    }
}