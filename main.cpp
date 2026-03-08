#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

// =============================================
// DSA: Book structure
// =============================================
struct Book {
    int id;
    string title;
    string author;
    string genre;
    bool isAvailable;

    Book(int i, string t, string a, string g) {
        id = i;
        title = t;
        author = a;
        genre = g;
        isAvailable = true;
    }
};

// =============================================
// DSA: Member structure
// =============================================
struct Member {
    int id;
    string name;
    string phone;
    int booksIssued;

    Member(int i, string n, string p) {
        id = i;
        name = n;
        phone = p;
        booksIssued = 0;
    }
};

// =============================================
// DSA: Node for Linked List
// =============================================
struct Node {
    Book book;
    Node* next;
    Node(Book b) : book(b), next(nullptr) {}
};

// =============================================
// Library class - uses Linked List + Binary Search
// =============================================
class Library {
private:
    Node* head;           // Linked List head
    vector<Member> members;
    vector<pair<int,int>> issuedBooks; // {member_id, book_id}
    int bookCount;
    int memberCount;

public:
    Library() : head(nullptr), bookCount(0), memberCount(0) {
        // Add sample books
        addBook("C++ Programming", "Bjarne Stroustrup", "Technology");
        addBook("Data Structures", "Mark Allen Weiss", "Technology");
        addBook("Clean Code", "Robert Martin", "Technology");
        addBook("Wings of Fire", "APJ Abdul Kalam", "Biography");
        addBook("Rich Dad Poor Dad", "Robert Kiyosaki", "Finance");
    }

    // Add book to Linked List
    void addBook(string title, string author, string genre) {
        bookCount++;
        Book b(bookCount, title, author, genre);
        Node* newNode = new Node(b);
        // Insert at end of linked list
        if (!head) {
            head = newNode;
        } else {
            Node* temp = head;
            while (temp->next) temp = temp->next;
            temp->next = newNode;
        }
        cout << "Book added! ID: " << bookCount << endl;
    }

    // Display all books using Linked List traversal
    void viewAllBooks() {
        cout << "\n--- ALL BOOKS ---" << endl;
        cout << "ID\tTitle\t\t\tAuthor\t\t\tAvailable" << endl;
        cout << string(75, '-') << endl;
        Node* temp = head;
        while (temp) {
            cout << temp->book.id << "\t"
                 << temp->book.title << "\t\t"
                 << temp->book.author << "\t\t"
                 << (temp->book.isAvailable ? "Yes" : "No") << endl;
            temp = temp->next;
        }
    }

    // DSA: Binary Search on sorted book IDs
    Node* searchBookByID(int id) {
        // Collect all books into vector for binary search
        vector<Node*> books;
        Node* temp = head;
        while (temp) {
            books.push_back(temp);
            temp = temp->next;
        }

        // Binary search
        int low = 0, high = books.size() - 1;
        while (low <= high) {
            int mid = (low + high) / 2;
            if (books[mid]->book.id == id) return books[mid];
            else if (books[mid]->book.id < id) low = mid + 1;
            else high = mid - 1;
        }
        return nullptr;
    }

    // Add member
    void addMember(string name, string phone) {
        memberCount++;
        members.push_back(Member(memberCount, name, phone));
        cout << "Member added! ID: " << memberCount << endl;
    }

    // View all members
    void viewAllMembers() {
        cout << "\n--- ALL MEMBERS ---" << endl;
        cout << "ID\tName\t\tPhone\t\tBooks Issued" << endl;
        cout << string(55, '-') << endl;
        for (auto& m : members) {
            cout << m.id << "\t" << m.name << "\t\t"
                 << m.phone << "\t" << m.booksIssued << endl;
        }
    }

    // Issue book to member
    void issueBook(int memberId, int bookId) {
        // Find member
        Member* member = nullptr;
        for (auto& m : members) {
            if (m.id == memberId) { member = &m; break; }
        }
        if (!member) { cout << "Member not found!" << endl; return; }

        // Binary search for book
        Node* bookNode = searchBookByID(bookId);
        if (!bookNode) { cout << "Book not found!" << endl; return; }
        if (!bookNode->book.isAvailable) {
            cout << "Book already issued!" << endl; return;
        }

        // Issue book
        bookNode->book.isAvailable = false;
        member->booksIssued++;
        issuedBooks.push_back({memberId, bookId});
        cout << "Book issued successfully!" << endl;
        cout << "Book: " << bookNode->book.title << endl;
        cout << "Member: " << member->name << endl;
    }

