#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
int size = 0;
struct node{
	char id[15];
	int tier;
	int time;
};
struct node HEAP[50];
int better(int a, int b){
	if(HEAP[a].tier!=HEAP[b].tier) return HEAP[a].tier<HEAP[b].tier;
	else return HEAP[a].time<HEAP[b].time;
}

void swap(int a, int b){
	struct node temp = HEAP[a];
	HEAP[a] = HEAP[b];
	HEAP[b] = temp;
}

void push(char id[], int tier, int time){
	size++;
	strcpy(HEAP[size].id, id);
	HEAP[size].tier = tier;
	HEAP[size].time = time;
	int cur = size;
	while(cur!=1 && better(cur, cur/2)){swap(cur, cur/2); cur/=2;
	}
}

void pop(){
	HEAP[1] =HEAP[size];
	size--;
	int cur = 1;
	while(cur*2<=size){
		if(cur*2+1>size){if(better(cur*2, cur))swap(cur, cur*2); break;}
		int next = cur*2;
		if(better(cur*2+1, cur*2))next = cur*2+1;
		if(better(next, cur)){swap(cur, next); cur=next;
		}else break;
	}
}

int main(void){
	int k, i;
	scanf("%d", &k); getchar();
	int time=0;
	for(i=0; i<k; i++){
		char cek[10];
		scanf("%s", cek); getchar();
		
		if(!strcmp(cek, "ADD")){
			char id[15]; int tier; time++;
			scanf("%s %d", id, &tier);
			push(id, tier, time);
		}else{
			if(!size){printf("Queue Empty\n");}
			else{
				printf("Serving: %s\n", HEAP[1].id);
				pop();
			}
		}
	}
	if(size){
		printf("Next: ");
		int j;
		for(j=1; j<size+1; j++){
			printf("%s", HEAP[j].id);
			if(size-j)printf(", ");
		}
	}else printf("\n");
	return 0;
}

/* Credits to chenchen 
SOAL: 
1. Input daftar kendaraan dengan nama kendaraan (id), tier kendaraan (tier)
2. Tier yang lebih tinggi akan didahulukan (tier 1 lebih didahulukan ketimbang tier 2 dsb, total ada 5 tier)
3. Jika ada 2 or lebih kendaraan yang tier nya sama, maka kendaraan yang diinput dulu bakal di-serve dulu
4. Fungsi: ADD (input kendaraan), EXTRACT (serve kendaraan)
5. Jika proses ADD dan EXTRACT sudah selesai, maka sistem akan mengoutput daftar kendaraan yang belum di-serve/extract 
(jika memang masih ada kendaraan yang belum di extract)

Case Input:
5
ADD TRUCK_FUEL 5
ADD TAXI_A 4
ADD LOGISTIC 4
EXTRACT
EXTRACT

Case Output:
Serving: TAXI_A
Serving: LOGISTIC
Next: TRACK_FUEL

Penjelasan:
ADD TRUCK_FUEL 5 //Input kendaraan dengan ID "TRUCK_FUEL" dan tier 5, serta counter=1
ADD TAXI_A 4 	 //Input kendaraan dengan ID "TAXI_A" dan tier 4, serta counter =2
ADD LOGISTIC 4   //Input kendaraan dengan ID "LOGISTIC" dan tier 4, serta counter =3
EXTRACT          //Output kendaraan dengan ID, tier, dan counter paling awal
EXTRACT          //Output kendaraan dengan ID, tier, dan counter selanjutnya
// OUtput sisa kendaraan yang belum di-serve
*/
