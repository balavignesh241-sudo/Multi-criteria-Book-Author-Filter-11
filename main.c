
#include <stdio.h>
#include <string.h>

#define MAX 100

typedef struct {
    char title[50];
    char author[35];
    char genre[20];
    int year;
    float rating;
} BookDetail;

BookDetail books[MAX];
int count = 0;

// Add a book
void addBook() {
    if (count >= MAX) {
        printf("\nBook storage is full!\n");
        return;
    }

    printf("\nEnter book title: ");
    scanf(" %49[^\n]", books[count].title);

    printf("Enter author name: ");
    scanf(" %34[^\n]", books[count].author);

    printf("Enter genre: ");
    scanf(" %19[^\n]", books[count].genre);

    printf("Enter publication year: ");
    scanf("%d", &books[count].year);

    if (books[count].year < 1000 ||
        books[count].year > 2026) {
        printf("Invalid publication year!\n");
        return;
    }

    printf("Enter rating (0-5): ");
    scanf("%f", &books[count].rating);

    if (books[count].rating < 0 ||
        books[count].rating > 5) {
        printf("Invalid rating!\n");
        return;
    }

    count++;
    printf("\nBook added successfully!\n");
}

// Display all books
void displayBooks() {
    int i;

    if (count == 0) {
        printf("\nNo books available.\n");
        return;
    }

    printf("\n--- BOOK DETAILS ---\n");

    for (i = 0; i < count; i++) {
        printf("\nBook %d\n", i + 1);
        printf("Title  : %s\n", books[i].title);
        printf("Author : %s\n", books[i].author);
        printf("Genre  : %s\n", books[i].genre);
        printf("Year   : %d\n", books[i].year);
        printf("Rating : %.1f\n", books[i].rating);
    }
}

// Filter by genre
void filterGenre() {
    char genre[20];
    int i, found = 0;

    printf("Enter genre: ");
    scanf(" %19[^\n]", genre);

    for (i = 0; i < count; i++) {
        if (strcmp(books[i].genre, genre) == 0) {
            printf("\n%s | %s | %d | %.1f",
                   books[i].title, books[i].author,
                   books[i].year, books[i].rating);
            found++;
        }
    }

    if (!found)
        printf("\nNo books found in this genre.");

    printf("\n");
}

// Filter by author
void filterAuthor() {
    char author[35];
    int i, found = 0;

    printf("Enter author name: ");
    scanf(" %34[^\n]", author);

    for (i = 0; i < count; i++) {
        if (strcmp(books[i].author, author) == 0) {
            printf("\n%s | %s | %d | %.1f",
                   books[i].title, books[i].genre,
                   books[i].year, books[i].rating);
            found++;
        }
    }

    if (!found)
        printf("\nNo books found by this author.");

    printf("\n");
}

// Filter by minimum rating
void filterRating() {
    float minRating;
    int i, found = 0;

    printf("Enter minimum rating (0-5): ");
    scanf("%f", &minRating);

    if (minRating < 0 || minRating > 5) {
        printf("Invalid rating!\n");
        return;
    }

    for (i = 0; i < count; i++) {
        if (books[i].rating >= minRating) {
            printf("\n%s - Rating: %.1f",
                   books[i].title, books[i].rating);
            found++;
        }
    }

    if (!found)
        printf("\nNo matching books found.");

    printf("\n");
}

// Filter by publication year range
void filterYear() {
    int start, end, i, found = 0;

    printf("Enter starting year: ");
    scanf("%d", &start);

    printf("Enter ending year: ");
    scanf("%d", &end);

    if (start < 1000 || end > 2026 ||
        start > end) {
        printf("Invalid year range!\n");
        return;
    }

    for (i = 0; i < count; i++) {
        if (books[i].year >= start &&
            books[i].year <= end) {
            printf("\n%s - Year: %d",
                   books[i].title, books[i].year);
            found++;
        }
    }

    if (!found)
        printf("\nNo books found in this range.");

    printf("\n");
}

// Count books by genre or author
void countBooks() {
    int choice, i, total = 0;
    char search[35];

    printf("\n1. Count by Genre");
    printf("\n2. Count by Author");
    printf("\nEnter choice: ");
    scanf("%d", &choice);

    if (choice == 1 || choice == 2) {
        printf("Enter genre/author: ");
        scanf(" %34[^\n]", search);

        for (i = 0; i < count; i++) {
            if ((choice == 1 &&
                 strcmp(books[i].genre, search) == 0) ||
                (choice == 2 &&
                 strcmp(books[i].author, search) == 0)) {
                total++;
            }
        }

        printf("\nTotal matching books: %d\n", total);
    } else {
        printf("Invalid choice!\n");
    }
}

// Sort books
void sortBooks() {
    int choice, i, j;
    BookDetail temp;

    printf("\n1. Sort by Rating (High to Low)");
    printf("\n2. Sort by Year (Newest to Oldest)");
    printf("\nEnter choice: ");
    scanf("%d", &choice);

    if (choice != 1 && choice != 2) {
        printf("Invalid choice!\n");
        return;
    }

    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - i - 1; j++) {

            int swap = 0;

            if (choice == 1 &&
                books[j].rating < books[j + 1].rating)
                swap = 1;

            if (choice == 2 &&
                books[j].year < books[j + 1].year)
                swap = 1;

            if (swap) {
                temp = books[j];
                books[j] = books[j + 1];
                books[j + 1] = temp;
            }
        }
    }

    printf("\nBooks sorted successfully!\n");
    displayBooks();
}

// Main function
int main() {
    int choice;

    do {
        printf("\n===== BOOK MANAGEMENT SYSTEM =====");
        printf("\n1. Add Book");
        printf("\n2. Display All Books");
        printf("\n3. Filter by Genre");
        printf("\n4. Filter by Author");
        printf("\n5. Filter by Minimum Rating");
        printf("\n6. Filter by Year Range");
        printf("\n7. Count Books");
        printf("\n8. Sort Books");
        printf("\n9. Exit");

        printf("\n\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3: filterGenre(); break;
            case 4: filterAuthor(); break;
            case 5: filterRating(); break;
            case 6: filterYear(); break;
            case 7: countBooks(); break;
            case 8: sortBooks(); break;
            case 9: printf("\nThank you!\n"); break;
            default: printf("\nInvalid choice!\n");
        }

    } while (choice != 9);

    return 0;
}
 