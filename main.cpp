#include <iostream>
#include<limits>
#include "Library.h"
using namespace std;

int main() {
    Library lib;
    int choice;

    while (true) {
        cout << "===== Smart Library Manager =====" << endl;
        cout << "1. Add Book" << endl;
        cout << "2. Search Book" << endl;
        cout << "3. Borrow Book" << endl;
        cout << "4. Return Book" << endl;
        cout << "5. Display All Books" << endl;
        cout << "6. Delete Book" << endl;
        cout << "7. Most Borrowed Report" << endl;
        cout << "8. Calculate Fine" << endl;
        cout << "9. Categorize Books" << endl;
        cout << "0. Exit" << endl;

        cout << "Enter choice: ";
        cin >> choice;
        cout << endl;

        switch (choice) {
        case 1: lib.addBook(); break;
        case 2: lib.searchBook(); break;
        case 3: lib.borrowBook(); break;
        case 4: lib.returnBook(); break;
        case 5: lib.displayBooks(); break;
        case 6: lib.deleteBook(); break;
        case 7: lib.mostBorrowedReport(); break;
        case 8: lib.calculateFine(); break;
        case 9: lib.categorizeBooks(); break;
        case 0: cout << "Exiting Program..." << endl;
            return 0;
        default: cout << "Invalid Choice. Try Again." << endl;
        }

        cout << "Press Enter to continue..." << endl;
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        cin.get();
        cout << endl;
    }

    return 0;
}
