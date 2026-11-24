#include "string.h"
#include <cstddef>

struct NodeString {
    NodeString* next = nullptr;
    char* str;
};

struct Stack {
    NodeString* head = nullptr;
    size_t size = 0;
};

void Push(Stack* stack, const char* _str) {
    if (stack == nullptr or _str == nullptr) return;

    NodeString* new_last = new NodeString;
    size_t len = strlen(_str) + 1;
    new_last->str = new char[len];
    memcpy(new_last->str, _str, len);
    new_last->next = stack->head;

    stack->head = new_last;
    stack->size++;
}

void Pop(Stack* stack) {
    if (stack == nullptr or stack->head == nullptr) return;

    NodeString* last = stack->head;
    stack->head = last->next;
    stack->size--;

    delete[] last->str;
    delete last;
}

char* Top(const Stack* stack) {
    if (stack == nullptr or stack->head == nullptr) return nullptr;
    return stack->head->str;
}

size_t Size(const Stack* stack) {
    if (stack == nullptr) return 0;
    return stack->size;
}

void Clear(Stack* stack) {
    if (stack == nullptr) return;

    NodeString* top = stack->head;
    if (top == nullptr) return;

    NodeString* next_top = top->next;
    while( top->next != nullptr) {
        delete[] top->str;
        delete top;
        top = next_top;
        next_top = top->next;
    }

    delete[] top->str;
    delete top;
    stack->size = 0;
    stack->head = nullptr;
}
