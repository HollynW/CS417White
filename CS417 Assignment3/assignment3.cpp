// Hollyn White
// CS417: Assignment 3
// File: assignmentt3.cpp 


#include <iostream>
#include <string>
#include "Tree.hpp"
#include "IndexCard.hpp"

using namespace std;

int main()
{
    Tree<IndexCard> cards;
    int choice;

    do
    {
        cout << "\nOptions Menu:" << endl;
        cout << "1. Add an index card" << endl;
        cout << "2. Search for an index card" << endl;
        cout << "3. Delete an index card" << endl;
        cout << "4. Print inorder traversal" << endl;
        cout << "5. Print preorder traversal" << endl;
        cout << "6. Print postorder traversal" << endl;
        cout << "7. Exit program" << endl;
        cout << "Enter your choice (1-7): ";
        cin >> choice;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Enter a valid number." << endl;
            choice = 0;
        }
        else
        {
            cin.ignore(10000, '\n');
        }

        if (choice == 1)
        {
            int number;
            string keyword;
            string notes;

            cout << "Enter the index number: ";
            cin >> number;
            cin.ignore(10000, '\n');

            IndexCard key(number, "", "");

            if (cards.contains(key))
            {
                cout << "That index number already exists." << endl;
            }
            else
            {
                cout << "Enter the keyword: ";
                getline(cin, keyword);

                cout << "Enter the notes: ";
                getline(cin, notes);

                IndexCard card(number, keyword, notes);
                cards.insert(card);

                cout << "Index card added." << endl;
            }
        }
        else if (choice == 2)
        {
            int number;

            cout << "Enter the index number to search for: ";
            cin >> number;
            cin.ignore(10000, '\n');

            IndexCard key(number, "", "");

            if (cards.contains(key))
            {
                IndexCard result = cards.find(key);
                result.display();
            }
            else
            {
                cout << "Index card not found." << endl;
            }
        }
        else if (choice == 3)
        {
            int number;

            cout << "Enter the index number to delete: ";
            cin >> number;
            cin.ignore(10000, '\n');

            IndexCard key(number, "", "");

            if (cards.contains(key))
            {
                cards.remove(key);
                cout << "Index card deleted." << endl;
            }
            else
            {
                cout << "Index card not found." << endl;
            }
        }
        else if (choice == 4)
        {
            cout << "Inorder traversal: ";
            cards.inorder();
        }
        else if (choice == 5)
        {
            cout << "Preorder traversal: ";
            cards.preorder();
        }
        else if (choice == 6)
        {
            cout << "Postorder traversal: ";
            cards.postorder();
        }
        else if (choice == 7)
        {
            cout << "" << endl;
        }
        else if (choice != 0)
        {
            cout << "Invalid choice." << endl;
        }

    } while (choice != 7);

    return 0;
}

