#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TABLE_SIZE 101
#define MAX_STR 100

// -------------------- Book & Hash Table --------------------
typedef struct Book {
    char id[20];
    char title[MAX_STR];
    char author[MAX_STR];
    char category[MAX_STR];
    int year;
    int totalCopies;
    int availableCopies;
    int borrowCount;
} Book;

typedef struct HashNode {
    Book data;
    struct HashNode* next;
} HashNode;

HashNode* hashTable[TABLE_SIZE];

// -------------------- BST (Sorted by Title) --------------------
typedef struct BSTNode {
    char titleKey[MAX_STR];     // lowercase title for sorting
    char bookId[20];            // reference to hash table record
    struct BSTNode* left;
    struct BSTNode* right;
} BSTNode;

BSTNode* bstRoot = NULL;

// -------------------- Queue (Waiting List) --------------------
typedef struct QNode {
    char bookId[20];
    char borrower[MAX_STR];
    struct QNode* next;
} QNode;

typedef struct Queue {
    QNode* front;
    QNode* rear;
} Queue;

Queue waitQueue;

// -------------------- Utility --------------------
void toLowerStr(const char* src, char* dest) {
    int i = 0;
    while (src[i]) {
        dest[i] = (char)tolower((unsigned char)src[i]);
        i++;
    }
    dest[i] = '\0';
}

void safeReadLine(char* buf, int size) {
    if (fgets(buf, size, stdin)) {
        size_t len = strlen(buf);
        if (len > 0 && buf[len - 1] == '\n') buf[len - 1] = '\0';
    }
}

unsigned int hashFunc(const char* s) {
    // djb2
    unsigned long hash = 5381;
    int c;
    while ((c = *s++)) {
        hash = ((hash << 5) + hash) + (unsigned char)c;
    }
    return (unsigned int)(hash % TABLE_SIZE);
}

// -------------------- Queue Functions --------------------
void initQueue(Queue* q) {
    q->front = q->rear = NULL;
}

int isQueueEmpty(Queue* q) {
    return q->front == NULL;
}

void enqueue(Queue* q, const char* bookId, const char* borrower) {
    QNode* node = (QNode*)malloc(sizeof(QNode));
    strcpy(node->bookId, bookId);
    strcpy(node->borrower, borrower);
    node->next = NULL;

    if (q->rear == NULL) {
        q->front = q->rear = node;
    } else {
        q->rear->next = node;
        q->rear = node;
    }
}

int dequeue(Queue* q, char* outBookId, char* outBorrower) {
    if (isQueueEmpty(q)) return 0;

    QNode* temp = q->front;
    strcpy(outBookId, temp->bookId);
    strcpy(outBorrower, temp->borrower);

    q->front = q->front->next;
    if (q->front == NULL) q->rear = NULL;

    free(temp);
    return 1;
}

// -------------------- Hash Table Functions --------------------
HashNode* findById(const char* id) {
    unsigned int idx = hashFunc(id);
    HashNode* cur = hashTable[idx];
    while (cur) {
        if (strcmp(cur->data.id, id) == 0) return cur;
        cur = cur->next;
    }
    return NULL;
}

int insertIntoHash(Book b) {
    if (findById(b.id) != NULL) return 0; // duplicate

    unsigned int idx = hashFunc(b.id);
    HashNode* node = (HashNode*)malloc(sizeof(HashNode));
    node->data = b;
    node->next = hashTable[idx];
    hashTable[idx] = node;
    return 1;
}

int deleteFromHash(const char* id) {
    unsigned int idx = hashFunc(id);
    HashNode* cur = hashTable[idx];
    HashNode* prev = NULL;

    while (cur) {
        if (strcmp(cur->data.id, id) == 0) {
            if (prev) prev->next = cur->next;
            else hashTable[idx] = cur->next;
            free(cur);
            return 1;
        }
        prev = cur;
        cur = cur->next;
    }
    return 0;
}

// -------------------- BST Functions --------------------
BSTNode* bstCreateNode(const char* titleKey, const char* bookId) {
    BSTNode* n = (BSTNode*)malloc(sizeof(BSTNode));
    strcpy(n->titleKey, titleKey);
    strcpy(n->bookId, bookId);
    n->left = n->right = NULL;
    return n;
}

BSTNode* bstInsert(BSTNode* root, const char* titleKey, const char* bookId) {
    if (root == NULL) return bstCreateNode(titleKey, bookId);

    int cmp = strcmp(titleKey, root->titleKey);
    if (cmp < 0) root->left = bstInsert(root->left, titleKey, bookId);
    else if (cmp > 0) root->right = bstInsert(root->right, titleKey, bookId);
    else {
        // If same titleKey, tie-break with bookId
        if (strcmp(bookId, root->bookId) < 0) root->left = bstInsert(root->left, titleKey, bookId);
        else root->right = bstInsert(root->right, titleKey, bookId);
    }
    return root;
}

BSTNode* bstMin(BSTNode* node) {
    BSTNode* cur = node;
    while (cur && cur->left) cur = cur->left;
    return cur;
}

