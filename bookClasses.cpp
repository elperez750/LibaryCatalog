#include <iostream>
#include <string>
#include "classes.h"




Book::Book(int id, std::string title, std::string author, int year) : id_(id), title_(title), author_(author), year_(year) {}

int Book::getID() const {return id_; }
std::string Book::getTitle() const { return title_; }
std::string Book::getAuthor() const {return author_;}
int Book::getYear() const {return year_;}


BookList::BookList() : head_(nullptr), tail_(nullptr), count_(0) {}

    void BookList::incrementCount () {count_++;}
    void BookList::decrementCount () {count_--;}


    BookList::Node * BookList::split(Node *head) {
    Node *fast = head;
    Node *slow = head;

    // Move fast pointer two steps and slow pointer
    // one step until fast reaches the end
    while (fast!= nullptr && fast->next_!= nullptr
           && fast->next_->next_!= nullptr) {
        fast = fast->next_->next_;
        slow = slow->next_;
           }

    // Split the list into two halves
    Node *temp = slow->next_;
    slow->next_ = nullptr;
    if (temp!= nullptr) {
        temp->prev_ = nullptr;
    }
    return temp;
}


    BookList::Node* BookList::merge(Node* head, Node* tail) {
        if (head == nullptr) {
            return tail;
        }

        if (tail == nullptr) {
            return head;
        }

        //We will recursively sort the array.We check to see which year is greater
        if (head->book_.getYear() <= tail->book_.getYear()) {
            head->next_ = merge(head->next_, tail);
            if (head->next_ != nullptr) {
                head->next_->prev_ = head;
            }
            head->prev_ = nullptr;
            return head;
        }

        else {
            tail->next_ = merge(head, tail->next_);
            if (tail->next_ != nullptr) {
                tail->next_->prev_ = tail;
            }
            tail->prev_ = nullptr;
            return tail;
        }

    }


BookList::Node* BookList::mergeSort(Node* head) {

    if (head == nullptr || head->next_ == nullptr) {
        return head;
    }

    Node* second = split(head);

    Node* firstHalf = mergeSort(head);
    Node* secondHalf = mergeSort(second);
    return merge(firstHalf, secondHalf);
}

    void BookList::addBook(Book& b) {
        Node* newNode = new Node(b);

        if (head_ == nullptr) {
            head_ = newNode;
            tail_ = head_;
        }
        else {
            newNode->prev_ = tail_;
            tail_->next_ = newNode;
            tail_ = tail_->next_;
        }
        incrementCount();
    }


    bool BookList::hasID(int id) const {
        Node* current = head_;
        while (current != nullptr) {
            if (current->book_.getID() == id) {
                return true;
            }
            current = current->next_;
        }
        return false;
    }

    void BookList::displayForward() const {
        Node* current = head_;
        while (current != nullptr) {
            const Book& b = current->book_;
            std::cout << "ID:     " << b.getID()     << "\n"
                      << "Title:  " << b.getTitle()  << "\n"
                      << "Author: " << b.getAuthor() << "\n"
                      << "Year:   " << b.getYear()   << "\n\n";
            current = current->next_;
        }
    }


void BookList::displayBackward() const {
    Node *current = tail_;
    while (current != nullptr) {
        const Book& b = current->book_;
        std::cout << "ID:     " << b.getID()     << "\n"
                      << "Title:  " << b.getTitle()  << "\n"
                      << "Author: " << b.getAuthor() << "\n"
                      << "Year:   " << b.getYear()   << "\n\n";
        current = current->prev_;
    }
}


void BookList::removeBook(int id) {
    Node* current = head_;
    while (current != nullptr) {
        // If the book matches ID
        if (current->book_.getID() == id) {
            // This is if the current book we want to delete is the head
            if (current == head_) {
                head_ = current->next_;
                if (current->next_ == nullptr) {
                    tail_ = head_;
                }
                else {
                    // the new head must not point back at the deleted node
                    head_->prev_ = nullptr;
                }
            }

            else if (current == tail_) {
                tail_ = tail_->prev_;
                tail_->next_ = nullptr;

            }
            else {
                current->prev_->next_ = current->next_;
                current->next_->prev_ = current->prev_;
            }
            delete current;
            decrementCount();
            return;

        }
        current = current->next_;
    }
}


void BookList::searchBook(int id)  {
    Node* current = head_;
    while (current != nullptr) {
        if (current->book_.getID() == id) {
            const Book& b = current->book_;
            std::cout << "ID:     " << b.getID()     << "\n"
                      << "Title:  " << b.getTitle()  << "\n"
                      << "Author: " << b.getAuthor() << "\n"
                      << "Year:   " << b.getYear()   << "\n";
        }
        current = current->next_;
    }
}


void BookList::sortByYear() {
    head_ = mergeSort(head_);
    Node* current = head_;
    while (current->next_ != nullptr) {
        current = current->next_;
    }
    tail_ = current;
}

