#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

typedef struct Node {
    char command[MAX_LEN];
    struct Node* next;
}Node;

Node* createNode(const char* cmd) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    strcpy(newNode->command, cmd);
    newNode->next = NULL;
    return newNode;
}

void push(Node** top, const char* cmd) {
    Node* newNode = createNode(cmd);
    newNode->next = *top;
    *top = newNode;
}

char* pop(Node** top) {
    if (*top == NULL) {
        return NULL;
    }
    Node* temp = *top;
    *top = (*top)->next;
    char* cmd = (char*)malloc(MAX_LEN);
    strcpy(cmd, temp->command);
    free(temp);
    return cmd;
}

char* peek(Node** top) {
    if (*top == NULL) {
        return NULL;
    }
    Node* temp = *top;
    return temp->command;
}

void clearStack(Node** top) {
    while (*top != NULL) {
        Node* temp = *top;
        *top = (*top)->next;
        free(temp);
    }
}

void printStack(Node** top) {
    if (*top == NULL) {
        printf("Chua co lenh nao trong Stack\n");
        return;
    }
    printf("===Lich su lenh tu moi nhat -> cu nhat\n");
    Node* temp = *top;
    while (temp != NULL) {
        printf("%s\n", temp->command);
        temp = temp->next;
    }
}

//case 1:
void addCommand(Node** executedStack, Node** redoStack, const char* cmd) {
    push(executedStack, cmd);
    clearStack(redoStack);
    printf("Da them lenh: %s\n", cmd);
}

//case 2:
void undoCommand(Node** executedStack, Node** redoStack) {
    char* cmd = pop(executedStack);
    if (cmd == NULL) {
        printf("Chua co lenh nao de Undo\n");
    }else {
        push(redoStack, cmd);
        printf("Da undo lenh: %s\n", cmd);
        free(cmd);
    }
}

//case 3:
void redoCommand(Node** executedStack, Node** redoStack) {
    char* cmd = pop(redoStack);
    if (cmd == NULL) {
        printf("Khong co lenh nao de redo\n");
    }else {
        push(executedStack, cmd);
        printf("Da redo lenh: %s\n", cmd);
        free(cmd);
    }
}

//case 4:
void showCommand(Node** executedStack) {
    if (executedStack == NULL) {
        printf("Chua co lenh hien tai nao\n");
    }else {
        printf("Lenh hien tai %s\n", peek(executedStack));
    }
}

//case 5:
void showHistory(Node** executedStack) {
    printStack(executedStack);
}

//case 6:
void resetHistory(Node** executedStack, Node** redoStack) {
    clearStack(executedStack);
    clearStack(redoStack);
    printf("Da lam moi lich su lenh\n");
}

int main() {
    Node* executedStack = NULL;
    Node* redoStack = NULL;

    int choice;
    char input[MAX_LEN];

    do {
        printf("==========ROBOT COMMAND MANAGER========\n");
        printf("1. Them lenh moi(MOVE, TURN, JUMP,...)\n");
        printf("2. Hoan tac lenh (UNDO)\n");
        printf("3. Phuc hoi lenh (REDO)\n");
        printf("4. Xem lenh hien tai\n");
        printf("5. Danh sach lenh da thuc hien\n");
        printf("6. Lam moi lich su\n");
        printf("7. Thoat\n");
        printf("=========================================\n");
        printf("Nhap lua chon cua ban: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1:
                printf("Nhap lenh moi: ");
                fgets(input, MAX_LEN, stdin);
                input[strcspn(input, "\n")] = 0;
                addCommand(&executedStack, &redoStack, input);
                break;
            case 2:
                undoCommand(&executedStack, &redoStack);
                break;
            case 3:
                redoCommand(&executedStack, &redoStack);
                break;
            case 4:
                showCommand(&executedStack);
                break;
            case 5:
                showHistory(&executedStack);
                break;
            case 6:
                resetHistory(&executedStack, &redoStack);
                break;
            case 7:
                clearStack(&executedStack);
                clearStack(&redoStack);
                printf("Thoat chuong trinh\n");
                break;
            default:
                printf("\nLua chon khong hop le hay chon lai\n");
                break;
        }
    }while (choice!=7);
}
