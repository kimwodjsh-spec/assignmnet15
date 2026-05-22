#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URL 100

typedef struct Node {
    char url[MAX_URL];
    struct Node* next;
} Node;

typedef struct Stack {
    Node* top;
} Stack;

Stack* create() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->top = NULL;
    return stack;
}

int empty(Stack* stack) {
    return stack->top == NULL;
}

int full() {
    return 0;
}

void push(Stack* stack, char url[]) {
    Node* newNode = (Node*)malloc(sizeof(Node));

    strcpy(newNode->url, url);
    newNode->next = stack->top;
    stack->top = newNode;

    printf("Current page: %s\n", stack->top->url);
}

void pop(Stack* stack) {
    if (empty(stack)) {
        printf("Stack is empty.\n");
        return;
    }

    Node* temp = stack->top;

    printf("Removed page: %s\n", temp->url);

    stack->top = stack->top->next;
    free(temp);

    if (empty(stack)) {
        printf("Browser has been closed.\n");
    }
    else {
        printf("Current page: %s\n", stack->top->url);
    }
}

void peek(Stack* stack) {
    if (empty(stack)) {
        printf("Stack is empty.\n");
    }
    else {
        printf("Current page: %s\n", stack->top->url);
    }
}

void print(Stack* stack) {
    if (empty(stack)) {
        printf("Stack is empty.\n");
        return;
    }

    Node* current = stack->top;

    printf("Stack list:\n");

    while (current != NULL) {
        printf("%s\n", current->url);
        current = current->next;
    }
}

void destroy(Stack* stack) {
    while (!empty(stack)) {
        Node* temp = stack->top;
        stack->top = stack->top->next;
        free(temp);
    }

    free(stack);
}

int main() {
    Stack* browser = create();

    int menu;
    char url[MAX_URL];

    while (1) {
        printf("\n===== Browser Menu =====\n");
        printf("1. Add URL\n");
        printf("2. Remove URL\n");
        printf("3. Check current URL\n");
        printf("4. Print all URLs\n");
        printf("0. Exit\n");
        printf("Select menu: ");
        scanf("%d", &menu);

        switch (menu) {
        case 1:
            printf("Enter URL: ");
            scanf("%s", url);
            push(browser, url);
            break;

        case 2:
            pop(browser);
            break;

        case 3:
            peek(browser);
            break;

        case 4:
            print(browser);
            break;

        case 0:
            destroy(browser);
            printf("Program ended.\n");
            return 0;

        default:
            printf("Invalid menu.\n");
        }
    }

    return 0;
}