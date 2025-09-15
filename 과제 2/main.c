#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct Node {
    char data;
    struct Node* left;  
    struct Node* right;
} Node;

Node* createNode(char data) {
    Node* n = (Node*)malloc(sizeof(Node));
    n->data = data;
    n->left = n->right = NULL;
    return n;
}

Node* parse(char** str) {
    while (**str && isspace(**str)) (*str)++;
    if (**str != '(') return NULL;
    (*str)++; 

    while (**str && isspace(**str)) (*str)++;
    if (!**str) return NULL;

    Node* root = createNode(**str);
    (*str)++;

    Node* lastChild = NULL;

    while (**str) {
        while (**str && isspace(**str)) (*str)++;
        if (**str == '(') {
            Node* child = parse(str);
            if (!root->left) root->left = child;
            else lastChild->right = child;
            lastChild = child;
        }
        else if (**str == ')') {
            (*str)++;
            return root;
        }
        else {
           
            Node* child = createNode(**str);
            (*str)++;
            if (!root->left) root->left = child;
            else lastChild->right = child;
            lastChild = child;
        }
    }
    return root;
}

int height(Node* root) {
    if (!root) return -1;
    int maxH = -1;
    for (Node* c = root->left; c; c = c->right) {
        int h = height(c);
        if (h > maxH) maxH = h;
    }
    return maxH + 1;
}

int countNodes(Node* root) {
    if (!root) return 0;
    int cnt = 1;
    for (Node* c = root->left; c; c = c->right) cnt += countNodes(c);
    return cnt;
}

int countLeaves(Node* root) {
    if (!root) return 0;
    if (!root->left) return 1;
    int cnt = 0;
    for (Node* c = root->left; c; c = c->right) cnt += countLeaves(c);
    return cnt;
}

int main() {
    char input[1000];
    fgets(input, sizeof(input), stdin);

    char* p = input;
    Node* root = parse(&p);

    printf("%d, %d, %d\n", height(root), countNodes(root), countLeaves(root));
    return 0;
}
