#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include "classes.h"
#include "helperFunctions.h"

/*
 * Name: Elliott Perez
 * Student ID: 49651530
 * Honor Code: I pledge that this submission is solely my work, and that I have neither given, nor received help from anyone.
 */


// Book class related code
Book::Book(int id, std::string title, std::string author, int year) : id_(id), title_(title), author_(author), year_(year) {}
int Book::getID() const {return id_; }
std::string Book::getTitle() const { return title_; }
std::string Book::getAuthor() const {return author_;}
int Book::getYear() const {return year_;}


// Booklist related code. Set head, tail to null. Make count 0
BookList::BookList() : head_(nullptr), tail_(nullptr), count_(0) {}

    void BookList::incrementCount () {count_++;}
    void BookList::decrementCount () {count_--;}

// Specific for sorting. THis will split our linked list in half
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

    // This will recursively put our linked list back together in order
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


// This will sort our doubly linked list.
BookList::Node* BookList::mergeSort(Node* head) {


    if (head == nullptr || head->next_ == nullptr) {
        return head;
    }

    Node* second = split(head);

    Node* firstHalf = mergeSort(head);
    Node* secondHalf = mergeSort(second);
    return merge(firstHalf, secondHalf);
}


// Adds a book to the booklist
void BookList::addBook(Book& b) {

    // Create new node with book
    Node* newNode = new Node(b);

    // If list is empty, then head and tail will be the same node
    if (head_ == nullptr) {
        head_ = newNode;
        tail_ = head_;
    }
    else {
        // Makes the new book the tail since everything automatically added to end
        newNode->prev_ = tail_;
        tail_->next_ = newNode;
        tail_ = tail_->next_;
    }
    // Increase count by 1
    incrementCount();
}

// Function checks to see if ID exists in book list
bool BookList::hasID(int id) const {
    Node* current = head_;
    // Iterate until we find id. If not found, we exit while loop and return false
    while (current != nullptr) {
        if (current->book_.getID() == id) {
            return true;
        }
        current = current->next_;
    }
    return false;
}


// Prints all books starting at the head pointer and going to the tail pointer.
void BookList::displayForward() const {
    if (size() == 0) {
        std::cout << "Nothing to display." << std::endl;
        return;
    }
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


// Prints all books starting at tail pointer and going to the head pointer
void BookList::displayBackward() const {
    if (size() == 0) {
        std::cout << "Nothing to display." << std::endl;
        return;
    }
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

// Returns current size of booklist
std::size_t BookList::size() const { return count_;}


// Keeps asking for a file name until proper filename is given.
// Mode is simply Read or Write. We have this since logic will be different depending on mode
std::string BookList::readFileName(const std::string& prompt, FileMode mode) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)){
            throw std::runtime_error("input closed");
        }

        // If user did not enter anything for file name
        if (line.empty()) {
            // If we are in write mode, empty file name is valid. Check to see if there is a saved filename
            if (mode == FileMode::Write) {
                // No file saved. Reprompt
                if (savedFile.empty()) {
                    std::cout << "There is no saved file on record." << "\n";
                }
                return savedFile;
            }

            // Mode is read, meaning we need filename provided.
            std::cout << "file is empty. Please try again" << "\n";

            continue;

        }

        // If it doesn't have the .txt extension, reprompt
        if (!hasTxtExtension(line)) {
            std::cout << "File must end in .txt\n";
            continue;
        }

        // If successful, return the file name
        return line;
    }

}



// This will load our books from a file that is passed in
bool BookList::loadFromFile() {


    // Will keep prompting the user for a file name until a valid file name is given (ending in .txt)
    std::string fileName = readFileName("Please enter a file to load from: ");

    // Checks to see if file exists and can be opened
    std::ifstream in(fileName);
    if (!in.is_open()) {
        std::cout << "Could not open '" << fileName << "'\n";
        return false;
    }

    // Makes the valid file the saved file to write to
    savedFile = fileName;

    // Will hold a line in the file
    std::string line;
    int loaded = 0;
    int skipped = 0;

    // While we can read a line from filestream
    while(getline(in, line)) {

        // Create a stream to the string. Allows us to parse it
        std::istringstream iss(line);

        // Define all fields as strings
        std::string  str_id, title, author, str_year;

        // Define id and year as integer
        int id;
        int year;

        // If the line we read is empty, we can skip it
        if (line.empty()) {
            continue;
        }

        // If there was no input for id, or if id cannot be parsed, or if duplicate, we skip
        if (!std::getline(iss, str_id, '|') || !parseInt(str_id, id) || hasID(id)) {
            skipped++;
            continue;
        }

        // If there was no input for title or if title is empty
        if (!std::getline(iss, title, '|') || !parseString(title)) {
            skipped++;
            continue;
        }


        // If there was no input for author or if it was empty
        if (!std::getline(iss, author, '|') || !parseString(author)) {
            skipped++;
            continue;
        }

        // If there was no input for year or if year could not be parsed
        if (!std::getline(iss, str_year, '|') || !parseInt(str_year, year)) {
            skipped++;
            continue;
        }


        // Checking to see if there is an extra field
        std::string leftover;
        // If we get something after everything was supposed to be processed, there is an extra field
        if (std::getline(iss, leftover, '|')) {
            skipped++;
            continue;
        }


        Book book(id, title, author, year);

        // Add book to booklist, increment count
        addBook(book);
        loaded++;
    }

    std::cout << "Loaded: " << loaded << ", Skipped: " << skipped << "\n";

    // After all books have been loaded, return true.
    return true;
}

bool BookList::writeToFile() {

    std::string fileName = readFileName("Please enter a file name to save to: ", FileMode::Write);
    // Checks to see if file exists and can be opened
    std::ofstream out(fileName);
    if (!out) {
        std::cout << "Could not open '" << fileName << "'\n";
        return false;
    }

    Node* current = head_;

    while (current != nullptr) {
        out << current->book_.getID() << "|" << current->book_.getTitle() << "|" << current->book_.getAuthor() << "|" << current ->book_.getYear() << "\n";
        current = current->next_;
    }
    std::cout << "File has been saved!" << "\n";
    out.close();
    return true;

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
    if (size() == 0) {
        std::cout << "There are no books to sort." << "\n";
        return;
    }


    head_ = mergeSort(head_);
    Node* current = head_;
    while (current->next_ != nullptr) {
        current = current->next_;
    }
    tail_ = current;
}

