#include <iostream>
#include <string>
#include <iomanip>
#include <ctime>
#include <algorithm>
#include <limits>
#include <fstream>

using namespace std;

#define MAX_LIMIT 100
#define MAX_LOG_LIMIT 500
#define ADMIN_PASS "1234"
#define MAX_BOOKS_PER_STUDENT 3

// ======================================================
// 1. DATA MODELS & DS NODES
// ======================================================

struct Book {
    int id;
    string title, author, category, dateAdded;
    double price;
    int totalQuantity, availableQuantity;
};

struct BookNode {
    Book data;
    BookNode* next;
};

struct Member {
    int id; // Integer ID
    string name, dept, phone, email, joinedDate;
};

struct MemberNode {
    Member data;
    MemberNode* next;
};

struct Log {
    int bookID;
    string bookTitle;
    int memberID;
    string memberName, issueDate, returnDate;
    bool isReturned;
};

// Global Store
Book bookRepo[MAX_LIMIT];
int totalBooks = 0;

BookNode* bookHead = nullptr;
MemberNode* memberHead = nullptr;
int totalMembers = 0;

Log issueLogs[MAX_LOG_LIMIT];
int totalLogs = 0;

// ======================================================
// 2. CORE UTILITIES & DS LOGIC
// ======================================================

void clearBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int getValidInt() {
    int val;
    while (!(cin >> val)) {
        cout << "[ERROR] Please enter a numeric value: ";
        clearBuffer();
    }
    return val;
}

string getSysTime() {
    time_t now = time(0);
    char* dt = ctime(&now);
    string s(dt);
    if (!s.empty() && s.back() == '\n') s.pop_back();
    return s;
}

void forceSortBooks() {
    for (int i = 0; i < totalBooks - 1; i++) {
        for (int j = 0; j < totalBooks - i - 1; j++) {
            if (bookRepo[j].id > bookRepo[j + 1].id) swap(bookRepo[j], bookRepo[j + 1]);
        }
    }
}

void syncLLFromRepo() {
    while(bookHead) { BookNode* temp = bookHead; bookHead = bookHead->next; delete temp; }
    if(totalBooks == 0) return;
    bookHead = new BookNode{bookRepo[0], nullptr};
    BookNode* curr = bookHead;
    for(int i = 1; i < totalBooks; i++) {
        curr->next = new BookNode{bookRepo[i], nullptr};
        curr = curr->next;
    }
}

// ======================================================
// 3. FIXED FILE OPERATIONS (Ensures Data Persistence)
// ======================================================

void saveAllData() {
    ofstream bf("books.txt"), mf("members.txt"), lf("logs.txt");

    // Save Books
    bf << totalBooks << endl;
    for(int i = 0; i < totalBooks; i++) {
        bf << bookRepo[i].id << endl << bookRepo[i].title << endl << bookRepo[i].author << endl
           << bookRepo[i].category << endl << bookRepo[i].price << endl << bookRepo[i].totalQuantity
           << endl << bookRepo[i].availableQuantity << endl << bookRepo[i].dateAdded << endl;
    }

    // Save Members
    mf << totalMembers << endl;
    MemberNode* temp = memberHead;
    while(temp != nullptr) {
        mf << temp->data.id << endl << temp->data.name << endl << temp->data.dept << endl
           << temp->data.phone << endl << temp->data.email << endl << temp->data.joinedDate << endl;
        temp = temp->next;
    }

    // Save Logs
    lf << totalLogs << endl;
    for(int i = 0; i < totalLogs; i++) {
        lf << issueLogs[i].bookID << endl << issueLogs[i].bookTitle << endl << issueLogs[i].memberID << endl
           << issueLogs[i].memberName << endl << issueLogs[i].issueDate << endl << issueLogs[i].returnDate << endl
           << issueLogs[i].isReturned << endl;
    }
}