BSTNode* bstDelete(BSTNode* root, const char* titleKey, const char* bookId) {
    if (!root) return NULL;

    int cmp = strcmp(titleKey, root->titleKey);
    if (cmp < 0) root->left = bstDelete(root->left, titleKey, bookId);
    else if (cmp > 0) root->right = bstDelete(root->right, titleKey, bookId);
    else {
        // title matches; check bookId to ensure correct node
        int idcmp = strcmp(bookId, root->bookId);
        if (idcmp < 0) root->left = bstDelete(root->left, titleKey, bookId);
        else if (idcmp > 0) root->right = bstDelete(root->right, titleKey, bookId);
        else {
            // node found
            if (!root->left) {
                BSTNode* temp = root->right;
                free(root);
                return temp;
            } else if (!root->right) {
                BSTNode* temp = root->left;
                free(root);
                return temp;
            }
            BSTNode* succ = bstMin(root->right);
            strcpy(root->titleKey, succ->titleKey);
            strcpy(root->bookId, succ->bookId);
            root->right = bstDelete(root->right, succ->titleKey, succ->bookId);
        }
    }
    return root;
}

void bstInorderDisplay(BSTNode* root) {
    if (!root) return;
    bstInorderDisplay(root->left);

    HashNode* h = findById(root->bookId);
    if (h) {
        Book* b = &h->data;
        printf("\nID: %s\nTitle: %s\nAuthor: %s\nCategory: %s\nYear: %d\nCopies: %d (Available: %d)\nBorrowCount: %d\n",
               b->id, b->title, b->author, b->category, b->year, b->totalCopies, b->availableCopies, b->borrowCount);
    }

    bstInorderDisplay(root->right);
}

// Helper: rebuild BST (safe for update/delete)
void bstFree(BSTNode* root) {
    if (!root) return;
    bstFree(root->left);
    bstFree(root->right);
    free(root);
}

void rebuildBSTFromHash() {
    bstFree(bstRoot);
    bstRoot = NULL;

    for (int i = 0; i < TABLE_SIZE; i++) {
        HashNode* cur = hashTable[i];
        while (cur) {
            char key[MAX_STR];
            toLowerStr(cur->data.title, key);
            bstRoot = bstInsert(bstRoot, key, cur->data.id);
            cur = cur->next;
        }
    }
}

// -------------------- Features --------------------
void addBook() {
    Book b;
    printf("\nEnter Book ID: ");
    safeReadLine(b.id, sizeof(b.id));

    if (findById(b.id)) {
        printf("❌ Book ID already exists!\n");
        return;
    }

    printf("Enter Title: ");
    safeReadLine(b.title, sizeof(b.title));
    printf("Enter Author: ");
    safeReadLine(b.author, sizeof(b.author));
    printf("Enter Category: ");
    safeReadLine(b.category, sizeof(b.category));

    printf("Enter Publication Year: ");
    scanf("%d", &b.year); getchar();

    printf("Enter Total Copies: ");
    scanf("%d", &b.totalCopies); getchar();

    if (b.totalCopies < 0) b.totalCopies = 0;
    b.availableCopies = b.totalCopies;
    b.borrowCount = 0;

    if (!insertIntoHash(b)) {
        printf("❌ Failed to add book.\n");
        return;
    }

    rebuildBSTFromHash();
    printf("✅ Book added successfully!\n");
}

void displayAllBooksSorted() {
    if (!bstRoot) {
        printf("\nNo books found.\n");
        return;
    }
    printf("\n===== All Books (Sorted by Title) =====\n");
    bstInorderDisplay(bstRoot);
    printf("\n======================================\n");
}

void searchBookById() {
    char id[20];
    printf("\nEnter Book ID to search: ");
    safeReadLine(id, sizeof(id));

    HashNode* h = findById(id);
    if (!h) {
        printf("❌ Book not found.\n");
        return;
    }

    Book* b = &h->data;
    printf("\n✅ Book Found:\n");
    printf("ID: %s\nTitle: %s\nAuthor: %s\nCategory: %s\nYear: %d\nCopies: %d (Available: %d)\nBorrowCount: %d\n",
           b->id, b->title, b->author, b->category, b->year, b->totalCopies, b->availableCopies, b->borrowCount);
}

void updateBook() {
    char id[20];
    printf("\nEnter Book ID to update: ");
    safeReadLine(id, sizeof(id));

    HashNode* h = findById(id);
    if (!h) {
        printf("❌ Book not found.\n");
        return;
    }

    Book* b = &h->data;
    printf("\nUpdating book: %s (%s)\n", b->title, b->id);

    printf("New Title (leave blank to keep): ");
    char tmp[MAX_STR]; safeReadLine(tmp, sizeof(tmp));
    if (strlen(tmp) > 0) strcpy(b->title, tmp);

    printf("New Author (leave blank to keep): ");
    safeReadLine(tmp, sizeof(tmp));
    if (strlen(tmp) > 0) strcpy(b->author, tmp);

    printf("New Category (leave blank to keep): ");
    safeReadLine(tmp, sizeof(tmp));
    if (strlen(tmp) > 0) strcpy(b->category, tmp);

    printf("New Year (enter -1 to keep): ");
    int y; scanf("%d", &y); getchar();
    if (y != -1) b->year = y;

    printf("New Total Copies (enter -1 to keep): ");
    int tc; scanf("%d", &tc); getchar();
    if (tc != -1) {
        int issued = b->totalCopies - b->availableCopies;
        if (tc < issued) {
            printf("❌ Total copies cannot be less than issued copies (%d).\n", issued);
        } else {
            b->totalCopies = tc;
            b->availableCopies = tc - issued;
        }
    }

    rebuildBSTFromHash();
    printf("✅ Book updated!\n");
}

