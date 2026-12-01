
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "books.dat"
#define MAX_BOOKS 1000

struct Book {
    int id;
    char title[100];
    char author[100];
    int quantity;
    int issued;
};

struct Book books[MAX_BOOKS];
int count = 0;

// Read book records from file
void loadBooks() {
    FILE *fp = fopen(FILE_NAME, "rb");

    if (fp == NULL) {
        count = 0;
        return;
    }

    count = 0;

    while (count < MAX_BOOKS &&
           fread(&books[count], sizeof(struct Book), 1, fp) == 1) {
        count++;
    }

    fclose(fp);
}

// Save book records to file
void saveBooks() {
    FILE *fp = fopen(FILE_NAME, "wb");

    if (fp == NULL) {
        printf("\nError saving book records!\n");
        return;
    }

    fwrite(books, sizeof(struct Book), count, fp);
    fclose(fp);
}

// Find a book using its ID
int findBook(int id) {
    for (int i = 0; i < count; i++) {
        if (books[i].id == id) {
            return i;
        }
    }
    return -1;
}

// Add a new book
void addBook() {
    if (count >= MAX_BOOKS) {
        printf("\nLibrary storage is full!\n");
        return;
    }

    struct Book b;

    printf("\nEnter Book ID: ");
    scanf("%d", &b.id);

    if (findBook(b.id) != -1) {
        printf("\nBook ID already exists!\n");
        return;
    }

    printf("Enter Book Title: ");
    scanf(" %99[^\n]", b.title);

    printf("Enter Author Name: ");
    scanf(" %99[^\n]", b.author);

    printf("Enter Quantity: ");
    scanf("%d", &b.quantity);

    if (b.quantity <= 0) {
        printf("\nQuantity must be greater than zero!\n");
        return;
    }

    b.issued = 0;
    books[count++] = b;

    saveBooks();

    printf("\nBook added successfully!\n");
}

// Display all books
void displayBooks() {
    if (count == 0) {
        printf("\nNo books available!\n");
        return;
    }

    printf("\n========== BOOK LIST ==========\n");

    printf("%-8s %-25s %-20s %-10s %-10s\n",
           "ID", "Title", "Author", "Quantity", "Issued");

    for (int i = 0; i < count; i++) {
        printf("%-8d %-25s %-20s %-10d %-10d\n",
               books[i].id,
               books[i].title,
               books[i].author,
               books[i].quantity,
               books[i].issued);
    }
}

// Search for a book
void searchBook() {
    int id;

    printf("\nEnter Book ID to search: ");
    scanf("%d", &id);

    int index = findBook(id);

    if (index == -1) {
        printf("\nBook not found!\n");
        return;
    }

    printf("\nBook Found!\n");
    printf("Book ID: %d\n", books[index].id);
    printf("Title: %s\n", books[index].title);
    printf("Author: %s\n", books[index].author);
    printf("Total Quantity: %d\n", books[index].quantity);
    printf("Issued Books: %d\n", books[index].issued);
    printf("Available Books: %d\n",
           books[index].quantity - books[index].issued);
}

// Issue a book
void issueBook() {
    int id;

    printf("\nEnter Book ID to issue: ");
    scanf("%d", &id);

    int index = findBook(id);

    if (index == -1) {
        printf("\nBook not found!\n");
        return;
    }

    if (books[index].issued >= books[index].quantity) {
        printf("\nSorry! No copies available.\n");
        return;
    }

    books[index].issued++;

    saveBooks();

    printf("\nBook issued successfully!\n");
}

// Return a book
void returnBook() {
    int id;

    printf("\nEnter Book ID to return: ");
    scanf("%d", &id);

    int index = findBook(id);

    if (index == -1) {
        printf("\nBook not found!\n");
        return;
    }

    if (books[index].issued <= 0) {
        printf("\nNo issued copies of this book!\n");
        return;
    }

    books[index].issued--;

    saveBooks();

    printf("\nBook returned successfully!\n");
}

// Delete a book
void deleteBook() {
    int id;

    printf("\nEnter Book ID to delete: ");
    scanf("%d", &id);

    int index = findBook(id);

    if (index == -1) {
        printf("\nBook not found!\n");
        return;
    }

    if (books[index].issued > 0) {
        printf("\nCannot delete! Some copies are still issued.\n");
        return;
    }

    for (int i = index; i < count - 1; i++) {
        books[i] = books[i + 1];
    }

    count--;

    saveBooks();

    printf("\nBook deleted successfully!\n");
}

// Main menu
int main() {
    int choice;

    loadBooks();

    do {
        printf("\n\n");
        printf("====================================\n");
        printf("      LIBRARY MANAGEMENT SYSTEM     \n");
        printf("====================================\n");

        printf("1. Add Book\n");
        printf("2. Display All Books\n");
        printf("3. Search Book\n");
        printf("4. Issue Book\n");
        printf("5. Return Book\n");
        printf("6. Delete Book\n");
        printf("7. Exit\n");

        printf("====================================\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("\nInvalid input! Please enter a number.\n");
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            continue;
        }

        switch (choice) {
            case 1:
                addBook();
                break;

            case 2:
                displayBooks();
                break;

            case 3:
                searchBook();
                break;

            case 4:
                issueBook();
                break;

            case 5:
                returnBook();
                break;

            case 6:
                deleteBook();
                break;

            case 7:
                printf("\nThank you for using Library Management System!\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while (choice != 7);

    return 0;
}
