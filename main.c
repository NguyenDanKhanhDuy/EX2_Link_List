#include "link_list_header.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char const *argv[])
{
    LinkedList *list = createList(); // tạo ra list rỗng

    //1. thêm node vào list
    addLast(list,10);
    addLast(list,20);
    addLast(list,30);
    addLast(list,40);
    addLast(list,75);
    addLast(list,68);
    Line();
    printf("Link List: ");
    printList(list);
    Line();
    //Kiểm tra rỗng 1 nếu rỗng 0 nếu ko rỗng
    isEmpty(list);
    printf("IS EMPTY ? %d\n",isEmpty(list));
    Line();
    // trả về số lượng phần tử (node) có trong danh sách
    size(list);
    printf("Numbers of node in list : %d\n",list->size);
    Line();
    addFirst(list,20);
    printf("Link List: ");
    printList(list);
    Line();
    // 3. Đảo ngược list
    printf("Before reverse: ");
    printList(list);
    reverse(list);
    printf("After reverse: ");
    printList(list);
    Line();
    // indexOf
    printf("index: %d\n",indexOf(list,30));
    Line();
    //Cho biết một giá trị có xuất hiện trong danh sách hay không.
    //Dựa trên kết quả của indexOf
    printf("contain ? %d\n",contains(list,60));
    Line();
    //7. Xóa phần tử đầu danh sách
    int removedValue;
    if(removeFirst(list, &removedValue))
    {
        printf("Removed first node: %d\n", removedValue);
    }
    printf("Link List after remove: ");
    printList(list);
    Line();
    //9.1. Hàm removeLast
    int value;

    if(removeLast(list, &value))
    {
        printf("Removed Last: %d\n", value);
    }
    else
    {
        printf("Remove failed\n");
    }

    printf("List after removeLast : ");
    printList(list);
    printf("Size: %d\n", list->size);
    Line();
    // 10.1. Hàm toArray
    int size;
    int *arr = toArray(list, &size);

    if(arr != NULL)
    {
    printf("Link List to Array: ");
    for(int i = 0; i < size; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");
    free(arr); 
    }
    Line();
    //12.1. Hàm getNodeAt
    Node *node = getNodeAt(list, 2);
    
    if (node != NULL)
    {
        printf("Value at index 2: %d\n", node->value);
    }
    else
    {
        printf("Index khong hop le\n");
    }
    Line();
    //13.2. Pseudo code insertAt
    if(insertAt(list, 2, 99))
    {
        printf("Insert success\n");
    }
    else
    {
        printf("Insert failed\n");
    }
    printList(list);
    Line();
    //14.2. Pseudo code removeAt

    if(removeAt(list, 2, &removedValue))
    {
        printf("Removed value: %d\n", removedValue);
    }
    else
    {
        printf("Remove failed\n");
    }

    printList(list);
    Line();

    // 15.2. Pseudo code clear
    printf("Before clear:\n");
    printList(list);

    clear(list);

    printf("After clear:\n");
    printList(list);

    printf("Size: %d\n", list->size);

    return 0;
}
