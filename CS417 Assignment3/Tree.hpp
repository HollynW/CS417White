// Hollyn White
// CS417: Assignment 3
// File: Tree.hpp
// Problem 2.1: Trees 
// 
// Instructions: 
// For the first part of the assignment, you will implement a template 
// class Tree<type> that creates a binary search tree with nodes of type.You will 
// need to provide three constructors: a default constructor that returns a pointer 
// to an empty tree, a constructor that accepts a constant parameter of type and 
// returns a new tree with one node, and a constructor that accepts a parameter of 
// Tree that returns a copy of a the binary search tree passed to the constructor
// (this will be the copy constructor for the class).



#pragma once
#include <iostream>
#include <memory>
#include <utility>

using namespace std;

template <typename T>
class Tree
{
private:
    class Node
    {
    public:
        T value;
        unique_ptr<Node> leftBranch;
        unique_ptr<Node> rightBranch;

        Node(const T& item)
        {
            value = item;
            leftBranch = nullptr;
            rightBranch = nullptr;
        }

        Node(const Node& other)
        {
            value = other.value;
            leftBranch = nullptr;
            rightBranch = nullptr;

            if (other.leftBranch != nullptr)
            {
                leftBranch.reset(new Node(*other.leftBranch));
            }

            if (other.rightBranch != nullptr)
            {
                rightBranch.reset(new Node(*other.rightBranch));
            }
        }
    };
    unique_ptr<Node> root;

    // Find a key in the tree.
    Node* findNode(Node* node, const T& key) const
    {
        if (node == nullptr)
        {
            return nullptr;
        }

        if (key == node->value)
        {
            return node;
        }

        if (key < node->value)
        {
            return findNode(node->leftBranch.get(), key);
        }

        return findNode(node->rightBranch.get(), key);
    }

    // Insert a new node into the tree.
    void insert(Node* node, const T& key)
    {
        if (key < node->value)
        {
            if (node->leftBranch == nullptr)
            {
                node->leftBranch.reset(new Node(key));
            }
            else
            {
                insert(node->leftBranch.get(), key);
            }
        }

        else if (node->value < key)
        {
            if (node->rightBranch == nullptr)
            {
                node->rightBranch.reset(new Node(key));
            }
            else
            {
                insert(node->rightBranch.get(), key);
            }
        }
    }

    // Delete an existing node from the tree.
    void deleteNode(unique_ptr<Node>& node, const T& key)
    {
        if (node == nullptr)
        {
            return;
        }

        if (key < node->value)
        {
            deleteNode(node->leftBranch, key);
        }

        else if (node->value < key)
        {
            deleteNode(node->rightBranch, key);
        }

        else
        {
            if (node->leftBranch == nullptr)
            {
                node = move(node->rightBranch);
            }

            else if (node->rightBranch == nullptr)
            {
                node = move(node->leftBranch);
            }

            else
            {
                Node* nextInLine = node->rightBranch.get();
                while (nextInLine->leftBranch != nullptr)
                {
                    nextInLine = nextInLine->leftBranch.get();
                }
                node->value = nextInLine->value;
                deleteNode(node->rightBranch, nextInLine->value);
            }
        }
    }

    // Print the tree with an inorder traversal.
    void inorder(Node* node) const
    {
        if (node != nullptr)
        {
            inorder(node->leftBranch.get());
            node->value.print();
            cout << " ";            
            inorder(node->rightBranch.get());
        }
    }

    // Print the tree with a postorder traversal.
    void postorder(Node* node) const
    {
        if (node != nullptr)
        {
            postorder(node->leftBranch.get());
            postorder(node->rightBranch.get());
            node->value.print();
            cout << " ";
        }
    }

    // Print the tree with a preorder traversal.
    void preorder(Node* node) const
    {
        if (node != nullptr)
        {
            node->value.print();
            cout << " ";            
            preorder(node->leftBranch.get());
            preorder(node->rightBranch.get());
        }
    }

public:
    // Default constructor
    Tree()
    {
        root = nullptr;
    }

    // Constructor with one value
    Tree(const T& item)
    {
        root.reset(new Node(item));
    }

    // Copy constructor
    Tree(const Tree<T>& other)
    {
        root = nullptr;

        if (!other.isEmpty())
        {
            root.reset(new Node(*other.root));
        }
    }

    // Copy assignment
    Tree<T>& operator=(const Tree<T>& other)
    {
        if (this == &other)
        {
            return *this;
        }
        root.reset(nullptr);
        if (!other.isEmpty())
        {
            root.reset(new Node(*other.root));
        }
        return *this;
    }

    // Move constructor
    Tree(Tree<T>&& other)
    {
        root = move(other.root);
    }

    // Move assignment
    Tree<T>& operator=(Tree<T>&& other)
    {
        if (this != &other)
        {
            root.reset(nullptr);
            root = move(other.root);
        }
        return *this;
    }

    bool isEmpty() const
    {
        return root == nullptr;
    }

    bool contains(const T& key) const
    {
        return findNode(root.get(), key) != nullptr;
    }

    T find(const T& key) const
    {
        Node* result = findNode(root.get(), key);

        if (result != nullptr)
        {
            return result->value;
        }

        return T();
    }

    void insert(const T& key)
    {
        if (root == nullptr)
        {
            root.reset(new Node(key));
        }
        else
        {
            insert(root.get(), key);
        }
    }

    void remove(const T& key)
    {
        deleteNode(root, key);
    }

    void inorder() const
    {
        inorder(root.get());
        cout << endl;
    }

    void preorder() const
    {
        preorder(root.get());
        cout << endl;
    }

    void postorder() const
    {
        postorder(root.get());
        cout << endl;
    }
};
