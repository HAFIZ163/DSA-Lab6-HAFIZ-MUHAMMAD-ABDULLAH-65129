#include <iostream>
#include <string>
#include <stack>

using namespace std;

struct Book {
    int id;
    string title;
    string author;
};

// dynamic book array
const int capacity = 10;
Book* books = new Book[capacity];
int bookCount = 0;

stack<int> deletedStack;

// Push to stack
void push(int id) {
    deletedStack.push(id);
}

// Pop from stack
int pop() {
    if (!deletedStack.empty()) {
        int id = deletedStack.top();
        deletedStack.pop();
        return id;
    }
    return -1;
}

// Add a new book
void addBook() {
    if (bookCount == capacity) {
        cout << "Library is full. Cannot add more books.\n";
        return;
    }

    cout << "\nEnter Book ID (integer): ";
    int idInput;
    cin >> idInput;

    Book* b = &books[bookCount];
    b->id = idInput;

    cout << "Enter Book Title (one word): ";
    cin >> b->title;

    cout << "Enter Author Name (one word): ";
    cin >> b->author;

    bookCount++;
    cout << "Book added successfully.\n";
}

// Delete book
void deleteBook() {
    if (bookCount == 0) {
        cout << "No books to delete.\n";
        return;
    }

    cout << "\nEnter Book ID to delete: ";
    int idToDelete;
    cin >> idToDelete;

    for (int i = 0; i < bookCount; i++) {
        if (books[i].id == idToDelete) {
            push(idToDelete);

            for (int j = i; j < bookCount - 1; j++) {
                books[j] = books[j + 1];
            }
            bookCount--;
            cout << "Book deleted successfully.\n";
            return;
        }
    }
    cout << "Book ID not found.\n";
}

// Undo last deleted book
void undoDelete() {
    int restoredId = pop();
    if (restoredId == -1) {
        cout << "No deleted books to restore.\n";
        return;
    }

    if (bookCount == capacity) {
        cout << "Library is full. Cannot undo delete.\n";
        return;
    }

    Book* b = &books[bookCount];
    b->id = restoredId;
    b->title = "UNKNOWN";
    b->author = "UNKNOWN";
    bookCount++;

    cout << "Undo successful. Book with ID " << restoredId << " restored with placeholder data.\n";
}

// Search for book
void searchBook() {
    if (bookCount == 0) {
        cout << "No books available.\n";
        return;
    }

    cout << "\nEnter Book ID to search: ";
    int idSearch;
    cin >> idSearch;

    Book* found = nullptr;

    for (int i = 0; i < bookCount; i++) {
        if (books[i].id == idSearch) {
            found = &books[i];
            break;
        }
    }

    if (found != nullptr) {
        cout << "Book Found:\n";
        cout << "ID: " << found->id << "\n";
        cout << "Title: " << found->title << "\n";
        cout << "Author: " << found->author << "\n";
    } else {
        cout << "Book not found.\n";
    }
}

// Display all books using 2D array
void displayAllBooks() {
    if (bookCount == 0) {
        cout << "No books available.\n";
        return;
    }

    const int rows = 11;
    const int cols = 3;
    string table[rows][cols];

    // Header
    table[0][0] = "ID";
    table[0][1] = "Title";
    table[0][2] = "Author";

    // Fill table
    for (int i = 0; i < bookCount && i + 1 < rows; i++) {
        table[i + 1][0] = to_string(books[i].id);
        table[i + 1][1] = books[i].title;
        table[i + 1][2] = books[i].author;
    }

    cout << "\nLibrary Books:\n";
    for (int r = 0; r <= bookCount && r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            cout << table[r][c] << "\t";
        }
        cout << "\n";
    }
}

int main() {
    int choice;

    do {
        cout << "\n--- Mini Library Menu ---\n";
        cout << "1. Add Book\n";
        cout << "2. Delete Book\n";
        cout << "3. Undo Delete\n";
        cout << "4. Search Book\n";
        cout << "5. Display All Books\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addBook();
                break;
            case 2:
                deleteBook();
                break;
            case 3:
                undoDelete();
                break;
            case 4:
                searchBook();
                break;
            case 5:
                displayAllBooks();
                break;
            case 6:
                cout << "Exiting program. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 6);

    delete[] books;
    return 0;
}

