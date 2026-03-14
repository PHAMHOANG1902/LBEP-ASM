#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

struct Book {
    char id[7];
    char title[100];
    char author[100];
};

struct Book books[MAX];
int count = 0;

void menu() {
    printf("\n===== LIBRARY MANAGEMENT =====\n");
    printf("1. Add new book\n");
    printf("2. Display books\n");
    printf("3. Search book by ID\n");
    printf("4. Delete book\n");
    printf("5. Update book\n");
    printf("6. Save to file\n");
    printf("0. Exit\n");
}

int validID(char id[]) {

    if(strlen(id) != 6)
        return 0;

    if(!isalpha(id[0]) || !isalpha(id[1]))
        return 0;

    for(int i=2;i<6;i++){
        if(!isdigit(id[i]))
            return 0;
    }

    return 1;
}

int validName(char str[]) {

    if(strlen(str) == 0)
        return 0;

    for(int i=0;i<strlen(str);i++) {
        if(!isalnum(str[i]) && str[i] != ' ')
            return 0;
    }

    return 1;
}

int findBook(char id[]) {

    for(int i=0;i<count;i++) {
        if(strcmp(books[i].id,id)==0)
            return i;
    }

    return -1;
}

void addBook() {

    struct Book b;

    do {
        printf("Enter ID (XXYYYY): ");
        scanf("%s", b.id);
    } while(!validID(b.id));

    if(findBook(b.id) != -1) {
        printf("ID already exists!\n");
        return;
    }

    getchar();

    do {
        printf("Enter title: ");
        fgets(b.title,100,stdin);
        b.title[strcspn(b.title,"\n")] = 0;
    } while(!validName(b.title));

    do {
        printf("Enter author: ");
        fgets(b.author,100,stdin);
        b.author[strcspn(b.author,"\n")] = 0;
    } while(!validName(b.author));

    books[count++] = b;

    printf("Book added successfully!\n");
}

void displayBooks() {

    if(count == 0) {
        printf("No books available\n");
        return;
    }

    printf("\n===== BOOK LIST =====\n");

    for(int i=0;i<count;i++) {

        printf("\nBook %d\n",i+1);
        printf("ID: %s\n",books[i].id);
        printf("Title: %s\n",books[i].title);
        printf("Author: %s\n",books[i].author);
    }
}

void searchBook() {

    char id[7];

    printf("Enter ID to search: ");
    scanf("%s",id);

    int pos = findBook(id);

    if(pos == -1) {
        printf("Book not found\n");
        return;
    }

    printf("\nBook found\n");
    printf("ID: %s\n",books[pos].id);
    printf("Title: %s\n",books[pos].title);
    printf("Author: %s\n",books[pos].author);
}

void deleteBook() {

    char id[7];

    printf("Enter ID to delete: ");
    scanf("%s",id);

    int pos = findBook(id);

    if(pos == -1) {
        printf("Book not found\n");
        return;
    }

    for(int i=pos;i<count-1;i++) {
        books[i] = books[i+1];
    }

    count--;

    printf("Book deleted successfully\n");

    displayBooks();
}

void updateBook() {

    char id[7];

    printf("Enter ID to update: ");
    scanf("%s",id);

    int pos = findBook(id);

    if(pos == -1) {
        printf("Book not found\n");
        return;
    }

    getchar();

    do {
        printf("Enter new title: ");
        fgets(books[pos].title,100,stdin);
        books[pos].title[strcspn(books[pos].title,"\n")] = 0;
    } while(!validName(books[pos].title));

    do {
        printf("Enter new author: ");
        fgets(books[pos].author,100,stdin);
        books[pos].author[strcspn(books[pos].author,"\n")] = 0;
    } while(!validName(books[pos].author));

    printf("Book updated successfully\n");

    displayBooks();
}

void saveToFile() {

    FILE *f = fopen("books.txt","w");

    if(f == NULL) {
        printf("Cannot open file\n");
        return;
    }

    for(int i=0;i<count;i++) {

        fprintf(f,"%s|%s|%s\n",
                books[i].id,
                books[i].title,
                books[i].author);
    }

    fclose(f);

    printf("Data saved to books.txt\n");
}

int main() {

    int choice;

    do {

        menu();

        printf("Choose: ");
        scanf("%d",&choice);

        switch(choice) {

            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3: searchBook(); break;
            case 4: deleteBook(); break;
            case 5: updateBook(); break;
            case 6: saveToFile(); break;
            case 0: printf("Goodbye!\n"); break;
            default: printf("Invalid choice\n");

        }

    } while(choice != 0);

    return 0;
}