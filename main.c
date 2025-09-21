#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URL_LENGTH 100

// Node definition
typedef struct Node {
    char url[MAX_URL_LENGTH];
    struct Node* prev;
    struct Node* next;
} Node;

// Doubly Linked List pointers
Node* head = NULL;
Node* tail = NULL;
Node* current = NULL;

// Function to create a new node
Node* createNode(char* url) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    strcpy(newNode->url, url);
    newNode->prev = NULL;
    newNode->next = NULL;
    return newNode;
}

// Visit a new website
void visitWebsite(char* url) {
    Node* newNode = createNode(url);

    if (head == NULL) {
        head = tail = current = newNode;
    } else {
        // If current is not at the end, remove forward history
        if (current != tail) {
            Node* temp = current->next;
            while (temp != NULL) {
                Node* toDelete = temp;
                temp = temp->next;
                free(toDelete);
            }
            current->next = NULL;
            tail = current;
        }

        current->next = newNode;
        newNode->prev = current;
        tail = current = newNode;
    }

    printf("Visited: %s\n", url);
}

// Display all history
void displayHistory() {
    Node* temp = head;
    if (!temp) {
        printf("No browsing history.\n");
        return;
    }

    printf("\n--- Browsing History ---\n");
    while (temp != NULL) {
        if (temp == current) {
            printf("-> %s (current)\n", temp->url);
        } else {
            printf("   %s\n", temp->url);
        }
        temp = temp->next;
    }
    printf("------------------------\n");
}

// Navigate backward
void goBack() {
    if (current && current->prev) {
        current = current->prev;
        printf("Moved back to: %s\n", current->url);
    } else {
        printf("No previous page.\n");
    }
}

// Navigate forward
void goForward() {
    if (current && current->next) {
        current = current->next;
        printf("Moved forward to: %s\n", current->url);
    } else {
        printf("No next page.\n");
    }
}

// Delete a website from history
void deleteWebsite(char* url) {
    Node* temp = head;
    while (temp != NULL) {
        if (strcmp(temp->url, url) == 0) {
            if (temp == head)
                head = temp->next;
            if (temp == tail)
                tail = temp->prev;
            if (temp->prev)
                temp->prev->next = temp->next;
            if (temp->next)
                temp->next->prev = temp->prev;
            if (current == temp)
                current = temp->prev ? temp->prev : temp->next;

            free(temp);
            printf("Deleted: %s\n", url);
            return;
        }
        temp = temp->next;
    }
    printf("Website not found in history.\n");
}

// Clear all history
void clearHistory() {
    Node* temp = head;
    while (temp != NULL) {
        Node* toDelete = temp;
        temp = temp->next;
        free(toDelete);
    }
    head = tail = current = NULL;
    printf("Browsing history cleared.\n");
}

// Linear search for a website
void searchWebsite(char* url) {
    Node* temp = head;
    int index = 0;
    while (temp != NULL) {
        if (strcmp(temp->url, url) == 0) {
            printf("Website found at position %d: %s\n", index, temp->url);
            return;
        }
        temp = temp->next;
        index++;
    }
    printf("Website not found in history.\n");
}

// Bubble sort to sort history alphabetically
void sortHistory() {
    if (!head || !head->next) return;

    int swapped;
    Node *ptr1;
    Node *lptr = NULL;

    do {
        swapped = 0;
        ptr1 = head;

        while (ptr1->next != lptr) {
            if (strcmp(ptr1->url, ptr1->next->url) > 0) {
                char temp[MAX_URL_LENGTH];
                strcpy(temp, ptr1->url);
                strcpy(ptr1->url, ptr1->next->url);
                strcpy(ptr1->next->url, temp);
                swapped = 1;
            }
            ptr1 = ptr1->next;
        }
        lptr = ptr1;
    } while (swapped);

    printf("History sorted alphabetically.\n");
}

// Menu
void displayMenu() {
    printf("\n=== Browser History Manager ===\n");
    printf("1. Visit New Website\n");
    printf("2. Go Back\n");
    printf("3. Go Forward\n");
    printf("4. Display History\n");
    printf("5. Delete Website\n");
    printf("6. Clear History\n");
    printf("7. Search Website\n");
    printf("8. Sort History (Alphabetically)\n");
    printf("0. Exit\n");
    printf("Choose an option: ");
}

// Main function
int main() {
    int choice;
    char url[MAX_URL_LENGTH];

    do {
        displayMenu();
        scanf("%d", &choice);
        getchar();  // consume newline after number

        switch (choice) {
            case 1:
                printf("Enter URL: ");
                fgets(url, MAX_URL_LENGTH, stdin);
                url[strcspn(url, "\n")] = 0;
                visitWebsite(url);
                break;
            case 2:
                goBack();
                break;
            case 3:
                goForward();
                break;
            case 4:
                displayHistory();
                break;
            case 5:
                printf("Enter URL to delete: ");
                fgets(url, MAX_URL_LENGTH, stdin);
                url[strcspn(url, "\n")] = 0;
                deleteWebsite(url);
                break;
            case 6:
                clearHistory();
                break;
            case 7:
                printf("Enter URL to search: ");
                fgets(url, MAX_URL_LENGTH, stdin);
                url[strcspn(url, "\n")] = 0;
                searchWebsite(url);
                break;
            case 8:
                sortHistory();
                break;
            case 0:
                printf("Exiting Browser History Manager.\n");
                clearHistory();
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }

    } while (choice != 0);

    return 0;
}
