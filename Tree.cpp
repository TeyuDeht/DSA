// Tree.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
struct Node {
    int data;
    Node* lp;
    Node* rp;
};
Node* createNode(int value) {
    Node* temp = (Node*)malloc(sizeof(Node));
    temp->data = value;
    temp->lp = NULL;
    temp->rp = NULL;
    return temp;
}
//hma khoi tao cay
void initBTree(Node** root) {
    *root = NULL;
}
//ham dung cay nhi phan
void insertBTree(Node** root,int* arr, int i, int n){
    //i la chi so ptu mang duoc chen vao cay
    //n la so ptu cua mang
    if (i < n) {
        *root = createNode(arr[i]);
        insertBTree(&(*root)->lp,arr, 2 * i + 1, n);
        insertBTree(&(*root)->rp,arr, 2 * i + 2, n);
    }
}
//theo thu tu truoc
void hienThiTruoc(Node* root) {
    if (root == NULL)
        return;
    printf("%d ", root->data);
    hienThiTruoc(root->lp);
    hienThiTruoc(root->rp);
}
//theo thu tu giua
void hienThiGiua(Node* root) {
    if (root == NULL)
        return;
    hienThiGiua(root->lp);
    printf("%d ", root->data);
    hienThiGiua(root->rp);
}
//theo thu tu sau
void hienThiSau(Node* root) {
    if (root == NULL)
        return;
    hienThiSau(root->lp);
    hienThiSau(root->rp);
    printf("%d ", root->data);
}
// tinh tong cac phan tu tren cay
int tinhTong(Node* root) {
    if (root == NULL)
        return 0;
    return root->data + tinhTong(root->lp) + tinhTong(root->rp);
}
// tinh chieu cao cua cay (cay rong co chieu cao 0)
int chieuCao(Node* root) {
    if (root == NULL)
        return 0;
    int hl = chieuCao(root->lp);
    int hr = chieuCao(root->rp);
    return 1 + (hl > hr ? hl : hr);
}
// giai phong bo nho cay
void huyCay(Node* root) {
    if (root == NULL)
        return;
    huyCay(root->lp);
    huyCay(root->rp);
    free(root);
}
int main()
{
    Node* bTree = NULL;
    initBTree(&bTree);

    int a[7] = { 11, 2, 3, 1, 4, 9, 10 };
    insertBTree(&bTree, a, 0, 7);

    printf("Duyet truoc : ");
    hienThiTruoc(bTree);
    printf("\n");

    printf("Duyet giua  : ");
    hienThiGiua(bTree);
    printf("\n");

    printf("Duyet sau   : ");
    hienThiSau(bTree);
    printf("\n");

    printf("Tong cac phan tu: %d\n", tinhTong(bTree));
    printf("Chieu cao cua cay: %d\n", chieuCao(bTree));

    huyCay(bTree);
    return 0;
}