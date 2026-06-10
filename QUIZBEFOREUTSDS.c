#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct node{
	int id;
	char name[101];
	struct node *next, *prev;
}*head, *tail;

struct node *createNode(int id, char name[]){
	struct node *newNode = (struct node*)malloc(sizeof(struct node));
	newNode->id = id;
	strcpy(newNode->name, name);
	newNode->next = newNode->prev = NULL;
	return newNode;
}

void pushtail(){
	int id; char name[101];
	scanf("%d %[^\n]", &id, name); getchar();
	struct node *newNode = createNode(id, name);
	if(!head) head = tail = newNode;
	else{
		newNode->prev = tail;
		tail->next = newNode;
		tail = newNode;
	}
}

void pophead(){
	if(!head) printf("List Empty\n");
	else{
		struct node *temp = head;
		head = head->next;
		if(head) head->prev = NULL;
		else tail = NULL;
		free(temp);
	}
}

void peek(){
	if(!head) printf("List Empty\n");
	else printf("%d %s\n", head->id, head->name);
}

int run(){
	int a, b, i; char c[101];
	scanf("%d", &a);
	for(i=0; i<a; i++){
		scanf("%d", &b); getchar();
		switch(b){
			case 1:
				pushtail();
				break;
				
			case 2:
				peek();
				pophead();
				break;
			
			case 3:
				pophead();
				break;
				
			default: break;	
		}
	}
	return 0;
}

int main(void){
	run();
}
