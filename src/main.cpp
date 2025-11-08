#include <iostream>
#include <string>
#include <sstream> 
#include "BTree.h"

void printHelp() {
    std::cout << "Commands:" << std::endl;
    std::cout << "  put <key> <value>  - Insert a key-value pair (key is int)" << std::endl;
    std::cout << "  get <key>          - Retrieve the value for a key" << std::endl;
    std::cout << "  delete <key>       - Remove a key-value pair" << std::endl; // New command
    std::cout << "  print              - Print the keys in the tree (in-order traversal)" << std::endl;
    std::cout << "  exit               - Quit the application" << std::endl;
    std::cout << "  help               - Show this help message" << std::endl;
}

int main() {
    BTree tree;
    std::string line;
    std::string command;

    std::cout << "Welcome to the Advanced B-Tree KV Store Shell (t=" << t << ")!" << std::endl;
    std::cout << "Type 'help' for commands." << std::endl;

    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, line) || line == "exit") {
            break; 
        }

        std::stringstream ss(line);
        ss >> command;

        if (command == "put") {
            int key;
            std::string value;
            if (ss >> key) {
                // Read value, including any spaces, from the rest of the stream
                std::string temp;
                if (ss >> value) {
                    while(ss >> temp) {
                        value += " " + temp;
                    }
                    tree.insert(key, value);
                    std::cout << "Inserted (" << key << ": " << value << ")" << std::endl;
                } else {
                    std::cout << "Invalid format. Value required. Use: put <key> <value>" << std::endl;
                }
            } else {
                std::cout << "Invalid format. Key must be integer. Use: put <key> <value>" << std::endl;
            }
        } else if (command == "get") {
            int key;
            if (ss >> key) {
                std::string* value = tree.search(key);
                if (value != nullptr) {
                    std::cout << "Value for key " << key << ": " << *value << std::endl;
                } else {
                    std::cout << "Key " << key << " not found." << std::endl;
                }
            } else {
                std::cout << "Invalid format. Use: get <key>" << std::endl;
            }
        } else if (command == "delete") { // New command handler
            int key;
            if (ss >> key) {
                std::cout << "Attempting to delete key " << key << "..." << std::endl;
                tree.remove(key);
                // The remove function will print "Key not found" or handle the operation silently
            } else {
                std::cout << "Invalid format. Use: delete <key>" << std::endl;
            }
        } 
        else if (command == "print") {
            tree.traverse();
        } else if (command == "help") {
            printHelp();
        } else if (command.empty()) {
            // Ignore empty lines
        } 
        else {
            std::cout << "Unknown command: '" << command << "'. Type 'help' for commands." << std::endl;
        }
    }

    std::cout << "Goodbye!" << std::endl;
    return 0;
}