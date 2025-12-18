#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <ctime>
#include <cstdio>

using namespace std;

// ================= BOOK CLASS =================
class Book {
public:
    int id;
    string title, author;
    bool issued;

    void input() {
        cout << "Enter Book ID: ";
        cin >> id;
        cin.ignore();
        cout << "Enter Title: ";
        getline(cin, title);
        cout << "Enter Author: ";
        getline(cin, author);
        issued = false;
    }

    void save() {
        ofstream out("books.txt", ios::app);
        out << id << "|" << title << "|" << author << "|" << issued << endl;
        out.close();
    }

    void displayRow() {
        cout << left << setw(10) << id
             << setw(25) << title
             << setw(20) << author
             << setw(15) << (issued ? "Issued" : "Available") << endl;
    }
};

// ================= STUDENT CLASS =================
class Student {
public:
    int sid;
    string name;
    int fine;
    time_t issueDate;

    void input() {
        cout << "Enter Student ID: ";
        cin >> sid;
        cin.ignore();
        cout << "Enter Student Name: ";
        getline(cin, name);
        fine = 0;
        issueDate = 0;
    }

    void save() {
        ofstream out("students.txt", ios::app);
        out << sid << "|" << name << "|" << fine << "|" << issueDate << endl;
        out.close();
    }

    void calculateFine() {
        if (issueDate == 0) {
            fine = 0;
            return;
        }
        time_t now = time(0);
        int days = difftime(now, issueDate) / (60 * 60 * 24);
        fine = (days > 7) ? (days - 7) * 50 : 0;
    }

    void displayRow() {
        calculateFine();
        cout << left << setw(10) << sid
             << setw(25) << name
             << "Rs. " << fine << endl;
    }
};

// ================= LOGIN SYSTEM =================
bool login(string role) {
    string user, pass;
    cout << "\n===== " << role << " LOGIN =====\n";
    cout << "Username: ";
    cin >> user;
    cout << "Password: ";
    cin >> pass;

    if (role == "Admin" && user == "admin" && pass == "1234") return true;
    if (role == "Staff" && user == "staff" && pass == "1111") return true;
    if (role == "Student" && user == "student" && pass == "0000") return true;

    cout << "Invalid Login!\n";
    return false;
}

// ================= VIEW ALL BOOKS =================
void viewBooks() {
    Book b;
    ifstream in("books.txt");

    cout << "\n-------------------------------------------------------------\n";
    cout << left << setw(10) << "ID"
         << setw(25) << "Title"
         << setw(20) << "Author"
         << setw(15) << "Status\n";
    cout << "-------------------------------------------------------------\n";

    while (in >> b.id) {
        in.ignore();
        getline(in, b.title, '|');
        getline(in, b.author, '|');
        in >> b.issued;
        b.displayRow();
    }
    in.close();
}

// ================= ISSUE BOOK =================
void issueBook() {
    int sid, bid;
    Student s;
    Book b;
    bool studentFound = false, bookFound = false;

    cout << "Enter Student ID: ";
    cin >> sid;
    cout << "Enter Book ID: ";
    cin >> bid;

    ifstream sin("students.txt");
    ofstream sout("stemp.txt");

    while (sin >> s.sid) {
        sin.ignore();
        getline(sin, s.name, '|');
        sin >> s.fine;
        sin.ignore();
        sin >> s.issueDate;

        if (s.sid == sid) {
            if (s.issueDate != 0) {
                cout << "Student already has a book issued!\n";
                sout << s.sid << "|" << s.name << "|" << s.fine << "|" << s.issueDate << endl;
                sin.close(); sout.close();
                remove("stemp.txt");
                return;
            }
            s.issueDate = time(0);
            studentFound = true;
        }
        sout << s.sid << "|" << s.name << "|" << s.fine << "|" << s.issueDate << endl;
    }
    sin.close(); sout.close();
    rename("stemp.txt", "students.txt");

    ifstream bin("books.txt");
    ofstream bout("btemp.txt");

    while (bin >> b.id) {
        bin.ignore();
        getline(bin, b.title, '|');
        getline(bin, b.author, '|');
        bin >> b.issued;

        if (b.id == bid && !b.issued) {
            b.issued = true;
            bookFound = true;
        }
        bout << b.id << "|" << b.title << "|" << b.author << "|" << b.issued << endl;
    }
    bin.close(); bout.close();
    rename("btemp.txt", "books.txt");

    if (studentFound && bookFound)
        cout << "Book Issued Successfully!\n";
    else
        cout << "Issue Failed!\n";
}

