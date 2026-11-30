#include "header.h"

void createList(listParent *L){
	L->first = NULL;
}

int isEmpty(listParent *L){
	return L->first==NULL;
}

int isEmptyProp(listParent *L){
	addressParent p=L->first;
	addressChild c;
	int count=0;
	
	while(p!=NULL){
		c=p->firstChild;
		if(c!=NULL) count++;
		p=p->nextParent;
	}
	return count;
}

addressParent allocateParent(int NIP, string nama, string noTelp){
	addressParent temp;
	temp=malloc(sizeof(pNode));
	temp->NIP=NIP;
	strcpy(temp->nama,nama);
	strcpy(temp->noTelp,noTelp);
	temp->nextParent=NULL;
	temp->firstChild=NULL;
	temp->totalJual=0;
	
	return temp;
}

void insertFirstParent(listParent *L, addressParent p){
	p->nextParent=L->first;
	L->first=p;
	printf("\n\t[+] Sales Berhasil ditambahkan");
}

void insertLastParent(listParent *L, addressParent p){
	addressParent last;
	if(isEmpty(L)){
		insertFirstParent(L,p);
	}else{
		last=L->first;
		while(last->nextParent!=NULL){
			last=last->nextParent;
		}
		last->nextParent=p;
		printf("\n\t[+] Sales Berhasil ditambahkan");
	}
}

int countChild(addressParent p){
    int n = 0;
    addressChild c = p->firstChild;
    while(c != NULL){
        n++;
        c = c->nextChild;
    }
    return n;
}

addressParent findParent(listParent *L, int findP){
	addressParent  p=L->first;
	
	while(p!=NULL){
		if(p->NIP==findP){
			return p;
		}
		p=p->nextParent;
	}
	return NULL;
}

void printSales(listParent *L){
	addressParent p=L->first;
	int n=1;
	while(p!=NULL){
		printf("\n[Sales - %d]",n);
		printf("\nNIP: %d",p->NIP);
		printf("\nNama: %s",p->nama);
		printf("\nNomor Telepon: %s",p->noTelp);
		printf("\nTotal Jual: Rp.%.2f",p->totalJual);
		printf("\n\n");
		p=p->nextParent;
		n++;
	}
}

addressParent findMinParent(listParent *L){
	addressParent p = L->first;
	addressParent minP = NULL;
	int min = 0;

	while(p != NULL){
		int n = countChild(p);
		if(minP == NULL || n < min){
			minP = p;
			min = n;
		}
		p = p->nextParent;
	}
	return minP;
}

void deleteAtParent(listParent *L, addressParent resign){
	// kalau resign satu-satunya sales dan masih punya properti, tidak ada penerima
	if(resign->firstChild != NULL && resign->nextParent == NULL && L->first == resign){
		printf("\n\t[!] Tidak ada sales lain untuk menerima properti");
		return;
	}

	// lepaskan sales dari list lebih dulu, supaya tidak terpilih sebagai penerima
	if(L->first == resign){
		L->first = resign->nextParent;
	}else{
		addressParent prev = L->first;
		while(prev->nextParent != resign){
			prev = prev->nextParent;
		}
		prev->nextParent = resign->nextParent;
	}
	resign->nextParent = NULL;

	// pindahkan properti satu per satu ke sales dengan properti paling sedikit
	addressChild c = resign->firstChild;
	while(c != NULL){
		addressChild next = c->nextChild;      // simpan sebelum diputus
		addressParent target = findMinParent(L);

		c->nextChild = NULL;                   // c akan jadi node terakhir
		c->parent = target;

		if(target->firstChild == NULL){
			target->firstChild = c;
		}else{
			addressChild last = target->firstChild;
			while(last->nextChild != NULL){
				last = last->nextChild;
			}
			last->nextChild = c;
		}

		printf("\n\t[~] Properti %d dialihkan ke sales %s", c->noProp, target->nama);
		c = next;
	}
	resign->firstChild = NULL;

	printf("\n\t[-] Sales %s berhasil dihapus", resign->nama);
	free(resign);
}

addressChild allocateChild(int noProp, string jenis, string alamat, double harga){
	addressChild temp;
	temp=malloc(sizeof(cNode));
	temp->noProp=noProp;
	strcpy(temp->jenis,jenis);
	strcpy(temp->alamat,alamat);
	temp->harga=harga;
	temp->nextChild=NULL;
	temp->parent=NULL;
	return temp;
}

