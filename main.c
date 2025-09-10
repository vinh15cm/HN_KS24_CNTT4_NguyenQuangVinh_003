#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct Node {
    char url[MAX];
    struct Node* next;
} Node;


Node* backStack = NULL;
Node* forwardStack = NULL;
char currentPage[MAX] = "";



// =======Stack ======
void push(Node** top, const char* url) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    strcpy(newNode->url, url);
    newNode->next = *top;
    *top = newNode;
}

int isEmpty(Node* top) {
    return top == NULL;
}

void pop(Node** top, char* url) {
    if (*top == NULL) return;
    Node* temp = *top;
    strcpy(url, temp->url);
    *top = temp->next;
    free(temp);
}

void clearStack(Node** top) {
    char temp[MAX];
    while (!isEmpty(*top)) {
        pop(top, temp);
    }
}

// ====Chuc Nang ===
void visitWebsite() {
    char url[MAX];
    printf("Nhap dia chi website: ");
    scanf(" %[^\n]", url);

    if (strlen(currentPage) > 0) {
        push(&backStack, currentPage);
    }

    strcpy(currentPage, url);
    clearStack(&forwardStack);

    printf("Dang truy cap: %s\n", currentPage);
}

void goBack() {
    if (isEmpty(backStack)) {
        printf("Khong the xem back.\n");
        return;
    }
    push(&forwardStack, currentPage);
    pop(&backStack, currentPage);
    printf("Back den: %s\n", currentPage);
}

void goForward() {
    if (isEmpty(forwardStack)) {
        printf("Khong the xem forward.\n");
        return;
    }
    push(&backStack, currentPage);
    pop(&forwardStack, currentPage);
    printf("Forward den: %s\n", currentPage);
}

void showCurrent() {
    if (strlen(currentPage) == 0) {
        printf("Chua co trang nao duoc mo.\n");
    } else {
        printf("Trang hien tai: %s\n", currentPage);
    }
}

void showHistory() {
    if (isEmpty(backStack)) {
        printf("Khong co lich su truy cap.\n");
        return;
    }
    printf("Lich su truy cap (moi nhat->cu nhat):\n");
    Node* temp = backStack;
    while (temp != NULL) {
        printf("%s\n", temp->url);
        temp = temp->next;
    }
}

void exitProgram() {
    clearStack(&backStack);
    clearStack(&forwardStack);
    printf("Thoat chuong trinh.\n");
}

// ====MENU ======
void showMenu() {
    printf("\n---HISTORY BROWSER ---\n");
    printf("1. TRUY CAP WEBSITE\n");
    printf("2. QUAY LAI (BACK)\n");
    printf("3. TIEN TOI (FORWARD)\n");
    printf("4. XEM TRANG HIEN TAI\n");
    printf("5. LICH SU TRUY CAP\n");
    printf("7. THOAT CHUONG TRINH\n");
    printf("Chon: ");
}

int main() {
    int choice;
    do {
        showMenu();
        scanf("%d", &choice);
        switch (choice) {
            case 1: visitWebsite(); break;
            case 2: goBack(); break;
            case 3: goForward(); break;
            case 4: showCurrent(); break;
            case 5: showHistory(); break;
            case 7: exitProgram(); break;
            default: printf("Lua chon khong hop le.\n");
        }
    } while (choice != 7);
    return 0;
}