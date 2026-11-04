// Dequy.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <cstdio>
#include <cstring>
using namespace std;

//tinh giai thua bang de quy
long long tinhGiaiThua(int n) {
    long long gt = 1;
    if (n == 0)
        return 1;
    gt = n * tinhGiaiThua(n - 1);
    return gt;
}

//xac dinh so Fibonacci thu n trong day
int fib(int n) {
    if (n <= 2)
        return 1;
    return fib(n - 1) + fib(n - 2);
}

void thapHN(int n, char a, char b, char c) {
    if (n == 1)
        printf("\n%c ---> %c", a, b);
    else {
        thapHN(n - 1, a, c, b);
        thapHN(1, a, b, c);
        thapHN(n - 1, c, b, a);
    }
}
int tong(int n) {
    if (n == 0)
        return 0;
    return n + tong(n - 1);
}
int tongMang(int a[], int n) {
    if (n == 0)
        return 0;
    return a[n - 1] + tongMang(a, n - 1);
}
int timMin(int a[], int l, int r) {
    if (l == r)
        return a[l];
    int mid = (l + r) / 2;
    int minTrai = timMin(a, l, mid);
    int minPhai = timMin(a, mid + 1, r);
    return (minTrai < minPhai) ? minTrai : minPhai;
}
int ucln(int a, int b) {
    if (b == 0)
        return a;
    return ucln(b, a % b);
}
int tongChuSo(int n) {
    if (n == 0)
        return 0;
    return n % 10 + tongChuSo(n / 10);
}
void daoChuoi(char s[], int l, int r) {
    if (l >= r)
        return;
    char tmp = s[l];
    s[l] = s[r];
    s[r] = tmp;
    daoChuoi(s, l + 1, r - 1);
}
long long toHop(int n, int k) {
    if (k == 0 || k == n)
        return 1;
    return toHop(n - 1, k - 1) + toHop(n - 1, k);
}

int main()
{
    printf("Giai thua 5 = %lld\n", tinhGiaiThua(5));
    printf("Fibonacci thu 4 = %d\n", fib(4));
    thapHN(3, 'A', 'B', 'C');
    printf("\n\n2. Tong 1..10 = %d\n", tong(10));
    int a[] = { 7, 3, 9, 1, 5, 8 };
    int n = sizeof(a) / sizeof(a[0]);
    printf("   Tong mang = %d\n", tongMang(a, n));
    printf("3. Min cua mang = %d\n", timMin(a, 0, n - 1));
    printf("   ucln(48, 18) = %d\n", ucln(48, 18));       
    printf("4. Tong chu so cua 12345 = %d\n", tongChuSo(12345)); 
    char s[] = "hello";
    daoChuoi(s, 0, (int)strlen(s) - 1);
    printf("5. Dao chuoi: %s\n", s);                        
    printf("6. C(5, 2) = %lld\n", toHop(5, 2));             
    return 0;
}
