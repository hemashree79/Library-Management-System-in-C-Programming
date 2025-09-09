#include <stdio.h>
#include <string.h>
#include <time.h>  // For date handling

#define MAX_BOOKS 100
#define MAX_STUDENTS 50
#define MAX_BORROWED 5  // This macro defines the max number of books a student can borrow

// Book structure updated with author and due date
typedef struct {
    int id, quantity, borrowed;
    char title[50];
    char author[50];
} Book;

// Student structure with borrow history and borrowed books
typedef struct {
    int id, borrowCount;
    int borrowedBooks[MAX_BORROWED];
    char name[50];
    struct tm dueDates[MAX_BORROWED];  // Added due date for each borrowed book
} Student;

Book books[MAX_BOOKS];
Student students[MAX_STUDENTS];
int bookCount = 0, studentCount = 0;

// Function Declarations (Add these to fix implicit function declaration warnings)
void addStudent();
void viewRecords();
void addBook();
void borrowBook();
void returnBook();
int calculateFine(struct tm dueDate);
void menu();

// Function to calculate fine based on due date and return date
int calculateFine(struct tm dueDate) {
    time_t now = time(NULL);
    struct tm currentDate = *localtime(&now);

    // Calculate the difference between due date and current date (in days)
    int daysLate = (currentDate.tm_year - dueDate.tm_year) * 365 +
                   (currentDate.tm_mon - dueDate.tm_mon) * 30 +
                   (currentDate.tm_mday - dueDate.tm_mday);

    if (daysLate <= 0) {
        return 0;  // No fine if the book is returned on time or early
    }

    // Fine of $1 per day
    return daysLate;  // Fine of 1 per day late
}

// Add a book to the system
void addBook() {
    if (bookCount >= MAX_BOOKS) {
        printf("Library is full! Cannot add more books.\n");
        return;
    }

    Book *b = &books[bookCount++];
    printf("Enter Book ID: ");
    scanf("%d", &b->id);

    printf("Enter Book Title: ");
    scanf(" %[^\n]s", b->title);  // %[^\n]s allows reading the entire title with spaces

    printf("Enter Author Name: ");
    scanf(" %[^\n]s", b->author);  // %[^\n]s allows reading the entire author name with spaces

    printf("Enter Quantity: ");
    scanf("%d", &b->quantity);

    b->borrowed = 0;  // No books borrowed initially
    printf("Book added successfully!\n");
}

// Borrow a book
void borrowBook() {
    int sid, bid;
    printf("Enter Student ID: ");
    scanf("%d", &sid);
    printf("Enter Book ID: ");
    scanf("%d", &bid);

    Student *s = NULL;
    for (int i = 0; i < studentCount; i++) {
        if (students[i].id == sid) {
            s = &students[i];
            break;
        }
    }

    Book *b = NULL;
    for (int i = 0; i < bookCount; i++) {
        if (books[i].id == bid) {
            b = &books[i];
            break;
        }
    }

    if (!s || !b || b->borrowed >= b->quantity || s->borrowCount >= MAX_BORROWED) {
        printf("Cannot borrow the book.\n");
        return;
    }

    // Record the borrowed book
    s->borrowedBooks[s->borrowCount++] = bid;

    // Set due date (we'll assume 7 days for the due date)
    time_t now = time(NULL);
    struct tm dueDate = *localtime(&now);
    dueDate.tm_mday += 7;  // Set the due date to 7 days from today
    mktime(&dueDate);  // Normalize the date

    s->dueDates[s->borrowCount - 1] = dueDate;  // Store due date for the borrowed book

    b->borrowed++;  // Increment the borrowed count for the book
    printf("Book borrowed successfully! Due date: %d/%d/%d\n", dueDate.tm_mday, dueDate.tm_mon + 1, dueDate.tm_year + 1900);
}

// Return a book and calculate fine
void returnBook() {
    int sid, bid;
    printf("Enter Student ID: ");
    scanf("%d", &sid);
    printf("Enter Book ID: ");
    scanf("%d", &bid);

    Student *s = NULL;
    for (int i = 0; i < studentCount; i++) {
        if (students[i].id == sid) {
            s = &students[i];
            break;
        }
    }

    Book *b = NULL;
    for (int i = 0; i < bookCount; i++) {
        if (books[i].id == bid) {
            b = &books[i];
            break;
        }
    }

    if (!s || !b) {
        printf("Invalid student or book ID.\n");
        return;
    }

    // Check if student has borrowed the book
    int bookIndex = -1;
    for (int i = 0; i < s->borrowCount; i++) {
        if (s->borrowedBooks[i] == bid) {
            bookIndex = i;
            break;
        }
    }

    if (bookIndex == -1) {
        printf("This book was not borrowed by this student.\n");
        return;
    }

    // Calculate the fine for the overdue book
    int fine = calculateFine(s->dueDates[bookIndex]);
    if (fine > 0) {
        printf("Book returned late! Fine: $%d\n", fine);
    } else {
        printf("Book returned on time. No fine.\n");
    }

    // Update the system
    s->borrowCount--;  // Remove the borrowed book from the student's list
    b->borrowed--;  // Decrease the borrowed count for the book
    for (int i = bookIndex; i < s->borrowCount; i++) {
        s->borrowedBooks[i] = s->borrowedBooks[i + 1];  // Shift borrowed books
        s->dueDates[i] = s->dueDates[i + 1];  // Shift due dates
    }
    printf("Book returned successfully!\n");
}

// Add a student
void addStudent() {
    if (studentCount >= MAX_STUDENTS) {
        printf("Student list is full! Cannot add more students.\n");
        return;
    }

    Student *s = &students[studentCount++];
    printf("Enter Student ID: ");
    scanf("%d", &s->id);

    printf("Enter Student Name: ");
    scanf(" %[^\n]s", s->name);  // %[^\n]s allows reading the entire name with spaces

    s->borrowCount = 0;  // Initialize borrow count to 0
    printf("Student added successfully!\n");
}

// View borrowed books of a student
void viewRecords() {
    int sid;
    printf("Enter Student ID: ");
    scanf("%d", &sid);

    Student *s = NULL;
    for (int i = 0; i < studentCount; i++) {
        if (students[i].id == sid) {
            s = &students[i];
            break;
        }
    }

    if (!s) {
        printf("Student not found.\n");
        return;
    }

    if (s->borrowCount == 0) {
        printf("No books borrowed by this student.\n");
        return;
    }

    printf("Student %d (%s) has borrowed the following books:\n", s->id, s->name);
    for (int i = 0; i < s->borrowCount; i++) {
        Book *b = &books[s->borrowedBooks[i]];
        printf("Book ID: %d, Title: %s, Author: %s, Due Date: %d/%d/%d\n",
               b->id, b->title, b->author, s->dueDates[i].tm_mday,
               s->dueDates[i].tm_mon + 1, s->dueDates[i].tm_year + 1900);
    }
}

// Main menu for the system
void menu() {
    int choice;
    while (1) {
        printf("\n----- Library Management System -----\n");
        printf("1. Add Book\n");
        printf("2. Add Student\n");
        printf("3. Borrow Book\n");
        printf("4. Return Book\n");
        printf("5. View Borrowed Books\n");
        printf("6. Exit\n");
        printf("-------------------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addBook(); break;
            case 2: addStudent(); break;
            case 3: borrowBook(); break;
            case 4: returnBook(); break;
            case 5: viewRecords(); break;
            case 6: printf("Exiting the system.Goodbye!\n"); return;
            default: printf("Invalid choice. Please try again.\n"); break;
        }
    }
}

int main() {
    menu();
    return 0;
}
