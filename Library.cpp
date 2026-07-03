#include "Library.h"
#include <iostream>
using namespace std;

struct AVLNode {
    Book* bookPtr;
    AVLNode* left;
    AVLNode* right;
    int height;

    AVLNode(Book* b) {
        bookPtr = b;
        left = right = nullptr;
        height = 1;
    }
};

int getHeight(AVLNode* n) {
    if (n == nullptr) return 0;
    return n->height;
}

int getBalance(AVLNode* n) {
    if (n == nullptr) return 0;
    return getHeight(n->left) - getHeight(n->right);
}

AVLNode* rotateRight(AVLNode* y) {
    AVLNode* x = y->left;
    AVLNode* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;

    return x;
}

AVLNode* rotateLeft(AVLNode* x) {
    AVLNode* y = x->right;
    AVLNode* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;

    return y;
}

AVLNode* avlInsert(AVLNode* node, Book* b) {
    if (node == nullptr) return new AVLNode(b);

    if (b->id < node->bookPtr->id) node->left = avlInsert(node->left, b);
    else if (b->id > node->bookPtr->id) node->right = avlInsert(node->right, b);
    else return node;

    node->height = max(getHeight(node->left), getHeight(node->right)) + 1;
    int balance = getBalance(node);

    if (balance > 1) {
        if (b->id < node->left->bookPtr->id) return rotateRight(node);
        if (b->id > node->left->bookPtr->id) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }
    }

    if (balance < -1) {
        if (b->id > node->right->bookPtr->id) return rotateLeft(node);
        if (b->id < node->right->bookPtr->id) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }
    }

    return node;
}

AVLNode* avlSearch(AVLNode* root, int id) {
    if (!root) return nullptr;
    if (id == root->bookPtr->id) return root;
    if (id < root->bookPtr->id) return avlSearch(root->left, id);
    return avlSearch(root->right, id);
}

void avlInOrder(AVLNode* root) {
    if (!root) return;
    avlInOrder(root->left);
    cout << "ID: " << root->bookPtr->id
        << "  Title: " << root->bookPtr->title
        << "  Author: " << root->bookPtr->author << endl;
    avlInOrder(root->right);
}

void freeAVL(AVLNode* root) {
    if (!root) return;
    freeAVL(root->left);
    freeAVL(root->right);
    delete root;
}

Library::Library() {
    head = tail = nullptr;
    qFront = qRear = nullptr;
}

Library::~Library() {
    BookNode* current = head;
    while (current) {
        BookNode* temp = current;
        current = current->next;
        delete temp;
    }

    IssueNode* qcur = qFront;
    while (qcur) {
        IssueNode* tmp = qcur;
        qcur = qcur->next;
        delete tmp;
    }
}

void Library::appendBookNode(const Book& b) {
    BookNode* node = new BookNode(b);
    if (!head) {
        head = tail = node;
    } else {
        tail->next = node;
        tail = node;
    }
}

int Library::countBooks() const {
    int c = 0;
    BookNode* cur = head;
    while (cur) {
        c++;
        cur = cur->next;
    }
    return c;
}

void Library::addBook() {
    int id, copies;
    string title, author;

    cout << "Enter Book ID: ";
    cin >> id;
    cin.ignore();
    cout << "Enter Title: ";
    getline(cin, title);
    cout << "Enter Author: ";
    getline(cin, author);
    cout << "Enter No. of Copies: ";
    cin >> copies;
    cin.ignore();

    appendBookNode(Book(id, title, author, copies));
    cout << "Book Added Successfully!" << endl << endl;
}

void Library::searchBook() {
    int choice;
    cout << "Search By: 1 - ID  2 - Title: ";
    cin >> choice;
    cin.ignore();

    if (choice == 1) {
        int id;
        cout << "Enter ID: ";
        cin >> id;
        cin.ignore();

        Book* b = findBookByID(id);
        if (b) cout << "Found: " << b->title << " by " << b->author << endl;
        else {
            cout << "Book Not Found." << endl;
        }
    } else {
        string title;
        cout << "Enter Title: ";
        getline(cin, title);
        BookNode* cur = head;
        while (cur) {
            if (cur->data.title == title) {
                cout << "Found: ID=" << cur->data.id << " Author=" << cur->data.author << endl;
                return;
            }
            cur = cur->next;
        }
        cout << "Book Not Found." << endl;
    }
}

