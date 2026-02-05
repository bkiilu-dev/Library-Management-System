#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Book {
public:
    int id;
    string title;
    string author;
    bool available;
    Book(int id, string title, string author)
        : id(id), title(title), author(author), available(true) {}

    int getId() const { return id; }
    string getTitle() const { return title; }
    string getAuthor() const { return author; }
    bool isAvailable() const { return available; }

    void borrowBook() { available = false; }
    void returnBook() { available = true; }

    void display() const {
        cout << "ID: " << id
             << " | Title: " << title
             << " | Author: " << author
             << " | Status: " << (available ? "Available" : "Borrowed") << endl;
    }
};
class User {
public:
    int userId;
    string name;
    vector<int> borrowedBooks;
    User(int userId, string name)
        : userId(userId), name(name) {}

    int getUserId() const { return userId; }
    string getName() const { return name; }

    void borrowBook(int bookId) {
        borrowedBooks.push_back(bookId);
    }

    void returnBook(int bookId) {
        for (auto it = borrowedBooks.begin(); it != borrowedBooks.end(); ++it) {
            if (*it == bookId) {
                borrowedBooks.erase(it);
                break;
            }
        }
    }

    bool hasBorrowed(int bookId) const {
        for (int id : borrowedBooks)
            if (id == bookId) return true;
        return false;
    }
};
class Library {
public:
    vector<Book> books;
    vector<User> users;
    void addBook(const Book& book) {
        books.push_back(book);
    }

    void addUser(const User& user) {
        users.push_back(user);
    }

    Book* findBook(int bookId) {
        for (auto& book : books)
            if (book.getId() == bookId)
                return &book;
        return nullptr;
    }

    User* findUser(int userId) {
        for (auto& user : users)
            if (user.getUserId() == userId)
                return &user;
        return nullptr;
    }

    void searchByTitle(const string& title) {
        for (const auto& book : books)
            if (book.getTitle() == title)
                book.display();
    }

    void borrowBook(int userId, int bookId) {
        User* user = findUser(userId);
        Book* book = findBook(bookId);

        if (!user || !book) {
            cout << "User or Book not found.\n";
            return;
        }

        if (!book->isAvailable()) {
            cout << "Book is already borrowed.\n";
            return;
        }

        book->borrowBook();
        user->borrowBook(bookId);
        cout << "Book borrowed successfully.\n";
    }

    void returnBook(int userId, int bookId) {
        User* user = findUser(userId);
        Book* book = findBook(bookId);

        if (!user || !book || !user->hasBorrowed(bookId)) {
            cout << "Invalid return operation.\n";
            return;
        }

        book->returnBook();
        user->returnBook(bookId);
        cout << "Book returned successfully.\n";
    }

    void displayBooks() {
        for (const auto& book : books)
            book.display();
    }
};
int main() {
    Library library;

    // Add books
    library.addBook(Book(1, "C++ Programming", "Bjarne Stroustrup"));
    library.addBook(Book(2, "Data Structures", "Mark Allen Weiss"));

    // Add users
    library.addUser(User(101, "Brian"));
    library.addUser(User(102, "Alice"));

    cout << "\n--- All Books ---\n";
    library.displayBooks();

    cout << "\n--- Borrow Test (Positive) ---\n";
    library.borrowBook(101, 1);

    cout << "\n--- Borrow Test (Negative: Already Borrowed) ---\n";
    library.borrowBook(102, 1);

    cout << "\n--- Return Test (Positive) ---\n";
    library.returnBook(101, 1);

    cout << "\n--- Return Test (Negative: Not Borrowed) ---\n";
    library.returnBook(102, 1);

    return 0;
}
