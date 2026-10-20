// Hollyn White
// CS417: Assignment 3
// File: IndexCard.hpp
// Problem 2.2: Index Cards 
// 
// Instructions: 
// One of the common ways we had before computers for organizing a term paper was to
// write out our notes on index cards. Each card would be labeled with a keyword and 
// an unique index number.We would arrange and sort the cards to organize our 
// thoughts before starting to write the paper. Write a program that will allow you 
// enter and search a deck of index cards.Use your tree class to create a search tree
// for your card deck.


#pragma once
#include <iostream>
#include <string>

using namespace std;

class IndexCard
{
private:
    int indexNumber;
    string keyword;
    string notes;

public:
    IndexCard()
    {
        indexNumber = 0;
        keyword = "";
        notes = "";
    }

    IndexCard(int number, const string& word, const string& cardNotes)
    {
        indexNumber = number;
        keyword = word;
        notes = cardNotes;
    }

    int getIndexNumber() const
    {
        return indexNumber;
    }

    string getKeyword() const
    {
        return keyword;
    }

    string getNotes() const
    {
        return notes;
    }

    void display() const
    {
        cout << "Index Number: " << indexNumber << endl;
        cout << "Keyword: " << keyword << endl;
        cout << "Notes: " << notes << endl;
    }

    void print() const
    {
        cout << " " << indexNumber << " " << keyword;
    }

    bool operator<(const IndexCard& other) const
    {
        return indexNumber < other.indexNumber;
    }

    bool operator==(const IndexCard& other) const
    {
        return indexNumber == other.indexNumber;
    }
};

