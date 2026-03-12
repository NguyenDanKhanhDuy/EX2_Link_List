#include "link_list_header.h"
#include <stdio.h>
#include <malloc.h>


LinkedList *createList() 
{
    LinkedList *list = malloc(sizeof(LinkedList));
    list -> head = NULL;
    list -> head = NULL;
    list -> size = 0;
    return list;
}

Node *createNode(int value)
{
    Node *node = malloc(sizeof(Node));
    node -> value = value;
    node -> next = NULL;
    return node;
}

void addFirst(LinkedList *list, int value)
{
    Node *node = createNode(value);
    
    if (isEmpty(list) == 1)
    {
        list->head = node;
        list->tail = node;
        list->size = list->size + 1;
        return;
    }
    //Danh sách có >= 1 phần tử
    node->next = list->head;
    list->head = node;
    list->size = list->size + 1;
  
}

void addLast(LinkedList *list, int value)
{
    Node *node = createNode(value);

    if (list -> head == NULL)
    {
        list -> head = node;
        list -> tail = node;
        list -> size++;
        return;
    }

    list -> tail -> next = node;// nối cái node vào cuối danh sách 
    list -> tail = node;// cập nhật lại tail đang trỏ vào node nào
    list -> size++;
    
}

void printList(LinkedList *list)
{
    Node *current = list -> head;
    
    while (current != NULL)
    {
        printf("%d ->",current -> value);
        current = current -> next;
    }
    printf("NULL!\n");
}

int isEmpty(LinkedList *list)
{
    if (list->size == 0)
    {
        return 1; // danh sách rỗng
    }
    else
    {
        return 0; // danh sách không rỗng
    }
}
void reverse(LinkedList *list)
{
  // Nếu rỗng hoặc chỉ có 1 node
  if (list->head == NULL || list->head->next == NULL)
    return;

  Node *prev = NULL;
  Node *current = list->head;
  Node *next = NULL;

  // Tail mới sẽ là head cũ
  list->tail = list->head;

  while (current != NULL)
  {
      next = current->next; // B1: lưu node kế tiếp
      current->next = prev; // B2: đảo chiều con trỏ
      prev = current;       // B3: dời prev lên
      current = next;       // B4: dời current
  }
  list->head = prev; // Cập nhật head mới sau khi đã đảo ngược
}

int size(LinkedList *list)
{
    return list->size;
}

int indexOf(LinkedList *list, int value)
{
    Node *current = list->head;
    int index = 0;

    while (current != NULL)
    {
        if (current->value == value)
        {
            return index;
        }
        current = current->next;
        index++;
    }

    return -1;
}

int contains(LinkedList *list, int value)
{
    if (indexOf(list,value) != -1)
    {
        return 1; // 1 tồn tại
    }
    else    
    {
        return 0; // không tồn tại
    }
}

int removeFirst(LinkedList *list, int* outValue)
{
    if (isEmpty(list) == 1)
    {
        // Danh sách rỗng -> không có gì để xoá
        return 0;
    }
    // Trường hợp chỉ có 1 node
    if (list->head == list->tail)
    {
        Node *only = list->head;
        if (outValue != NULL)
        {
            *outValue = only->value;
        }

        list->head = NULL;
        list->tail = NULL;
        free(only);
        list->size = list->size - 1;
        return 1;
    }

    // Trường hợp có >= 2 node
    Node *first = list->head;
    Node *second = first->next;

    if (outValue != NULL)
    {
        *outValue = first->value;
    }

    first->next = NULL;
    list->head = second;
    free(first);
    list->size = list->size -1;
    
    return 1;
}

static Node* getPrevious(LinkedList *list, Node *target)
{
    // Nếu danh sách rỗng hoặc target là head → không có previous
    if (isEmpty(list) == 1 || list->head == target)
    {
        return NULL;
    }

    Node* current = list->head;

    while (current != NULL && current->next != target)
    {
        current = current->next;
    }
    
    // Nếu tìm được, current là node trước target
    // Nếu không, current = NULL
    return current;
}

int removeLast(LinkedList *list, int *outValue)
{
    // Danh sách rỗng
    if (isEmpty(list) == 1)
    {
        return 0;
    }
    // Trường hợp chỉ có 1 node
    if (list->head == list->tail)
    {
        Node*only = list->head;
        if (outValue != NULL)
        {
            *outValue = only->value;
        }
        list->head = NULL;
        list->tail = NULL;
        free(only);
        list->size = list->size - 1;
        
        return 1;
    }
    
    // Trường hợp có ≥ 2 node
    Node *prev = getPrevious(list, list->tail); // node đứng trước tail
    Node *last = list->tail;

    if (prev == NULL)
    {
        // Không tìm được previous → trạng thái danh sách không nhất quán
        return 0;
    }

    if (outValue != NULL)
    {
        *outValue = last->value;
    }
    
    prev->next = NULL; // cắt node cuối
    list->tail = prev; // cập nhật tail mới
    
    free(last);
    list->size = list->size - 1;
    return 1;
}

