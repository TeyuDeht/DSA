// TreeSearch.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
struct Node {
    int data;
    Node* lp;
    Node* rp;
};
Node* createNode(int value) {
    Node* temp = (Node*)malloc(sizeof(Node));
    //Node* temp=newNode
    temp->data = value;
    temp->lp = NULL;
    temp->rp = NULL;
    return temp;
}
void insertBST(Node** root, int value) {
    if (*root == NULL)
        *root = createNode(value);
    else {
        if (value < (*root)->data)
            insertBST(&(*root)->lp, value);
        else if (value > (*root)->data)
            insertBST(&(*root)->rp, value);
        else
            return;
    }
}
void hienThi(Node* root) {
    if (root == NULL)
        return;
    printf("%d ", root->data);
    hienThi(root->lp);
    hienThi(root->rp);
}
Node* searchNode(Node* root, int value) {
    if (root == NULL)
        return NULL;
    if (value < root->data)
        searchNode(root->lp, value);
    else if (value > root->data)
        searchNode(root->rp, value);
    else
        return root;
}
int tinhTong(Node* root) {
    if (root == NULL)
        return 0;
    return root->data + tinhTong(root->lp) + tinhTong(root->rp);
}
int chieuCao(Node* root) {
    if (root == NULL)
        return -1;
    int hl = chieuCao(root->lp);
    int hr = chieuCao(root->rp);
    if (hl > hr)
        return 1 + hl;
    else
        return 1 + hr;
}
//xoa
void xoaNodeMinRight(Node** root, int value) {
    if (*root == NULL)
        return;
    if (value < (*root)->data)
        xoaNodeMinRight(&(*root)->lp, value);
    else if (value > (*root)->data)
        xoaNodeMinRight(&(*root)->rp, value);
    else {
        Node* p = *root;
        if (p->lp == NULL) {            // 0 con hoặc chỉ có con phải
            *root = p->rp;
            free(p);
        }
        else if (p->rp == NULL) {       // chỉ có con trái
            *root = p->lp;
            free(p);
        }
        else {                          // có 2 con
            Node* minRight = p->rp;
            while (minRight->lp != NULL)
                minRight = minRight->lp;
            p->data = minRight->data;                 // thay giá trị
            xoaNodeMinRight(&p->rp, minRight->data);  // xóa node MinRight cũ
        }
    }
}

// xoa: node có 2 con -> thay bằng node lớn nhất của cây con bên trái (MaxLeft)
void xoaNodeMaxLeft(Node** root, int value) {
    if (*root == NULL)
        return;
    if (value < (*root)->data)
        xoaNodeMaxLeft(&(*root)->lp, value);
    else if (value > (*root)->data)
        xoaNodeMaxLeft(&(*root)->rp, value);
    else {
        Node* p = *root;
        if (p->lp == NULL) {
            *root = p->rp;
            free(p);
        }
        else if (p->rp == NULL) {
            *root = p->lp;
            free(p);
        }
        else {
            Node* maxLeft = p->lp;
            while (maxLeft->rp != NULL)
                maxLeft = maxLeft->rp;
            p->data = maxLeft->data;
            xoaNodeMaxLeft(&p->lp, maxLeft->data);
        }
    }
}

int main()
{
    int a[7] = { 15,13,2,29,8,16,1 };

    Node* bst = NULL;
    for (int i = 0;i < 7;i++)
        insertBST(&bst, a[i]);
    hienThi(bst);
    Node* temp = searchNode(bst, 8);
    printf("\n%d", temp->data);
    printf("\n%d", tinhTong(bst));
    printf("\n%d", chieuCao(bst));

    // Xóa bằng MinRight (xóa 13: có 2 con là 2 và ... )
    Node* t1 = NULL;
    for (int i = 0;i < 7;i++)
        insertBST(&t1, a[i]);
    xoaNodeMinRight(&t1, 15);   // node gốc có 2 con
    printf("\nSau khi xoa 15 (MinRight): ");
    hienThi(t1);

    // Xóa bằng MaxLeft
    Node* t2 = NULL;
    for (int i = 0;i < 7;i++)
        insertBST(&t2, a[i]);
    xoaNodeMaxLeft(&t2, 15);
    printf("\nSau khi xoa 15 (MaxLeft): ");
    hienThi(t2);
    printf("\n");
    return 0;
}