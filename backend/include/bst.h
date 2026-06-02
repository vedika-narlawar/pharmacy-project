#ifndef BST_H
#define BST_H

typedef struct BSTNode {
    char batch_id[20];
    char medicine_name[50];
    int quantity;
    char expiry_date[11];
    struct BSTNode* left;
    struct BSTNode* right;
} BSTNode;

typedef struct BST {
    BSTNode* root;
} BST;

// Function declarations
void bst_init(BST* tree);
BSTNode* bst_create_node(const char* batch_id, const char* medicine_name, 
                        int quantity, const char* expiry_date);
BSTNode* bst_insert_node(BSTNode* root, BSTNode* new_node);
void bst_insert(BST* tree, const char* batch_id, const char* medicine_name, 
               int quantity, const char* expiry_date);
BSTNode* bst_search(BSTNode* root, const char* batch_id);
void bst_inorder(BSTNode* root);
void bst_display(BST* tree);
void bst_free(BSTNode* root);

#endif