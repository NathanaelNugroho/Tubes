#include "header.h"

int main(int argc, char *argv[]) {
	addressChild c;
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
				printf("\n\nMasukkan NIP: ");scanf("%d",&NIP);
				if(findParent(&L,NIP)!=NULL){
					printf("\n\t[!] NIP Sudah Terdaftar");
				}else{
					printf("Masukkan Nama: ");fflush(stdin);gets(nama);
					printf("Masukkan Nomor Telepon: ");fflush(stdin);gets(noTelp);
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
					printf("\n\nMasukkan nomor properti: ");scanf("%d",&noProp);
					if(findChild(&L,noProp)!=NULL){
						printf("\n\t[!] Nomor Properti Sudah Terdaftar");
					}else{
						// [BARU] ulangi input sampai jenisnya tanah atau rumah
						do{
							printf("Masukkan jenis properti (tanah/rumah): ");fflush(stdin);gets(jenis);
						}while(strcmpi(jenis,"tanah")!=0 && strcmpi(jenis,"rumah")!=0);
						printf("Masukkan alamat properti: ");fflush(stdin);gets(alamat);

						// [EDIT] %f -> %lf karena harga sekarang double
						printf("Masukkan harga properti: ");scanf("%lf",&harga);
						insertLastChild(&L,allocateChild(noProp,jenis,alamat,harga));
					}
				}
				break;
			}
			
			case 3:{
				if(isEmpty(&L)){
					printf("\n\t[!] Tidak Ada Sales");
				}else{
					if(!isEmptyProp(&L)){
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
					deleteAtParent(&L,findParent(&L,findP));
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
				system("cls");
				printf("\t[Daftar Properti Sales]");
				printf("\n\nMasukkan NIP Sales: ");scanf("%d", &findP);
				printChild(findParent(&L,findP));
				break;
			}
			
			case 7:{
				if(isEmpty(&L)){
					printf("\n\t[!] Tidak Ada Sales");
				}else{
					if(!isEmptyProp(&L)){
						printf("\n\t[!] Tidak Ada Properti");
					}else{
						countProp(&L);
					}
				}
				break;
			}
			
				case 0:{
				printf("Keluar dari program....\n");
				printf("[Graciano Marcel Christianto	|| 250713186]\n");
				printf("[Nathanael Setyo Adi Nugroho	|| 250713277]\n");
				printf("[Dionisius Oktavianus Aldo		|| 250713324]\n");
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