void loadAllData() {
    ifstream bf("books.txt"), mf("members.txt"), lf("logs.txt");

    // Load Books
    if (bf >> totalBooks) {
        for(int i = 0; i < totalBooks; i++) {
            bf >> bookRepo[i].id; bf.ignore();
            getline(bf, bookRepo[i].title); getline(bf, bookRepo[i].author);
            getline(bf, bookRepo[i].category); bf >> bookRepo[i].price;
            bf >> bookRepo[i].totalQuantity >> bookRepo[i].availableQuantity; bf.ignore();
            getline(bf, bookRepo[i].dateAdded);
        }
    }

    // Load Members
    int mCount;
    if (mf >> mCount) {
        memberHead = nullptr; totalMembers = 0;
        for(int i = 0; i < mCount; i++) {
            Member m; mf >> m.id; mf.ignore();
            getline(mf, m.name); getline(mf, m.dept);
            getline(mf, m.phone); getline(mf, m.email); getline(mf, m.joinedDate);

            MemberNode* newNode = new MemberNode{m, nullptr};
            if(!memberHead || memberHead->data.id > m.id) { newNode->next = memberHead; memberHead = newNode; }
            else {
                MemberNode* cur = memberHead;
                while(cur->next && cur->next->data.id < m.id) cur = cur->next;
                newNode->next = cur->next; cur->next = newNode;
            }
            totalMembers++;
        }
    }

    // Load Logs
    if (lf >> totalLogs) {
        for(int i = 0; i < totalLogs; i++) {
            lf >> issueLogs[i].bookID; lf.ignore();
            getline(lf, issueLogs[i].bookTitle); lf >> issueLogs[i].memberID; lf.ignore();
            getline(lf, issueLogs[i].memberName); getline(lf, issueLogs[i].issueDate);
            getline(lf, issueLogs[i].returnDate); lf >> issueLogs[i].isReturned;
        }
    }
    bf.close(); mf.close(); lf.close();
    forceSortBooks();
    syncLLFromRepo();
}

