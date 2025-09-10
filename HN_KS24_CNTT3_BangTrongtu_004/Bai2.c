#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Song {
    char title[100];
    char artist[100];
    float duration;
}Song;

typedef struct TreeNode {
    Song data;
    struct TreeNode *left;
    struct TreeNode *right;
}TreeNode;

TreeNode* createTree(Song s) {
    TreeNode* node = (TreeNode*)malloc(sizeof(TreeNode));
    node->data = s;
    node->left = node->right =  NULL;
    return node;
}

//case 1:
TreeNode* addSong(TreeNode* root, Song s) {
    if (root == NULL) {
        return createTree(s);
    }
    int check = strcmp(s.title, root->data.title);
    if (check < 0) {
        root->left = addSong(root->left, s);
    }else if (check > 0) {
        root->right = addSong(root->right, s);
    }else {
        printf("Bai hat |%s| da ton tai\n", s.title);
    }
    return root;
}

//case 2:(inOrder) tăng dần tên bài hát
void inOrder(TreeNode* root) {
    if (root != NULL) {
        inOrder(root->left);
        printf("%s\n", root->data.title);
        inOrder(root->right);
    }
}

//case 3: tìm theo tên
TreeNode* search(TreeNode* root, char* title) {
    if (root == NULL) {
        return NULL;
    }
    int check = strcmp(title, root->data.title);
    if (check == 0) {
        return root;
    }else if (check < 0) {
        return search(root->left, title);
    }else {
        return search(root->right, title);
    }
}


//giải phóng
void freeTree(TreeNode* root) {
    if (root == NULL) {
        return;
    }
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main() {
    int choice;
    Song s;
    char title[100];
    TreeNode* root = NULL;

    do {
        printf("==========FAVORRITE SONG==========\n");
        printf("1. Them bai hat moi\n");
        printf("2. Hien thi danh sach tang dan theo ten\n");
        printf("3. Tim bai hat theo ten\n");
        printf("4. Xoa bai hat\n");
        printf("5. Tinh tong thoi luong tat ca bai hat\n");
        printf("6. Thoat\n");
        printf("===================================\n");
        printf("Nhap lua chon cua ban: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1:
                printf("Nhap ten bai hat: ");
                fgets(s.title, sizeof(s.title), stdin);
                s.title[strcspn(s.title, "\n")] = '\0';

                printf("Nhap ten ca si: ");
                fgets(s.artist, sizeof(s.artist), stdin);
                s.artist[strcspn(s.artist, "\n")] = '\0';

                printf("Nhap thoi luong bai hat(phut): ");
                scanf("%f", &s.duration);
                getchar();

                root = addSong(root, s);
                break;
            case 2:
                printf("===Danh sach bai hat tang dan theo ten (a->z)\n");
                inOrder(root);
                break;
            case 3:
                printf("Nhap ten bai hat can tim: ");
                fgets(title, sizeof(title), stdin);
                title[strcspn(title, "\n")] = '\0';

                TreeNode* result = search(root, title);
                if (result) {
                    printf("Tim thay bai hat: %s| Ca si: %s| Thoi luong: %.0f Phut|\n", result->data.title, result->data.artist, result->data.duration);
                }else {
                    printf("khong tim thay bai hat %s\n", title);
                }
                break;
            case 4:
                break;
            case 5:
                break;
            case 6:
                freeTree(root);
                printf("Thoat chuong trinh\n");
                break;
            default:
                printf("Lua chon khong hop le, hay chon lai\n");
                break;
        }
    }while (choice != 6);
}
