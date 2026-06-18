#include <iostream>
#include <vector>
#include <string>

using namespace std;

class Book {
public:
    int id;
    string title;
    string author;
    int quantity;
};

vector<Book> books;

void addBook() {

    Book b;

    cout << "\nEnter Book ID: ";
    cin >> b.id;

    cin.ignore();

    cout << "Enter Book Title: ";
    getline(cin, b.title);

    cout << "Enter Author Name: ";
    getline(cin, b.author);

    cout << "Enter Quantity: ";
    cin >> b.quantity;

    books.push_back(b);

    cout << "\nBook Added Successfully!\n";
}

void displayBooks() {

    if (books.empty()) {

        cout << "\nNo Books Available!\n";

        return;
    }

    cout << "\n===== BOOK LIST =====\n";

    for (int i = 0; i < books.size(); i++) {

        cout << "\nBook ID : " << books[i].id;

        cout << "\nTitle   : " << books[i].title;

        cout << "\nAuthor  : " << books[i].author;

        cout << "\nQuantity: " << books[i].quantity;

        cout << "\n---------------------";
    }

    cout << endl;
}

void searchBook() {

    int id;

    cout << "\nEnter Book ID: ";

    cin >> id;

    for (int i = 0; i < books.size(); i++) {

        if (books[i].id == id) {

            cout << "\nBook Found!\n";

            cout << "Book ID : " << books[i].id << endl;

            cout << "Title   : " << books[i].title << endl;

            cout << "Author  : " << books[i].author << endl;

            cout << "Quantity: " << books[i].quantity << endl;

            return;
        }
    }

    cout << "\nBook Not Found!\n";
}

void deleteBook() {

    int id;

    cout << "\nEnter Book ID to Delete: ";

    cin >> id;

    for (int i = 0; i < books.size(); i++) {

        if (books[i].id == id) {

            books.erase(books.begin() + i);

            cout << "\nBook Deleted Successfully!\n";

            return;
        }
    }

    cout << "\nBook Not Found!\n";
}

int main() {

    int choice;

    do {

        cout << "\n\n===== LIBRARY MANAGEMENT SYSTEM =====\n";

        cout << "1. Add Book\n";

        cout << "2. Display All Books\n";

        cout << "3. Search Book\n";

        cout << "4. Delete Book\n";

        cout << "5. Exit\n";

        cout << "\nEnter Your Choice: ";

        cin >> choice;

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

            deleteBook();

            break;

        case 5:

            cout << "\nThank You!\n";

            break;

        default:

            cout << "\nInvalid Choice!\n";
        }

    } while (choice != 5);

    return 0;
}