// ================= RETURN BOOK =================
void returnBook() {
    int sid;
    Student s;
    cout << "Enter Student ID: ";
    cin >> sid;

    ifstream in("students.txt");
    ofstream out("temp.txt");
    bool found = false;

    while (in >> s.sid) {
        in.ignore();
        getline(in, s.name, '|');
        in >> s.fine;
        in.ignore();
        in >> s.issueDate;

        if (s.sid == sid && s.issueDate != 0) {
            s.calculateFine();
            s.issueDate = 0;
            found = true;
            cout << "Book Returned. Fine: Rs. " << s.fine << endl;
        }
        out << s.sid << "|" << s.name << "|" << s.fine << "|" << s.issueDate << endl;
    }
    in.close(); out.close();
    rename("temp.txt", "students.txt");

    if (!found)
        cout << "No issued book found!\n";
}

// ================= ADMIN PANEL =================
void adminPanel() {
    Book b;
    Student s;
    int ch;

    do {
        cout << "\n===== ADMIN MENU =====";
        cout << "\n1. Add Book";
        cout << "\n2. Add Student";
        cout << "\n3. View Students";
        cout << "\n4. View Books";
        cout << "\n5. Exit";
        cout << "\nChoice: ";
        cin >> ch;

        if (ch == 1) { b.input(); b.save(); }
        else if (ch == 2) { s.input(); s.save(); }
        else if (ch == 3) {
            ifstream in("students.txt");
            cout << left << setw(10) << "ID" << setw(25) << "Name" << "Fine\n";
            while (in >> s.sid) {
                in.ignore();
                getline(in, s.name, '|');
                in >> s.fine;
                in.ignore();
                in >> s.issueDate;
                s.displayRow();
            }
            in.close();
        }
        else if (ch == 4) viewBooks();

    } while (ch != 5);
}

// ================= STAFF PANEL =================
void staffPanel() {
    int ch;
    do {
        cout << "\n===== STAFF MENU =====";
        cout << "\n1. Issue Book";
        cout << "\n2. Return Book";
        cout << "\n3. View Books";
        cout << "\n4. Exit";
        cout << "\nChoice: ";
        cin >> ch;

        if (ch == 1) issueBook();
        else if (ch == 2) returnBook();
        else if (ch == 3) viewBooks();

    } while (ch != 4);
}

// ================= STUDENT PANEL =================
void studentPanel() {
    Student s;
    int id;
    cout << "Enter Student ID: ";
    cin >> id;

    ifstream in("students.txt");
    while (in >> s.sid) {
        in.ignore();
        getline(in, s.name, '|');
        in >> s.fine;
        in.ignore();
        in >> s.issueDate;

        if (s.sid == id) {
            s.displayRow();
            in.close();
            return;
        }
    }
    cout << "Record not found!\n";
    in.close();
}

// ================= MAIN =================
int main() {
    int choice;
    do {
        cout << "\n===== LIBRARY MANAGEMENT SYSTEM =====";
        cout << "\n1. Admin Login";
        cout << "\n2. Staff Login";
        cout << "\n3. Student Login";
        cout << "\n4. Exit";
        cout << "\nEnter Choice: ";
        cin >> choice;

        if (choice == 1 && login("Admin")) adminPanel();
        else if (choice == 2 && login("Staff")) staffPanel();
        else if (choice == 3 && login("Student")) studentPanel();

    } while (choice != 4);

    return 0;
}
