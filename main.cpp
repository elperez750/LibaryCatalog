#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include "classes.h"
#include "helperFunctions.h"
/*
 * Name: Elliott Perez
 * Student ID: 49651530
 * Honor Code: I pledge that this submission is solely my work, and that I have neither given, nor received help from anyone.
 */


int main() {
    BookList bl;

    std::cout << bl.size() << std::endl;

    std::string bookName;
    bool logged_in = true;
    while (logged_in) {
        std::cout << "\n"  << "Libary Catalog" << std::endl;
        std::cout << "--------------" << std::endl;
        std::cout << "1. Load a file" << std::endl;
        std::cout << "2. Add Book" << std::endl;
        std::cout << "3. Remove Book" << std::endl;
        std::cout << "4. Search for a Book" << std::endl;
        std::cout << "5. Display forward" << std::endl;
        std::cout << "6. Display backward" << std::endl;
        std::cout << "7. Sort by year" << std::endl;
        std::cout << "8. Save and exit" << std::endl;
        std::cout << "0. Exit without saving" << "\n" << std::endl;


        int choice = readIntInRange("Please your choice: ", 0, 8);


        switch (choice) {
            // Exit without saving
            case 0: {
                std::cout << "You entered a number 0." << std::endl;
                logged_in = false;
                break;
            }

            // Load File
            case 1: {
                bl.loadFromFile();
                break;
            }
            // Add book
            case 2: {
                int id;
                std::string title;
                std::string author;
                int year;

                id = readIntInRange("Please enter the id of the book: ", 1,  std::numeric_limits<int>::max());
                if (bl.hasID(id)) {
                    std::cout << "Book already exists." << std::endl;
                    break;
                }

                title = readString("Please enter the title: ");
                author = readString("Please enter the author: ");
                while (!containsNoDigits(author)) {
                    author = readString("You cannot use any numbers in author. Please enter the author: ");
                }

                year = readIntInRange("Please enter the year: ", 1, 2100);

                // Create book, add to linked list, print updated list.
                Book book(id, title, author, year);
                bl.addBook(book);
                std::cout << "Book added successfully!" << "\n" << std::endl;
                break;
            }
            // Remove book
            case 3: {
                int id_to_remove = readIntInRange("Please enter the id of the book you would like to delete: ", 0, std::numeric_limits<int>::max());
                if (!bl.hasID(id_to_remove)) {
                    std::cout << "Book does not exist." << std::endl;
                    break;
                }
                bl.removeBook(id_to_remove);
                std::cout << "Book removed successfully!" << "\n" << std::endl;
                break;
            }
            case 4: {
                int id_to_search = readIntInRange("Enter the ID of the book you are looking for: ", 0, std::numeric_limits<int>::max());
                if (!bl.hasID(id_to_search)) {
                    std::cout << "The book you are looking for does not exist." << std::endl;
                    break;
                }
                bl.searchBook(id_to_search);
                break;

            }

            case 5: {
                bl.displayForward();
                break;
            }
            case 6: {
                bl.displayBackward();
                break;
            }
            case 7: {
                bl.sortByYear();
                bl.displayForward();
                break;
            }
            case 8: {
                bl.writeToFile();
                logged_in = false;
                break;
            }

            default:
                std::cout << "You entered an invalid number." << std::endl;
                break;
        }
    }


  return 0;
}