int binarySearchBook(int id) {
    int low = 0, high = totalBooks - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (bookRepo[mid].id == id) return mid;
        if (bookRepo[mid].id < id) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

int findBookIdx(int id) {
    for (int i = 0; i < totalBooks; i++) if (bookRepo[i].id == id) return i;
    return -1;
}

int selectDS(string op) {
    cout << "\n>>>> Select Data Structure for " << op << " <<<<\n";
    cout << "1. Execute via Sorted Array\n2. Execute via Linked List\n3. Execute via Stack\n4. Execute via Queue\nChoice: ";
    int c = getValidInt(); return (c < 1 || c > 4) ? 1 : c;
}

// ======================================================
// 4. LIBRARIAN PANEL
// ======================================================

void librarianPanel() {
    system("cls");
    string pass; cout << "--- LIBRARIAN AUTHORIZATION ---\nPassword: "; cin >> pass;
    if (pass != ADMIN_PASS) { cout << "[ERROR] Wrong Password!\n"; clearBuffer(); cin.get(); return; }

    while (true) {
        system("cls");
        cout << "========================================================\n";
        cout << "           IIUC  LIBRARIAN CONTROL PANEL       \n";
        cout << "========================================================\n";
        cout << "System Time: " << getSysTime() << "\n\n";
        cout << "1. Add New Book Record      2. Delete Book Record\n";
        cout << "3. Search Book Record       4. Display Full Repository\n";
        cout << "5. Register New Member      6. Remove Registered Member\n";
        cout << "7. View Issue History       8. View Registered Members\n";
        cout << "9. Logout from Panel\nChoice: ";
        int choice = getValidInt(); if (choice == 9) break;

        switch (choice) {
            case 1: {
                if(totalBooks >= MAX_LIMIT) { cout << "[ERROR] Full!\n"; break; }
                int ds = selectDS("Add Book");
                int id; cout << "Enter Book ID: "; id = getValidInt();
                if(findBookIdx(id) != -1) { cout << "[ERROR] Duplicate ID!\n"; break; }
                Book b; b.id = id; clearBuffer();
                cout << "Title: "; getline(cin, b.title); cout << "Author: "; getline(cin, b.author);
                cout << "Category: "; getline(cin, b.category); cout << "Price: "; cin >> b.price;
                cout << "Quantity: "; b.totalQuantity = getValidInt();
                b.availableQuantity = b.totalQuantity; b.dateAdded = getSysTime();
                bookRepo[totalBooks++] = b;
                if(ds == 1) forceSortBooks();
                syncLLFromRepo(); saveAllData(); cout << "[SUCCESS] Added.\n"; break;
            }
            case 2: {
                if(totalBooks == 0) break;
                int ds = selectDS("Delete Book");
                int idx = -1;
                if(ds == 3) { idx = totalBooks - 1; cout << "[STACK POP] Removing Top.\n"; }
                else if(ds == 4) { idx = 0; cout << "[QUEUE DEQUEUE] Removing Front.\n"; }
                else { cout << "Enter Book ID: "; int id = getValidInt(); idx = findBookIdx(id); }

                if(idx != -1) {
                    bool issued = false;
                    for(int i=0; i<totalLogs; i++) if(issueLogs[i].bookID == bookRepo[idx].id && !issueLogs[i].isReturned) issued = true;
                    if(issued) { cout << "[ERROR] Book is issued. Cannot delete.\n"; break; }
                    for(int i=idx; i<totalBooks-1; i++) bookRepo[i] = bookRepo[i+1]; totalBooks--; cout << "[SUCCESS] Deleted.\n";
                } else cout << "[ERROR] Not Found.\n";
                syncLLFromRepo(); saveAllData(); break;
            }
            case 3: {
                int ds = selectDS("Search Book");
                int id; cout << "Enter ID: "; id = getValidInt();
                int idx = (ds == 1) ? binarySearchBook(id) : findBookIdx(id);
                if(idx != -1) cout << "[FOUND] " << bookRepo[idx].title << " (" << bookRepo[idx].availableQuantity << " available)" << endl;
                else cout << "[NOT FOUND]\n"; break;
            }
            case 4: {
                int ds = selectDS("Display Repo");
                if(ds == 1) forceSortBooks();
                cout << left << setw(32) << "DS Logic / Address" << setw(8) << "ID" << setw(20) << "Title" << setw(15) << "Author" << "Available" << endl;
                cout << "----------------------------------------------------------------------------------------------------\n";
                if(ds == 2) {
                    BookNode* t = bookHead;
                    while(t) {
                        string addr = "[Addr:" + to_string((long long)t % 10000) + "|Next:" + to_string((long long)t->next % 10000) + "]";
                        cout << left << setw(32) << addr << setw(8) << t->data.id << setw(20) << t->data.title << setw(15) << t->data.author << t->data.availableQuantity << endl;
                        t = t->next;
                    }
                } else if(ds == 3) {
                    for(int i=totalBooks-1; i>=0; i--) cout << left << setw(32) << (i==totalBooks-1?"[STACK TOP]":" ") << setw(8) << bookRepo[i].id << setw(20) << bookRepo[i].title << setw(15) << bookRepo[i].author << bookRepo[i].availableQuantity << endl;
                } else {
                    for(int i=0; i<totalBooks; i++) {
                        string m = " "; if(ds==4){ if(i==0) m="[QUEUE FRONT]"; else if(i==totalBooks-1) m="[QUEUE REAR]"; }
                        cout << left << setw(32) << m << setw(8) << bookRepo[i].id << setw(20) << bookRepo[i].title << setw(15) << bookRepo[i].author << bookRepo[i].availableQuantity << endl;
                    }
                }
                break;
            }
            case 5: {
                if(totalMembers >= MAX_LIMIT) { cout << "[ERROR] Full!\n"; break; }
                int ds = selectDS("Register Member");
                int mid; cout << "Member ID (Numeric): "; mid = getValidInt();
                MemberNode* temp = memberHead; bool dup = false;
                while(temp){ if(temp->data.id == mid) dup = true; temp = temp->next; }
                if(dup){ cout << "[ERROR] ID Exists!\n"; break; }
                Member m; m.id = mid; clearBuffer();
                cout << "Name: "; getline(cin, m.name); cout << "Dept: "; getline(cin, m.dept);
                cout << "Phone: "; getline(cin, m.phone); cout << "Email: "; getline(cin, m.email);
                m.joinedDate = getSysTime();
                MemberNode* newNode = new MemberNode{m, nullptr};
                if (!memberHead || memberHead->data.id > m.id) { newNode->next = memberHead; memberHead = newNode; }
                else { MemberNode* curr = memberHead; while (curr->next && curr->next->data.id < m.id) curr = curr->next; newNode->next = curr->next; curr->next = newNode; }
                totalMembers++; saveAllData(); cout << "[SUCCESS] Registered.\n"; break;
            }
            case 6: {
                int mid; cout << "Enter ID to Remove: "; mid = getValidInt();
                bool pending = false;
                for(int i=0; i<totalLogs; i++) if(issueLogs[i].memberID == mid && !issueLogs[i].isReturned) pending = true;
                if(pending) { cout << "[ERROR] Member has pending books!\n"; break; }
                MemberNode *curr = memberHead, *prev = nullptr;
                while(curr && curr->data.id != mid) { prev = curr; curr = curr->next; }
                if(curr) { if(!prev) memberHead = curr->next; else prev->next = curr->next; delete curr; totalMembers--; cout << "[SUCCESS] Removed.\n"; }
                else cout << "[ERROR] Not found.\n";
                saveAllData(); break;
            }
            case 7: {
                int ds = selectDS("History View");
                cout << left << setw(30) << "DS Logic" << setw(10) << "Book ID" << setw(20) << "Title" << setw(12) << "Mem. ID" << "Status" << endl;
                cout << "--------------------------------------------------------------------------------------------------\n";
                if(ds == 3) {
                    for(int i=totalLogs-1; i>=0; i--) cout << left << setw(30) << (i==totalLogs-1?"[STACK TOP]":" ") << setw(10) << issueLogs[i].bookID << setw(20) << issueLogs[i].bookTitle << setw(12) << issueLogs[i].memberID << (issueLogs[i].isReturned ? "Returned" : "Pending") << endl;
                } else {
                    for(int i=0; i<totalLogs; i++) {
                        string marker = " "; if(ds==4){ if(i==0) marker="[QUEUE FRONT]"; else if(i==totalLogs-1) marker="[QUEUE REAR]"; }
                        cout << left << setw(30) << marker << setw(10) << issueLogs[i].bookID << setw(20) << issueLogs[i].bookTitle << setw(12) << issueLogs[i].memberID << (issueLogs[i].isReturned ? "Returned" : "Pending") << endl;
                    }
                }
                break;
            }
            case 8: {
                int ds = selectDS("Members View");
                cout << left << setw(30) << "DS Logic / Address" << setw(10) << "ID" << setw(20) << "Name" << "Dept" << endl;
                cout << "--------------------------------------------------------------------------------------------------\n";
                MemberNode* t = memberHead;
                while(t) {
                    string dsInfo = (ds==2) ? "[Addr:" + to_string((long long)t % 10000) + "]" : " ";
                    cout << left << setw(30) << dsInfo << setw(10) << t->data.id << setw(20) << t->data.name << t->data.dept << endl; t = t->next;
                }
                break;
            }
        }
        cout << "\nPress Enter to continue..."; clearBuffer(); cin.get();
    }
}

// ======================================================
// 5. STUDENT PANEL
// ======================================================

void studentPanel() {
    system("cls");
    int sid; cout << "--- STUDENT LOG-IN ---\nEnter Member ID: "; sid = getValidInt();
    bool auth = false; MemberNode* t = memberHead;
    while(t) { if(t->data.id == sid) auth = true; t = t->next; }
    if(!auth) { cout << "[ERROR] ID Not Registered.\n"; clearBuffer(); cin.get(); return; }

    while (true) {
        system("cls");
        cout << "STUDENT PORTAL | Welcome Student ID: " << sid << " | " << getSysTime() << "\n\n";
        cout << "1. Search Book (Binary Search)\n2. View Catalog (Sorted Array)\n3. Issue Book Request\n4. Return Issued Book\n5. Logout\nChoice: ";
        int choice = getValidInt(); if (choice == 5) break;

        switch (choice) {
            case 1: {
                int bid; cout << "Enter Book ID: "; bid = getValidInt();
                int idx = binarySearchBook(bid);
                if(idx != -1) cout << "[FOUND] " << bookRepo[idx].title << " (" << bookRepo[idx].availableQuantity << " available)" << endl;
                else cout << "[NOT FOUND]\n"; break;
            }
            case 2: {
                forceSortBooks();
                cout << left << setw(8) << "ID" << setw(20) << "Title" << "Status" << endl;
                for(int i=0; i<totalBooks; i++) cout << left << setw(8) << bookRepo[i].id << setw(20) << bookRepo[i].title << (bookRepo[i].availableQuantity > 0 ? "Available" : "Stock Out") << endl;
                break;
            }
            case 3: {
                if(totalLogs >= MAX_LOG_LIMIT) { cout << "[ERROR] Log Full!\n"; break; }
                int currentActive = 0;
                for(int i=0; i<totalLogs; i++) if(issueLogs[i].memberID == sid && !issueLogs[i].isReturned) currentActive++;
                if(currentActive >= MAX_BOOKS_PER_STUDENT) { cout << "[ERROR] Limit of 3 books reached!\n"; break; }

                int bid; cout << "Enter Book ID: "; bid = getValidInt();
                bool holds = false;
                for(int i=0; i<totalLogs; i++) if(issueLogs[i].bookID == bid && issueLogs[i].memberID == sid && !issueLogs[i].isReturned) holds = true;
                int idx = findBookIdx(bid);
                if(holds) cout << "[ERROR] You already have this book issued.\n";
                else if(idx != -1 && bookRepo[idx].availableQuantity > 0) {
                    bookRepo[idx].availableQuantity--;
                    issueLogs[totalLogs++] = {bid, bookRepo[idx].title, sid, "Student", getSysTime(), "N/A", false};
                    saveAllData(); syncLLFromRepo(); cout << "[SUCCESS] Issued.\n";
                } else cout << "[ERROR] Unavailable.\n";
                break;
            }
            case 4: {
                int bid; cout << "Enter ID to Return: "; bid = getValidInt();
                bool f = false;
                for(int i=0; i<totalLogs; i++) {
                    if(issueLogs[i].bookID == bid && issueLogs[i].memberID == sid && !issueLogs[i].isReturned) {
                        issueLogs[i].isReturned = true;
                        issueLogs[i].returnDate = getSysTime();
                        int bIdx = findBookIdx(bid);
                        if(bIdx != -1) bookRepo[bIdx].availableQuantity++;
                        f = true; cout << "[SUCCESS] Book Returned Successfully.\n"; break;
                    }
                }
                if(f) { syncLLFromRepo(); saveAllData(); }
                else cout << "[ERROR] No active issue record found.\n";
                break;
            }
        }
        cout << "\nPress Enter to return..."; clearBuffer(); cin.get();
    }
}

// ======================================================
// 6. MAIN SYSTEM
// ======================================================

int main() {
    loadAllData();
    while (true) {
        system("cls");
        cout << "========================================================\n";
        cout << "           IIUC  LIBRARY MANAGEMENT SYSTEM       \n";
        cout << "========================================================\n";
        cout << "1. Librarian Access\n2. Student Access\n3. Exit System\nChoice: ";
        int c = getValidInt();
        if (c == 1) librarianPanel();
        else if (c == 2) studentPanel();
        else if (c == 3) { saveAllData(); break; }
    }
    return 0;
}