void deleteBook() {
    char id[20];
    printf("\nEnter Book ID to delete: ");
    safeReadLine(id, sizeof(id));

    HashNode* h = findById(id);
    if (!h) {
        printf("❌ Book not found.\n");
        return;
    }

    if (deleteFromHash(id)) {
        rebuildBSTFromHash();
        printf("✅ Book deleted!\n");
    } else {
        printf("❌ Delete failed.\n");
    }
}

void issueBook() {
    char id[20];
    printf("\nEnter Book ID to issue: ");
    safeReadLine(id, sizeof(id));

    HashNode* h = findById(id);
    if (!h) {
        printf("❌ Book not found.\n");
        return;
    }

    Book* b = &h->data;
    if (b->availableCopies > 0) {
        b->availableCopies--;
        b->borrowCount++;
        printf("✅ Book issued: %s\n", b->title);
    } else {
        char borrower[MAX_STR];
        printf("⚠️ No copies available. Enter borrower name to add to waiting list: ");
        safeReadLine(borrower, sizeof(borrower));
        enqueue(&waitQueue, id, borrower);
        printf("✅ Added to waiting list.\n");
    }
}

void returnBook() {
    char id[20];
    printf("\nEnter Book ID to return: ");
    safeReadLine(id, sizeof(id));

    HashNode* h = findById(id);
    if (!h) {
        printf("❌ Book not found.\n");
        return;
    }

    Book* b = &h->data;
    int issued = b->totalCopies - b->availableCopies;
    if (issued <= 0) {
        printf("⚠️ This book is not currently issued.\n");
        return;
    }

    b->availableCopies++;
    printf("✅ Book returned: %s\n", b->title);

    // Auto-issue to next waiting borrower for the same book
    if (!isQueueEmpty(&waitQueue) && b->availableCopies > 0) {
        // We will scan queue by rotating (simple for small project)
        int n = 0;
        QNode* cur = waitQueue.front;
        while (cur) { n++; cur = cur->next; }

        for (int i = 0; i < n; i++) {
            char bid[20], borrower[MAX_STR];
            dequeue(&waitQueue, bid, borrower);

            if (strcmp(bid, id) == 0 && b->availableCopies > 0) {
                b->availableCopies--;
                b->borrowCount++;
                printf("✅ Auto-issued to waiting borrower: %s\n", borrower);
                break;
            } else {
                // put back if not match
                enqueue(&waitQueue, bid, borrower);
            }
        }
    }
}

void showWaitingList() {
    if (isQueueEmpty(&waitQueue)) {
        printf("\nWaiting list is empty.\n");
        return;
    }

    printf("\n===== Waiting List (FIFO) =====\n");
    QNode* cur = waitQueue.front;
    while (cur) {
        HashNode* h = findById(cur->bookId);
        printf("BookID: %s | Title: %s | Borrower: %s\n",
               cur->bookId,
               h ? h->data.title : "(deleted book)",
               cur->borrower);
        cur = cur->next;
    }
    printf("================================\n");
}

// -------------------- Main Menu --------------------
void initSystem() {
    for (int i = 0; i < TABLE_SIZE; i++) hashTable[i] = NULL;
    initQueue(&waitQueue);
}

void printMenu() {
    printf("\n========== BOOK MANAGEMENT SYSTEM (C + DSA) ==========\n");
    printf("1. Add Book\n");
    printf("2. Display All Books (Sorted by Title)\n");
    printf("3. Search Book by ID\n");
    printf("4. Update Book\n");
    printf("5. Delete Book\n");
    printf("6. Issue Book\n");
    printf("7. Return Book\n");
    printf("8. Show Waiting List\n");
    printf("9. Exit\n");
    printf("Choose: ");
}

int main() {
    initSystem();
    int choice;

    while (1) {
        printMenu();
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            return 0;
        }
        getchar(); // consume newline

        switch (choice) {
            case 1: addBook(); break;
            case 2: displayAllBooksSorted(); break;
            case 3: searchBookById(); break;
            case 4: updateBook(); break;
            case 5: deleteBook(); break;
            case 6: issueBook(); break;
            case 7: returnBook(); break;
            case 8: showWaitingList(); break;
            case 9: printf("Goodbye!\n"); return 0;
            default: printf("❌ Invalid choice.\n");
        }
    }
    return 0;
}