void insertFirstChild(addressParent p, addressChild c){
	c->nextChild=p->firstChild;
	c->parent=p;
	p->firstChild=c;
	printf("\n\t[+] Properti Berhasil ditambahkan");
	printf("\n\t[+] Properti akan diurus oleh sales %s", p->nama);	
}

void insertLastChild(listParent *L, addressChild c){
	int min = 0;
	addressParent p;
	addressParent insert = NULL;
	p=L->first;
	while(p!=NULL){
		int n = countChild(p);
		if(insert==NULL || n<min){
			insert=p;
			min=n;
		}
		p=p->nextParent;
	}
	
	if(insert==NULL) insert=L->first;
	
	if(insert->firstChild==NULL){
		insertFirstChild(insert,c);
	}else{
		addressChild last;
		last = insert->firstChild;
		while(last->nextChild!=NULL){
			last=last->nextChild;
		}
		last->nextChild=c;
		c->parent=insert;
		printf("\n\t[+] Properti Berhasil ditambahkan");
		printf("\n\t[+] Properti akan diurus oleh sales %s", insert->nama);
	}
}

addressChild findChild(listParent *L, int findC){
	addressChild search;
	addressParent p=L->first;
	
	while(p!=NULL){
		search = p->firstChild;
		while(search!=NULL){
			if(search->noProp==findC){
				return search;
			}
			search=search->nextChild;
		}
		p=p->nextParent;
	}
	return NULL;
}

void printChild(addressParent p){
	addressChild c=p->firstChild;
	int n=1;
	
	printf("\n\n\t[PROPERTI RUMAH SALES '%s']",p->nama);
	if(c==NULL){
		printf("\n\t-");
	}else{
		while(c!=NULL){
			if(strcmpi(c->jenis,"rumah")==0){
				printf("\n\t[Properti - %d]", n);
				printf("\n\tNomor Properti: %d",c->noProp);
				printf("\n\tJenis Properti: %s",c->jenis);
				printf("\n\tAlamat Properti: %s",c->alamat);
				printf("\n\tHarga Properti: Rp%.2lf",c->harga);
			}
			n++;
			c=c->nextChild;
		}
	}
	
	c=p->firstChild;
	n=1;
	printf("\n\n\t[PROPERTI TANAH SALES '%s']",p->nama);
	if(c==NULL){
		printf("\n\t-");
	}else{
		while(c!=NULL){
			if(strcmpi(c->jenis,"tanah")==0){
				printf("\n\t[Properti - %d]", n);
				printf("\n\tNomor Properti: %d",c->noProp);
				printf("\n\tJenis Properti: %s",c->jenis);
				printf("\n\tAlamat Properti: %s",c->alamat);
				printf("\n\tHarga Properti: Rp%.2lf",c->harga);
			}
			n++;
			c=c->nextChild;
		}
	}
}

void printAll(listParent *L){
	addressParent p=L->first;
	int n=1;
	
	while(p!=NULL){
		printf("\n[Sales - %d]",n);
		printf("\nNIP: %d",p->NIP);
		printf("\nNama: %s",p->nama);
		printf("\nNomor Telepon: %s",p->noTelp);
		printf("\nTotal Jual: Rp.%.2lf",p->totalJual);
		printChild(p);
		printf("\n\n\n");
		p=p->nextParent;
	}
}

void deleteAtChild(listParent *L, int findC){
	addressChild hapus = findChild(L, findC);
	if(hapus == NULL){
		printf("\n\n[!] Properti Tidak ditemukan");
		return;
	}

	addressParent parent = hapus->parent;

	if(parent->firstChild == hapus){
		parent->firstChild = hapus->nextChild;
	}else{
		addressChild prev = parent->firstChild;
		while(prev->nextChild != hapus){
			prev = prev->nextChild;
		}
		prev->nextChild = hapus->nextChild;
	}

	parent->totalJual += hapus->harga;
	printf("\n[~] Berhasil menjual properti %s dengan nomor properti %d", hapus->jenis, hapus->noProp);
	free(hapus);
}

void countProp(listParent *L){
	addressParent p=L->first;
	addressChild c;
	int countRumah=0,countTanah=0;
	
	while(p!=NULL){
		c=p->firstChild;
		while(c!=NULL){
			if(strcmpi(c->jenis,"rumah")==0){
				countRumah++;
			}else{
				countTanah++;
			}
			c=c->nextChild;
		}
		p=p->nextParent;
	}
	printf("\nJumah Properti Rumah: %d", countRumah);
	printf("\nJumah Properti Tanah: %d", countTanah);
}
