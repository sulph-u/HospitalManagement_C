#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Book {
    int id;
    char title[100];
    char author[50];
    struct Book* next;
};

struct Book *head = NULL;

void addBook(int id, char* title, char* author) {
    struct Book* newBook = (struct Book*)malloc(sizeof(struct Book));
    newBook->id = id;
    strcpy(newBook->title, title);
    strcpy(newBook->author, author);
    newBook->next = head;
    head = newBook;
    printf("Book added successfully!\n");
}

void displayBooks() {
    struct Book* temp = head;
    
    if (temp == NULL) { 
         printf("Library is empty.\n");
    }
    while (temp != NULL) {
        printf("ID: %d , Title: %s , Author: %s\n", temp->id, temp->title, temp->author);
        temp = temp->next;
    }
}

int main() {
    int choice, id;
    char title[100], author[50];
    
    while (1) {
        printf("Enter your choice for what purpose you are here: ")
        printf("\n1. Add Book\n2. Display Books\n3. Exit ");
        scanf("%d", &choice);
        
        if (choice == 1) {
            printf("Enter ID: ");
            scanf("%d", &id);
            printf("Enter Title: ");
            scanf("%s", title);
            printf("Enter Author: ");
            scanf("%s", author);
            addBook(id, title, author);
        } else if (choice == 2) {
            displayBooks();
        } else if (choice == 3) {
            break;
        } else {
            printf("Invalid choice.\n");
        }
    }
    return 0;
}