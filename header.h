#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>

typedef char string[255];

typedef struct cNode* addressChild;
typedef struct pNode* addressParent;

typedef struct cNode{
	int noProp;
	string jenis;
	string alamat;
	double harga;
	addressChild nextChild;
	addressParent parent;
}cNode;

typedef struct pNode{
	int NIP;
	string nama;
	string noTelp;
	double totalJual;
	addressParent nextParent;
	addressChild firstChild;
}pNode;

typedef struct{
	addressParent first;
}listParent;

void createList(listParent *L);
int isEmpty(listParent *L);
int hasProperty(listParent *L);      // 1 jika minimal satu sales memegang properti
int isBlank(const char *s);          // 1 jika kosong / hanya spasi

addressParent allocateParent(int NIP, string Nama, string noTelp);
void insertFirstParent(listParent *L, addressParent p);
void insertLastParent(listParent *L, addressParent p);
int countChild(addressParent p);
addressParent findParent(listParent *L, int findP);
void printSales(listParent *L);
addressParent findMinParent(listParent *L);
void deleteAtParent(listParent *L, addressParent resign);

addressChild allocateChild(int noProp, string jenis, string alamat, double harga);
void insertFirstChild(addressParent p, addressChild c);
void tambahChild(addressParent p, addressChild c);
void insertLastChild(listParent *L, addressChild c);
addressChild findChild(listParent *L, int findC);
void printChildrenOfType(addressParent p, string jenis, string label);
void printChild(addressParent p);
void deleteAtChild(listParent *L, int findC);

void countProp(listParent *L);
