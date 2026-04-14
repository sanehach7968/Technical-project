#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class Book {
public:
    int id;
    string name;
    string author;
    bool issued;

    void input() {
        cout << "Enter Book ID: ";
        cin >> id;
        cin.ignore();

        cout << "Enter Book Name: ";
        getline(cin, name);

        cout << "Enter Author Name: ";
        getline(cin, author);

        issued = false;
    }

    void display() {
        cout << "\nBook ID: " << id;
        cout << "\nBook Name: " << name;
        cout << "\nAuthor: " << author;
        cout << "\nStatus: " << (issued ? "Issued" : "Available") << "\n";
    }
};

void addBook() {
    Book b;
    b.input();

    ofstream file("books.txt", ios::app);
    file << b.id << "|" << b.name << "|" << b.author << "|" << b.issued << "\n";
    file.close();

    cout << "\n✅ Book added successfully!\n";
}

void showBooks() {
    ifstream file("books.txt");
    string line;

    cout << "\n📚 Library Books List:\n";

    while (getline(file, line)) {
        cout << line << endl;
    }

    file.close();
}

void searchBook() {
    int searchId;
    cout << "Enter Book ID to search: ";
    cin >> searchId;

    ifstream file("books.txt");
    string line;
    bool found = false;

    while (getline(file, line)) {
        if (line.find(to_string(searchId)) != string::npos) {
            cout << "\n🔍 Book Found:\n" << line << endl;
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "\n❌ Book not found!\n";
    }

    file.close();
}

void menu() {
    cout << "\n========== LIBRARY MANAGEMENT SYSTEM ==========\n";
    cout << "1. Add Book\n";
    cout << "2. Show All Books\n";
    cout << "3. Search Book\n";
    cout << "4. Exit\n";
    cout << "=============================================\n";
}

int main() {
    int choice;

    do {
        menu();
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addBook();
                break;
            case 2:
                showBooks();
                break;
            case 3:
                searchBook();
                break;
            case 4:
                cout << "\n👋 Exiting program...\n";
                break;
            default:
                cout << "\n❌ Invalid choice!\n";
        }

    } while (choice != 4);

    return 0;
}