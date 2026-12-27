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

adrNode deleteBST(adrNode root, string kode) {
    if (root == NULL) return NULL;
    if (kode < root->info->kodeBeasiswa) {
        root->left = deleteBST(root->left, kode);
    } else if (kode > root->info->kodeBeasiswa) {
        root->right = deleteBST(root->right, kode);
    } else if (root->left == NULL || root->right == NULL) {   // 0 atau 1 anak
        adrNode anak = (root->left != NULL) ? root->left : root->right;
        delete root;
        return anak;
    } else {                                                  // 2 anak
        adrNode s = root->right;
        while (s->left != NULL) s = s->left;                  // successor
        root->info = s->info;
        root->right = deleteBST(root->right, s->info->kodeBeasiswa);
    }
    return root;
}
