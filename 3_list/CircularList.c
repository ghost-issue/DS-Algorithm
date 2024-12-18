#include "CircularList.h"
#include <string.h>

void init(CircularList **ls, DataType type){
    *ls = (CircularList*)safe_malloc(sizeof(CircularList));
    (*ls)->head = (Node*)safe_malloc(sizeof(Node));
    (*ls)->type = type;
    (*ls)->head->data = NULL;
    (*ls)->head->size = 0;
    (*ls)->head->next = (*ls)->head;
    (*ls)->rear = (*ls)->head;
}

void clear(CircularList *ls){
    Node *current = ls->head->next;

    while(current != ls->head){
        ls->head->next = ls->head->next->next;
        free(current->data);
        free(current);
        current = ls->head->next;
    }
    ls->rear = ls->head;

    printf("Only head in List\n");
}

void destroy(CircularList **ls){
    if(ls && *ls){
        clear(*ls);
        free((*ls)->head);
        free(*ls);
        *ls = NULL;
    }
}

bool empty(const CircularList *ls){ return ls->head->next == ls->head; }

void print(const Node *node, DataType type){
    switch(type){
        case _int:
            printf("%d ", *(int*)node->data);
            break;
        case _float:
            printf("%f ", *(float*)node->data);
            break;
        case _double:
            printf("%lf ", *(double*)node->data);
            break;
        case _char:
            printf("%c ", *(char*)node->data);
            break;
        case _string:
            printf("%s ", (const char*)node->data);
            break;
        default:
            printf("Unknow type");
            break;
    }
}

void printList(const CircularList *ls){
    Node *current = ls->head->next;
    while(current != ls->head){
        print(current->data, ls->type);
        current = current->next;
    }
    printf("\n");
}

void push_front(CircularList *ls, void *x, size_t size){
    Node *node = (Node*)safe_malloc(sizeof(Node));
    node->data = safe_malloc(size);
    node->size = size;
    memcpy(node->data, x, size);

    if(empty(ls)){
        node->next = ls->head;
        ls->head->next = node;
        ls->rear = node;
    } else{
        node->next = ls->head->next;
        ls->head->next = node;
    }
}

void push_back(CircularList *ls, void *x, size_t size){
    Node *node = (Node*)safe_malloc(sizeof(Node));
    node->data = safe_malloc(size);
    node->size = size;
    memcpy(node->data, x, size);
    node->next = ls->head;
    ls->rear->next = node;
    ls->rear = node;
}

void* pop_back(CircularList *ls){
    Node *node = ls->rear;
    Node *previous = ls->head->next;
    void *result = NULL;

    if(empty(ls)){
        perror("Nothing can Pop\n");
    } else{
        result = safe_malloc(node->size);
        memcpy(result, node->data, node->size);

        while(previous->next != ls->rear){
            previous = previous->next;
        }
        previous->next = ls->head;
        ls->rear = previous;
        free(node->data);
        free(node);
    }

    return result;
}

void* pop_front(CircularList *ls){
    Node *node = ls->head->next;
    void *result = NULL;

    if(empty(ls)){
        perror("Nothing can Pop\n");
    } else if(node == ls->rear){
        result = safe_malloc(node->size);
        memcpy(result, node->data, node->size);
        ls->head->next = ls->head;
        ls->rear = ls->head;
        free(node->data);
        free(node);
    } else{
        result = safe_malloc(node->size);
        memcpy(result, node->data, node->size);
        ls->head->next = node->next;
        free(node->data);
        free(node);
    }

    return result;
}

void Delete(CircularList *ls, void *x){
    Node *previous = ls->head;
    Node *current = ls->head->next;

    while(current != ls->head && memcmp(current->data, x, current->size) != 0){
        previous = current;
        current = current->next;
    }


    if(empty(ls)){
        perror("Nothing in list\n");
    } else if(current == ls->head){
        print(current, ls->type);
        printf("is not in list\n");
    } else if(current == ls->rear){
        previous->next = current->next;
        ls->rear = previous;
        free(current->data);
        free(current);
    } else{
        previous->next = current->next;
        free(current->data);
        free(current);
    }
}


void append(CircularList *ls1, CircularList *ls2){
    size_t size;
    void *data = NULL;
    while(!empty(ls2)){
        size = ls2->head->next->size;
        data = pop_front(ls2);
        push_back(ls1, data, size);
        free(data); // loss free
    }
}

void reverse(CircularList *ls){
    if(empty(ls) || ls->head->next == ls->rear){
    } else{
        Node *previous = ls->head;
        Node *current = ls->head->next;
        Node *preceding = NULL;
        ls->rear = ls->head->next;

        while(preceding != ls->rear){
            preceding = current->next;
            current->next = previous;
            previous = current;
            current = preceding;
        }
    }
}