    // Return book
    void returnBook(int memberId, int bookId) {
        // Find member
        Member* member = nullptr;
        for (auto& m : members) {
            if (m.id == memberId) { member = &m; break; }
        }
        if (!member) { cout << "Member not found!" << endl; return; }

        // Binary search for book
        Node* bookNode = searchBookByID(bookId);
        if (!bookNode) { cout << "Book not found!" << endl; return; }

        // Return book
        bookNode->book.isAvailable = true;
        member->booksIssued--;
        cout << "Book returned successfully!" << endl;
    }

    // Book menu
    void bookMenu() {
        int choice;
        do {
            cout << "\n===== BOOK MANAGEMENT =====" << endl;
            cout << "1. Add Book" << endl;
            cout << "2. View All Books" << endl;
            cout << "3. Search Book by ID" << endl;
            cout << "0. Back" << endl;
            cout << "Choice: ";
            cin >> choice;
            switch(choice) {
                case 1: {
                    string title, author, genre;
                    cout << "Title: "; cin.ignore(); getline(cin, title);
                    cout << "Author: "; getline(cin, author);
                    cout << "Genre: "; getline(cin, genre);
                    addBook(title, author, genre);
                    break;
                }
                case 2: viewAllBooks(); break;
                case 3: {
                    int id;
                    cout << "Enter Book ID: "; cin >> id;
                    Node* result = searchBookByID(id);
                    if (result) {
                        cout << "Found: " << result->book.title
                             << " by " << result->book.author << endl;
                    } else {
                        cout << "Book not found!" << endl;
                    }
                    break;
                }
                case 0: break;
                default: cout << "Invalid!" << endl;
            }
        } while (choice != 0);
    }

    // Member menu
    void memberMenu() {
        int choice;
        do {
            cout << "\n===== MEMBER MANAGEMENT =====" << endl;
            cout << "1. Add Member" << endl;
            cout << "2. View All Members" << endl;
            cout << "0. Back" << endl;
            cout << "Choice: ";
            cin >> choice;
            switch(choice) {
                case 1: {
                    string name, phone;
                    cout << "Name: "; cin.ignore(); getline(cin, name);
                    cout << "Phone: "; cin >> phone;
                    addMember(name, phone);
                    break;
                }
                case 2: viewAllMembers(); break;
                case 0: break;
                default: cout << "Invalid!" << endl;
            }
        } while (choice != 0);
    }

    // Issue/Return menu
    void issueMenu() {
        int choice;
        do {
            cout << "\n===== ISSUE / RETURN =====" << endl;
            cout << "1. Issue Book" << endl;
            cout << "2. Return Book" << endl;
            cout << "0. Back" << endl;
            cout << "Choice: ";
            cin >> choice;
            switch(choice) {
                case 1: {
                    int mid, bid;
                    viewAllMembers();
                    cout << "Member ID: "; cin >> mid;
                    viewAllBooks();
                    cout << "Book ID: "; cin >> bid;
                    issueBook(mid, bid);
                    break;
                }
                case 2: {
                    int mid, bid;
                    cout << "Member ID: "; cin >> mid;
                    cout << "Book ID: "; cin >> bid;
                    returnBook(mid, bid);
                    break;
                }
                case 0: break;
                default: cout << "Invalid!" << endl;
            }
        } while (choice != 0);
    }
};

// =============================================
// Main function
// =============================================
int main() {
    Library lib;

    // Add sample members
    lib.addMember("Jatin Kumar", "9058795503");
    lib.addMember("Rahul Sharma", "9876543210");

    int choice;
    do {
        cout << "\n==============================" << endl;
        cout << "   LIBRARY MANAGEMENT SYSTEM  " << endl;
        cout << "==============================" << endl;
        cout << "1. Book Management" << endl;
        cout << "2. Member Management" << endl;
        cout << "3. Issue / Return Book" << endl;
        cout << "0. Exit" << endl;
        cout << "Choice: ";
        cin >> choice;

        switch(choice) {
            case 1: lib.bookMenu(); break;
            case 2: lib.memberMenu(); break;
            case 3: lib.issueMenu(); break;
            case 0: cout << "Goodbye!" << endl; break;
            default: cout << "Invalid choice!" << endl;
        }
    } while (choice != 0);

    return 0;
}