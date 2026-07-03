
#include <string>

using namespace std;


struct Book {
    int id;
    string title;
    string author;
    int totalCopies;
    int availableCopies;
    int borrowCount; 

  
    Book(int i = 0, string t = "", string a = "", int tc = 0) {
        id = i;
        title = t;
        author = a;
        totalCopies = tc;
        availableCopies = tc;
        borrowCount = 0;
    }
};
#pragma once
