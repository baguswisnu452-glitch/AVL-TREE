#include <stdio.h>
#include <stdlib.h>

#define check_height(node) ((node==NULL)?0:node->height)
#define max(a,b) (((a)>(b))?a:b)
#define update_height(node) (1+max(check_height((node)->left),check_height((node)->right)))
#define is_leaf(node) ((node->right==NULL&&node->left==NULL)?1:0)

typedef struct Node {
    int height;
    int value;
    struct Node *left;
    struct Node *right;
} Node;

Node *root = NULL;

void ll(Node *node) {
    Node *child_1 = node->left;
    Node *child_2 = child_1->left;
    Node *new_node = (Node*)malloc(sizeof(Node));
    new_node->left = child_1->right;
    new_node->right = node->right;
    new_node->height = update_height(new_node);
    new_node->value = node->value;
    node->left = child_2;
    node->right = new_node;
    node->height = update_height(node);
    node->value = child_1->value;
    free(child_1);
}

void rr(Node *node) {
    Node *child_1 = node->right;
    Node *child_2 = child_1->right;
    Node *new_node = (Node*)malloc(sizeof(Node));
    new_node->right = child_1->left;
    new_node->left = node->left;
    new_node->height = update_height(new_node);
    new_node->value = node->value;
    node->right = child_2;
    node->left = new_node;
    node->height = update_height(node);
    node->value = child_1->value;
    free(child_1);
}

void lr(Node *node) {
    Node *child_1 = node->left;
    Node *child_2 = child_1->right;
    Node *new_node = (Node*)malloc(sizeof(Node));
    new_node->value = child_1->value;
    new_node->left = child_1->left;
    new_node->right = child_2->left;
    new_node->height = update_height(new_node);
    child_1->left = new_node;
    child_1->right = child_2->right;
    child_1->value = child_2->value;
    child_1->height = update_height(child_1);
    free(child_2);
    ll(node);
}   

void rl(Node *node) {
    Node *child_1 = node->right;
    Node *child_2 = child_1->left;
    Node *new_node = (Node*)malloc(sizeof(Node));
    new_node->value = child_1->value;
    new_node->right = child_1->right;
    new_node->left = child_2->right;
    new_node->height = update_height(new_node);
    child_1->right = new_node;
    child_1->left = child_2->left;
    child_1->value = child_2->value;
    child_1->height = update_height(child_1);
    free(child_2);
    rr(node);
}

void balance(Node *node) {
    int L = check_height(node->left);
    int R = check_height(node->right);
    int BF = L-R;
    int l,r,bf;
    if (BF>1) {
        l = check_height(node->left->left);
        r = check_height(node->left->right);
        if (r>l) {
            lr(node);
        } else {
            ll(node);
        }
    } else if (BF<-1) {
        l = check_height(node->right->left);
        r = check_height(node->right->right);
        if (r>=l) { // rr
            rr(node);
        } else if (l>r) {
            rl(node);
        }
    } else {
        node->height = 1+max(L,R);
    }
}

void insert(int *value, Node **node) {
    if (*node == NULL) {
        *node = (Node*)malloc(sizeof(Node));
        (*node)->height = 1;
        (*node)->left = NULL;
        (*node)->right = NULL;
        (*node)->value = *value;
        return;
    }

    if (*value < (*node)->value) insert(value, &((*node)->left));
    else if (*value > (*node)->value) insert(value, &((*node)->right));
    else return;

    balance(*node);
    return;
}

int search(int value) {
    if (root == NULL) {
        return -1;
    } else {
        Node *node = root;
        while (1) {
            if (value < node->value) {
                if (node->left == NULL) {
                    return -1;
                } else {
                    node = node->left;
                }
            } else if (value == node->value) {
                return node->height;
            } else if (value > node->value) {
                if (node->right == NULL) {
                    return -1;
                } else {
                    node = node->right;
                }
            }
        }
    }
}

int findSuccessor(Node *node) {
    if (node->left == NULL) {
        return node->value;
    }

    int res = findSuccessor(node->left);

    if (node->left->left == NULL) {
        Node *temp = node->left;
        node->left = node->left->right;
        free(temp);
    }
    balance(node);

    return res;
}

void delete(int *value, Node *node) {
    if (node == NULL) {
        printf("The value %d not found!\n",*value);
        return;
    }

    if ((node->left != NULL && is_leaf(node->left) && node->left->value == *value) || (node->right != NULL && is_leaf(node->right) && node->right->value == *value)) {
        (node->left->value==*value)?(free(node->left),node->left=NULL):(free(node->right),node->right=NULL);
    } 
    else if (*value < node->value) delete(value, node->left);
    else if (*value > node->value) delete(value, node->right);
    else {
        if (node->right->left == NULL) {
            node->value = node->right->value;
            Node *temp = node->right;
            node->right = node->right->right;
            free(temp);
        } else {
            int node_value = findSuccessor(node->right);
            node->value = node_value;
        }
    }
    balance(node);
    return;
}

void show(Node *node) {
    if (node == NULL) {
        return;
    }

    show(node->left);
    printf("(val: %d, height: %d) ", node->value, node->height);
    show(node->right);
}

void quit(Node *node) {
    if (node == NULL) {
        return;
    }

    quit(node->left);
    quit(node->right);
    free(node);
}

void menu() {
    printf("-- AVL Tree --\n");
    printf("[1] Insert\n");
    printf("[2] Search\n");
    printf("[3] Delete\n");
    printf("[4] Show\n");
    printf("[5] Quit\n");
}

signed main() {
    int running = 1;

    while (running) {
        menu();
        int pilihan;
        do {
            printf("Enter your choice (1-5): ");
            scanf(" %d", &pilihan);
        } while (running < 1 || running > 5);

        int value;
        switch (pilihan) {
            case 1:
                printf("Enter new value: ");
                scanf(" %d", &value);
                insert(&value, &root);
                break;
            case 2:
                printf("Enter value to search: ");
                scanf(" %d", &value);
                int result = search(value);
                if (result == -1) {
                    printf("The value %d not found!\n", value);
                } else {
                    printf("Value %d found at height %d\n", value, result);
                }
                break;
            case 3:
                printf("Enter value to delete: ");
                scanf(" %d", &value);
                delete(&value, root);
                break;
            case 4:
                printf("Infix: ");
                show(root);
                printf("\n");
                break;
            case 5:
                quit(root);
                running = 0;
                break;
        }
    }

    return 0;
}