#include "bst.h"
#include <iostream>
using namespace std;

void createBST(adrNode &root) { root = NULL; }

adrNode alokasiNode(adrBeasiswa b) {
    adrNode n = new NodeBST;
    n->info = b;
    n->left = NULL;
    n->right = NULL;
    return n;
}

adrNode insertBST(adrNode root, adrBeasiswa b) {
    if (root == NULL) return alokasiNode(b);
    if (b->kodeBeasiswa < root->info->kodeBeasiswa)
        root->left = insertBST(root->left, b);
    else if (b->kodeBeasiswa > root->info->kodeBeasiswa)
        root->right = insertBST(root->right, b);
    return root;
}

adrNode searchBST(adrNode root, string kode) {
    if (root == NULL || root->info->kodeBeasiswa == kode) return root;
    if (kode < root->info->kodeBeasiswa) return searchBST(root->left, kode);
    return searchBST(root->right, kode);
}

void inOrder(adrNode root) {
    if (root == NULL) return;
    inOrder(root->left);
    cout << root->info->kodeBeasiswa << " ";
    inOrder(root->right);
}
