/*
Author:  Andres Delgado
Description:  CS210 Project Three Corner Grocer Assignment
This code reads a file of items, stores items sold to a file "frequency.dat". This code keeps track of items sold and provides an item count intended to keep a days running total of items sold.  It also presents the user with a menu that allows them to select from the following functions/choices:
Search for an item or word(Returns a Numeric Value), print a list of all items with their counts, print a histogram, or exit.
Date:  12/09/2026
*/
#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <limits>
using namespace std;

class GroceryTracker {
private:
    map<string, int> items;   // Storing each item and keeping count
public:
    // Reading the input file and counting every item
    bool loadFile(string fileName) {
        ifstream inFile(fileName);

        // Validating that the file was opened successfully
        if (!inFile.is_open()) {
            cout << "Could not open " << fileName << endl;
            return false;
        }

        string word;
        while (inFile >> word) {
            items[word] = items[word] + 1;
        }

        inFile.close();
        return true;
    }

    // Writing to the backup file
    void writeBackup(string fileName) {
        ofstream outFile(fileName);

        for (auto pair : items) {
            outFile << pair.first << " " << pair.second << endl;
        }

        outFile.close();
    }

    // Returns how many times one item was bought, returns 0 if none were found
    int getFrequency(string item) {
        // find() Checks for  without adding a new item to the map
        auto found = items.find(item);

        if (found == items.end()) {
            return 0;
        }
        return found->second;
    }

    // Printing items and their counts
    void printAll() {
        for (auto pair : items) {
            cout << pair.first << " " << pair.second << endl;
        }
    }

    // Prints items with one asterisk per purchase(Considered using $)
    void printHistogram() {
        for (auto pair : items) {
            cout << pair.first << " ";
            for (int i = 0; i < pair.second; i++) {
                cout << "*";
                //cout << "$";
            }
            cout << endl;
        }
    }
};

// Shows menu choices
void showMenu() {
    cout << endl;
    cout << "1. Look up item" << endl;
    cout << "2. Print all items with their counts" << endl;
    cout << "3. Print Historgram" << endl;
    cout << "4. Exit" << endl;
    cout << "Choose an Option: ";
}

int main() {
    GroceryTracker tracker;
    int choice = 0;
    string item;

    // Loading data and creating frequency.dat file
    if (!tracker.loadFile("CS210_Project_Three_Input_File.txt")) {
        return 1;   // Exit if the file can't be read
    }
    tracker.writeBackup("frequency.dat");

    // Repeat the menu until the user chooses 4
    while (choice != 4) {
        showMenu();
        cin >> choice;

        // Validating user input
        if (cin.fail()) {
            cin.clear();                                          // Clearing the error
            cin.ignore(numeric_limits<streamsize>::max(), '\n');  
            cout << "Please enter a number from 1 to 4." << endl;
            choice = 0;
            continue;
        }

        if (choice == 1) {
            cout << "Enter the item you are searching for: ";
            cin >> item;
            cout << item << " " << tracker.getFrequency(item) << endl;
        }
        else if (choice == 2) {
            tracker.printAll();
        }
        else if (choice == 3) {
            tracker.printHistogram();
        }
        else if (choice == 4) {
            cout << "Exiting Program!" << endl;
        }
        else {
            cout << "Enter choice (1–4): " << endl;
        }
    }

    return 0;
}