int *toArray(LinkedList *list, int *outSize)
{
    // Nếu có outSize, khởi tạo 0 mặc định
    if (outSize != NULL)
    {
        *outSize = 0;
    }

    // Nếu list NULL hoặc rỗng → trả NULL
    if (list == NULL || list->size == 0)
    {
        return NULL;
    }
    
    int n = list->size;
    // Cấp phát mảng kích thước n phần tử int
    int *a = (int*) malloc(n * sizeof(int));
    if (a == NULL)
    {
        // Lỗi cấp phát, tùy chính sách có thể log hoặc xử lý riêng
        return NULL;
    }
    
    Node* cur = list->head;
    for (int i = 0; i < n ; i++)
    {
        a[i] = cur->value;
        cur = cur->next;
    }

    if (outSize != NULL)
    {
        *outSize = n;
    }

    return a;
}

Node* getNodeAt(LinkedList *list, int index)
{
    // kiểm tra list NULL hoặc rỗng
    if (list == NULL || list->size == 0)
    {
        return NULL;
    }

    // kiểm tra index hợp lệ
    if (index < 0 || index >= list->size)
    {
        return NULL;
    }

    Node *current = list->head;
    int i = 0;

    while (i < index)
    {
        current = current->next;
        i++;
    }

    return current;
}

int insertAt(LinkedList *list, int index, int value)
{
    // kiểm tra list hợp lệ
    if (list == NULL)
    {
        return 0;
    }

    // kiểm tra index hợp lệ
    if (index < 0 || index > list->size)
    {
        return 0;
    }

    // chèn vào đầu
    if (index == 0)
    {
        addFirst(list, value);
        return 1;
    }

    // chèn vào cuối
    if (index == list->size)
    {
        addLast(list, value);
        return 1;
    }

    // Trường hợp chèn vào giữa (0 < index < size)
    // Cần tìm node đứng trước vị trí chèn:
    // prev sẽ là node ở vị trí (index - 1)
    Node *prev = getNodeAt(list, index - 1);

    if (prev == NULL)
    {
        // Về lý thuyết nếu index hợp lệ thì prev không NULL,
        // nhưng kiểm tra phòng thủ cho trạng thái không nhất quán.
        return 0;
    }

    Node *newNode = createNode(value);

    // nối node
    newNode->next = prev->next;
    prev->next = newNode;

    // Nếu chèn ngay trước tail cũ thì tail có thể cần cập nhật
    if (newNode->next == NULL)
    {
        // newNode chính là node cuối mới
        list->tail = newNode;
    }

    list->size++;

    return 1;
}

int removeAt(LinkedList *list, int index, int *outValue)
{
    // kiểm tra list hợp lệ
    if (list == NULL)
    {
        return 0;
    }

    // danh sách rỗng
    if (list->size == 0)
    {
        return 0;
    }

    // kiểm tra index
    if (index < 0 || index >= list->size)
    {
        return 0;
    }

    // xóa node đầu
    if (index == 0)
    {
        return removeFirst(list, outValue);
    }

    // xóa node cuối
    if (index == list->size - 1)
    {
        return removeLast(list, outValue);
    }

    // xóa node giữa
    Node *prev = getNodeAt(list, index - 1);

    if (prev == NULL || prev->next == NULL)
    {
        return 0;
    }

    Node *target = prev->next;

    if (outValue != NULL)
    {
        *outValue = target->value;
    }

    // bỏ qua node target
    prev->next = target->next;

    // kiểm tra nếu target là tail
    if (target == list->tail)
    {
        list->tail = prev;
    }

    target->next = NULL;
    free(target);

    list->size--;

    return 1;
}

void clear(LinkedList *list)
{
    if (list == NULL)
    {
        return;
    }

    Node *current = list->head;

    while (current != NULL)
    {
        Node *nextNode = current->next;

        current->next = NULL;   // cắt liên kết (không bắt buộc)
        free(current);

        current = nextNode;
    }

    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
}

void Line()
{
    printf("============================================================================\n");
    printf("Hello world 2");
}