void Library::borrowBook() {
    int id;
    cout << "Enter Book ID to Borrow: ";
    cin >> id;
    cin.ignore();

    Book* b = findBookByID(id);

    if (b && b->availableCopies > 0) {
        string student;
        cout << "Enter Student Name: ";
        getline(cin, student);

        b->availableCopies--;
        b->borrowCount++;

        IssueRecord rec;
        rec.bookID = id;
        rec.studentName = student;
        enqueueIssue(rec);

        cout << "Book Issued Successfully to " << student << "!" << endl;
    } else {
        cout << "Book Not Available." << endl;
    }
}

void Library::returnBook() {
    if (isQueueEmpty()) {
        cout << "No issued books in queue." << endl;
        return;
    }

    IssueRecord rec;
    if (dequeueIssue(rec)) {
        Book* b = findBookByID(rec.bookID);
        if (b) b->availableCopies++;

        cout << "Book Returned Successfully! (ID: " << rec.bookID
            << ", Student: " << rec.studentName << ")" << endl;
    } else {
        cout << "Queue Error." << endl;
    }
}

void Library::deleteBook() {
    int id;
    cout << "Enter Book ID to Delete: ";
    cin >> id;
    cin.ignore();

    bool removed = removeBookNodeByID(id);
    if (removed) cout << "Book Deleted!" << endl;
    else cout << "Book Not Found." << endl;
}

bool Library::removeBookNodeByID(int id) {
    BookNode* cur = head;
    BookNode* prev = nullptr;
    while (cur) {
        if (cur->data.id == id) {
            if (prev) prev->next = cur->next;
            else head = cur->next;

            if (cur == tail) tail = prev;
            delete cur;
            return true;
        }
        prev = cur;
        cur = cur->next;
    }
    return false;
}

void Library::displayBooks() {
    if (!head) {
        cout << "No books in library." << endl;
        return;
    }

    BookNode* cur = head;
    while (cur) {
        cout << "ID: " << cur->data.id
            << "  Title: " << cur->data.title
            << "  Author: " << cur->data.author
            << "  Available: " << cur->data.availableCopies
            << "/" << cur->data.totalCopies
            << "  Borrowed: " << cur->data.borrowCount
            << endl;
        cur = cur->next;
    }
}

void Library::mostBorrowedReport() {
    int n = countBooks();
    if (n == 0) {
        cout << "No books to report." << endl;
        return;
    }

    Book* arr = new Book[n];

    int idx = 0;
    BookNode* cur = head;
    while (cur) {
        arr[idx] = cur->data;
        idx++;
        cur = cur->next;
    }

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (arr[j].borrowCount < arr[j + 1].borrowCount) {
                Book temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    cout << "Most Borrowed Books Report:" << endl;
    for (int i = 0; i < n; i++) {
        cout << (i + 1) << ". " << arr[i].title << " — Borrowed: " << arr[i].borrowCount << " times" << endl;
    }

    delete[] arr;
}

void Library::calculateFine() {
    int daysLate;
    cout << "Enter Days Late: ";
    cin >> daysLate;
    cin.ignore();

    int fine = daysLate * 10;
    cout << "Fine Amount: Rs." << fine << endl;
}

void Library::categorizeBooks() {
    if (!head) {
        cout << "No books available to categorize." << endl;
        return;
    }

    AVLNode* root = nullptr;
    BookNode* cur = head;
    while (cur) {
        root = avlInsert(root, &(cur->data));
        cur = cur->next;
    }

    cout << "\nBooks Categorized (Sorted by ID using AVL Tree):" << endl;
    cout << "--------------------------------------------------" << endl;
    avlInOrder(root);

    freeAVL(root);
}

Book* Library::findBookByID(int id) {
    AVLNode* root = nullptr;
    BookNode* cur = head;
    while (cur) {
        root = avlInsert(root, &(cur->data));
        cur = cur->next;
    }

    AVLNode* result = avlSearch(root, id);
    Book* ret = nullptr;
    if (result) ret = result->bookPtr;

    freeAVL(root);

    return ret;
}

void Library::enqueueIssue(const IssueRecord& r) {
    IssueNode* node = new IssueNode(r);
    if (!qRear) {
        qFront = qRear = node;
    } else {
        qRear->next = node;
        qRear = node;
    }
}

bool Library::dequeueIssue(IssueRecord& out) {
    if (!qFront) return false;
    IssueNode* tmp = qFront;
    out = tmp->data;
    qFront = qFront->next;
    if (!qFront) qRear = nullptr;
    delete tmp;
    return true;
}

bool Library::isQueueEmpty() const {
    if (qFront == nullptr) return true;
    return false;
}
