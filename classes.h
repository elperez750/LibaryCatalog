//
// Created by elper on 12/2/2026.
//

#ifndef LIBARYCATALOG_CLASSES_H
#define LIBARYCATALOG_CLASSES_H
#include <string>
#pragma once
enum class FileMode { Read, Write };

/*
 * Name: Elliott Perez
 * Student ID: 49651530
 * Honor Code: I pledge that this submission is solely my work, and that I have neither given, nor received help from anyone.
 */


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
    std::string savedFile;

    Node* split(Node* head);
    Node* merge(Node* head, Node* tail);
    Node* mergeSort(Node* head);




public:
    BookList();
    std::size_t size() const;
    void incrementCount();
    void decrementCount();
    void addBook(Book& b);
    void removeBook(int id);
    void searchBook(int id);
    bool hasID(int id) const;
    void displayForward() const;
    void displayBackward() const;
    void sortByYear();
    bool loadFromFile();
    bool writeToFile();
    std::string readFileName(const std::string& prompt, FileMode mode = FileMode::Read);




};


#endif // LIBARYCATALOG_CLASSES_H
