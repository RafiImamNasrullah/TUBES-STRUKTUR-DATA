#ifndef BST_H
#define BST_H

#include <string>
#include "beasiswa.h"
using namespace std;

// BST: node menyimpan pointer ke data Beasiswa yang sama dengan di MLL
struct NodeBST;
typedef NodeBST* adrNode;

struct NodeBST {
    adrBeasiswa info;
    adrNode left;
    adrNode right;
};

void    createBST(adrNode &root);
adrNode alokasiNode(adrBeasiswa b);
adrNode insertBST(adrNode root, adrBeasiswa b);
adrNode searchBST(adrNode root, string kode);
void    inOrder(adrNode root);

adrNode deleteBST(adrNode root, string kode);

#endif
