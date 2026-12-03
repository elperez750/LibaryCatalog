//
// Created by elper on 12/2/2026.
//

#ifndef LIBARYCATALOG_CLASSES_H
#define LIBARYCATALOG_CLASSES_H
#include <string>
#pragma once



class Book {
private:
    int id_;
    std::string title_;
    std::string author_;
    int year_;


    public:
    Book(int id, std::string title, std::string author, int year);
    int getID() const;
    std::string getTitle() const;
    std::string getAuthor() const;
    int getYear() const;
};


class BookList {
private:
    struct Node {
        Book book_;
        Node* next_;
        Node* prev_;
        Node(const Book& b) : book_(b), next_(nullptr), prev_(nullptr) {}
    };
    Node* head_;
    Node* tail_;
    std::size_t count_;


    Node* split(Node* head);
    Node* merge(Node* head, Node* tail);
    Node* mergeSort(Node* head);



public:
    BookList();
    void incrementCount();
    void decrementCount();
    void addBook(Book& b);
    void removeBook(int id);
    void searchBook(int id);
    bool hasID(int id) const;
    void displayForward() const;
    void displayBackward() const;
    void sortByYear();

};


#endif // LIBARYCATALOG_CLASSES_H
