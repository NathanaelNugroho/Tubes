#include "header.h"

int main(void) {
	addressParent p;
	listParent L;
	int menu=-1,NIP,noProp,findP,findC;
	string nama,noTelp,jenis,alamat;
	double harga;
	
	createList(&L);
	
	while(menu!=0){
		system("cls");
		printf("\t[Real Estate XYZ]");
		printf("\n[1] Kontrak Sales");
		printf("\n[2] Input Properti");
		printf("\n[3] Jual Properti");
		printf("\n[4] Hapus Sales");
		printf("\n[5] Daftar Nama Sales");
		printf("\n[6] Daftar Properti per Sales");
		printf("\n[7] Jumlah Properti per Jenis");
		printf("\n[0] Keluar");
		printf("\n>>>");scanf("%d", &menu);
		
		switch(menu){
			case 1:{
				system("cls");
				printf("\t[Kontrak Sales]");
				NIP=0;
				printf("\n\nMasukkan NIP: ");scanf("%d",&NIP);
				if(NIP<=0){
					printf("\n\t[!] NIP Harus Berupa Angka Lebih Dari 0");
				}else if(findParent(&L,NIP)!=NULL){
					printf("\n\t[!] NIP Sudah Terdaftar");
				}else{
					do{
						printf("Masukkan Nama: ");fflush(stdin);gets(nama);
					}while(isBlank(nama));
					do{
						printf("Masukkan Nomor Telepon: ");fflush(stdin);gets(noTelp);
					}while(isBlank(noTelp));
					insertLastParent(&L,allocateParent(NIP,nama,noTelp));
				}
				break;
			}
			
			case 2:{
				if(isEmpty(&L)){
					printf("\n\t[!] Tidak Ada Sales");
				}else{
					system("cls");
					printf("\t[Input Properti]");
					noProp=0;
					printf("\n\nMasukkan nomor properti: ");scanf("%d",&noProp);
					if(noProp<=0){
						printf("\n\t[!] Nomor Properti Harus Berupa Angka Lebih Dari 0");
					}else if(findChild(&L,noProp)!=NULL){
						printf("\n\t[!] Nomor Properti Sudah Terdaftar");
					}else{
						// ulangi input sampai jenisnya tanah atau rumah
						do{
							printf("Masukkan jenis properti (tanah/rumah): ");fflush(stdin);gets(jenis);
						}while(strcmpi(jenis,"tanah")!=0 && strcmpi(jenis,"rumah")!=0);
						do{
							printf("Masukkan alamat properti: ");fflush(stdin);gets(alamat);
						}while(isBlank(alamat));
						
						harga=0;
						printf("Masukkan harga properti: ");scanf("%lf",&harga);
						if(harga<=0){
							printf("\n\t[!] Harga Harus Lebih Dari 0, Properti Tidak Disimpan");
						}else{
							insertLastChild(&L,allocateChild(noProp,jenis,alamat,harga));
						}
					}
				}
				break;
			}
			
			case 3:{
				if(isEmpty(&L)){
					printf("\n\t[!] Tidak Ada Sales");
				}else{
					if(!hasProperty(&L)){
						printf("\n\t[!] Tidak Ada Properti");
					}else{
						system("cls");
						printf("\t[JUAL PROPERTI]");
						printf("\n\nMasukkan nomor properti yang akan dijual: ");scanf("%d",&findC);
						deleteAtChild(&L,findC);
					}
				}
				break;
			}
			
			case 4:{
				if(isEmpty(&L)){
					printf("\n\t[!] Tidak Ada Sales");
				}else{
					printf("\nMasukkan NIP Sales yang ingin resign: ");scanf("%d",&findP);
					p=findParent(&L,findP);
					if(p==NULL){
						printf("\n\t[!] Sales Tidak ditemukan");
					}else{
						deleteAtParent(&L,p);
					}
				}
				break;
			}
			
			case 5:{
				if(isEmpty(&L)){
					printf("\n\t[!] Tidak Ada Sales");
				}else{
					system("cls");
					printf("\t[DAFTAR SALES]");
					printSales(&L);
				}
				break;
			}
			
			case 6:{
				if(isEmpty(&L)){
					printf("\n\t[!] Tidak Ada Sales");
				}else{
					system("cls");
					printf("\t[Daftar Properti Sales]");
					printf("\n\nMasukkan NIP Sales: ");scanf("%d", &findP);
					p=findParent(&L,findP);
					if(p==NULL){
						printf("\n\t[!] Sales Tidak ditemukan");
					}else{
						printChild(p);
					}
				}
				break;
			}
			
			case 7:{
				if(isEmpty(&L)){
					printf("\n\t[!] Tidak Ada Sales");
				}else{
					if(!hasProperty(&L)){
						printf("\n\t[!] Tidak Ada Properti");
					}else{
						countProp(&L);
					}
				}
				break;
			}
			
			case 0:{
				printf("Keluar dari program....\n");
				printf("[Graciano Marcel Christianto\t|| 250713186]\n");
				printf("[Nathanael Setyo Adi Nugroho\t|| 250713277]\n");
				printf("[Dionisius Oktavianus Aldo\t\t|| 250713324]\n");
				printf("[Parardhya Grhasecntia Buty Jayawardhana || 250713348]\n");
				break;
			}
			
			default:{
				printf("\n\tMenu tidak tersedia.");
				break;
			}
		}
		getch();
	}
	return 0;
}
