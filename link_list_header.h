#ifndef LINKEDLIST_H//if not definition
#define LINKEDLIST_H

typedef struct Node
{
    int value;
    struct Node *next;
}Node;

typedef struct LinkedList
{
    Node *head;
    Node *tail;
    int size;
}LinkedList;

Node *createNode(int value);
LinkedList *createList();

void addFirst(LinkedList *list, int value);
void addLast(LinkedList *list, int value);

void printList(LinkedList *list);
void reverse(LinkedList *list);

int isEmpty(LinkedList* list);
int size(LinkedList *list);
int indexOf(LinkedList *list, int value);// 6.1
int contains(LinkedList *list, int value);//6.2

int removeFirst(LinkedList *list,int* outValue);//7.1
int removeLast(LinkedList* list,int* outValue);
int removeAt(LinkedList *list, int index, int *outValue);

int insertAt(LinkedList *list, int index, int value);
Node* getNodeAt(LinkedList *list, int index);

int* toArray(LinkedList* list,int* outSize);
void clear(LinkedList *list);
void Line();
#endif
