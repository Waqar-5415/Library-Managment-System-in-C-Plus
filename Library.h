
#include "Book.h"
#include <iostream>
#include <string>


struct BookNode {
    Book data;
    BookNode* next;
    BookNode(const Book& b) : data(b), next(nullptr) {}
};


struct IssueRecord {
    int bookID;
    std::string studentName;
};


struct IssueNode {
    IssueRecord data;
    IssueNode* next;
    IssueNode(const IssueRecord& r) : data(r), next(nullptr) {}
};

class Library {
private:
    BookNode* head; 
    BookNode* tail; 

   
    IssueNode* qFront;
    IssueNode* qRear;

public:
    Library();
    ~Library();

    
    void addBook();
    void searchBook();
    void borrowBook();
    void returnBook();
    void deleteBook();
    void displayBooks();

   
    void mostBorrowedReport();
    void calculateFine();
    void categorizeBooks();

    
    Book* findBookByID(int id);

   
private:
    void appendBookNode(const Book& b);
    bool removeBookNodeByID(int id);
    int countBooks() const;

  
    void enqueueIssue(const IssueRecord& r);
    bool dequeueIssue(IssueRecord& out);
    bool isQueueEmpty() const;
};
