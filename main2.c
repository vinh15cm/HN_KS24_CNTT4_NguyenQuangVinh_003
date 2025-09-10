#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char title[100];
    char author[50];
    int year;
    struct Node* left;
    struct Node* right;
} Node;

Node* root = NULL;

// Tao node moi
Node* createNode(char* title, char* author, int year) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    strcpy(newNode->title, title);
    strcpy(newNode->author, author);
    newNode->year = year;
    newNode->left = newNode->right = NULL;
    return newNode;
}

// Them sach vao BST
Node* insert(Node* root, char* title, char* author, int year) {
    if (root == NULL) return createNode(title, author, year);

    int cmp = strcmp(title, root->title);
    if (cmp < 0) {
        root->left = insert(root->left, title, author, year);
    } else if (cmp > 0) {
        root->right = insert(root->right, title, author, year);
    } else {
        printf("Tieu de bi trung, khong them.\n");
    }
    return root;
}

// Hien thi theo thu tu in-order
void inOrder(Node* root) {
    if (root != NULL) {
        inOrder(root->left);
        printf("Title: %s | Author: %s | Year: %d\n", root->title, root->author, root->year);
        inOrder(root->right);
    }
}

// Tim sach theo tieu de
Node* search(Node* root, char* title) {
    if (root == NULL) return NULL;
    int cmp = strcmp(title, root->title);
    if (cmp == 0) return root;
    else if (cmp < 0) return search(root->left, title);
    else return search(root->right, title);
}

// Tim node nho nhat trong cay con ben phai
Node* findMin(Node* root) {
    while (root->left != NULL) root = root->left;
    return root;
}

// Xoa sach theo tieu de
Node* delete(Node* root, char* title) {
    if (root == NULL) return NULL;
    int cmp = strcmp(title, root->title);

    if (cmp < 0) {
        root->left = delete(root->left, title);
    } else if (cmp > 0) {
        root->right = delete(root->right, title);
    } else {
        if (root->left == NULL && root->right == NULL) {
            free(root);
            return NULL;
        } else if (root->left == NULL) {
            Node* temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            Node* temp = root->left;
            free(root);
            return temp;
        } else {
            Node* temp = findMin(root->right);
            strcpy(root->title, temp->title);
            strcpy(root->author, temp->author);
            root->year = temp->year;
            root->right = delete(root->right, temp->title);
        }
    }
    return root;
}

// Menu
void menu() {
    printf("\n------ LIBRARY MANAGER ------\n");
    printf("1. THEM MOI SACH\n");
    printf("2. HIEN THI DANH SACH SACH THEO TIEU DE\n");
    printf("3. TIM SACH THEO TIEU DE\n");
    printf("4. XOA SACH THEO TIEU DE\n");
    printf("Chon: ");
}

int main() {
    int choice;
    char title[100], author[50];
    int year;

    do {
        menu();
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1:
                printf("Nhap tieu de: ");
                fgets(title, sizeof(title), stdin);
                title[strcspn(title, "\n")] = '\0';

                printf("Nhap tac gia: ");
                fgets(author, sizeof(author), stdin);
                author[strcspn(author, "\n")] = '\0';

                printf("Nhap nam xuat ban: ");
                scanf("%d", &year);

                root = insert(root, title, author, year);
                break;

            case 2:
                if (root == NULL) printf("Chua co sach nao.\n");
                else inOrder(root);
                break;

            case 3:
                printf("Nhap tieu de can tim: ");
                fgets(title, sizeof(title), stdin);
                title[strcspn(title, "\n")] = '\0';

                Node* result = search(root, title);
                if (result == NULL) printf("Khong tim thay sach.\n");
                else printf("Tim thay: Title: %s | Author: %s | Year: %d\n",
                result->title, result->author, result->year);
                break;

            case 4:
                printf("Nhap tieu de can xoa: ");
                fgets(title, sizeof(title), stdin);
                title[strcspn(title, "\n")] = '\0';

                root = delete(root, title);
                break;

            default:
                printf("Lua chon khong hop le.\n");
        }
    } while (1);

    return 0;
}