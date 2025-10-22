#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <vector>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <cmath>
#include <string>
#include <cstring>
#include <algorithm>
#include "Transaction.h"
#include "Account.h"
#include "Current.h"
#include "Savings.h"
#include "InterestEarning.h"

// Method to convert inputs to lower case
void ConvertToLower(std::string& str) {

    for (char& c : str) {
        c = std::tolower(c);
    }
}

// Main method for the program, allows users to manage their accounts
int main() {
    const char gbp = 156; // ASCII code for £ symbol

    // Vector to store the user's accounts
    std::vector<Account*> accounts;
    // Vector to store parameters
    std::vector<std::string> parameters;
    // Holds the user's input command
    std::string userCommand;
    // Stores the last account viewed by the user
    Account* lastViewedAccount = nullptr;
    // Set of booleans to ensure only one current/ISA account
    bool hasCurrentAccount = false;
    bool hasISA = false;

    std::cout << "~~~ Welcome to LincBank! ~~~" << std::endl;

    // Main loop for program, doesn't end until exitting loop
    while (userCommand != "exit") {
        parameters.clear(); // Clears the parameters for next command
        std::cout << std::endl << ">>> ";

        try {
            std::getline(std::cin, userCommand); // Get's the users input command

            // Check if input is empty
            if (userCommand.empty()) {
                std::cout << "Invalid input, please type 'options' for a list of commands.\n";
                continue; // Skip the rest of the loop and prompt again
            }

            // Convert string input into char array for tokenisation
            char* cstr = new char[userCommand.length() + 1];
            strcpy(cstr, userCommand.c_str());
            char* token;
            token = strtok(cstr, " ");

            // Tokenise and store parameters
            while (token != NULL) {
                parameters.push_back(token);
                token = strtok(NULL, " ");
            }

            delete[] cstr;

            ConvertToLower(parameters[0]);
            std::string command = parameters[0];

            // Process user input
            if (command.compare("options") == 0) {
                std::cout << "Available commands:\n"
                    << "open type initial_deposit: open a current (1), savings (2) or ISA (3) account\n"
                    << "view [index]: view balance and recent transactions\n"
                    << "withdraw sum: withdraw funds from most recently viewed account\n"
                    << "deposit sum: deposit funds into most recently viewed account\n"
                    << "transfer src dest sum: transfer funds between accounts\n"
                    << "project years: project balance forward in time\n"
                    << "search value: search for a transaction with a given value\n"
                    << "exit: close this application\n"
                    << "options: view these options again\n";
            }
            // Command to open new accounts
            else if (command.compare("open") == 0) {
                if (parameters.size() < 3) {
                    std::cout << "Invalid input, usage: open type initial_deposit\n";
                    continue;
                }

                try {
                    int type = std::stoi(parameters[1]);
                    double initial_deposit = std::stod(parameters[2]);

                    if (type == 1) { // Creating current account
                        if (hasCurrentAccount) {
                            std::cout << "You can only open one current account.\n";
                        }
                        else if (initial_deposit < 0) {
                            std::cout << "Current accounts must be opened with atleast " << gbp << "0 balance.\n";
                        }
                        else {
                            accounts.push_back(new Current(initial_deposit));
                            hasCurrentAccount = true;
                            std::cout << "Current account created!\n";
                        }
                    }
                    else if (type == 2) { // Creating savings account
                        if (initial_deposit < 0) {
                            std::cout << "Savings initial balance must not be negative.\n";
                        }
                        else {
                            accounts.push_back(new Savings(initial_deposit, 0.0085, false));
                            std::cout << "Savings account created!\n";
                        }
                    }
                    else if (type == 3) { // Creating ISA account
                        if (hasISA) {
                            std::cout << "You can only open one ISA.\n";
                        }
                        else if (initial_deposit < 1000) {
                            std::cout << "ISA initial balance must be >= " << gbp << "1000.\n";
                        }
                        else {
                            accounts.push_back(new Savings(initial_deposit, 0.0115, true));
                            hasISA = true;
                            std::cout << "ISA created!\n";
                        }
                    }
                    else {
                        std::cout << "Invalid account type.\n";
                    }
                }
                catch (const std::exception&) {
                    std::cout << "Error: Invalid input for account type or initial deposit.\n";
                }
            }
            // Command to view opened accounts
            else if (command.compare("view") == 0) {
                if (parameters.size() == 2) { // View a specific account
                    try {
                        int index = std::stoi(parameters[1]);
                        if (index > 0 && index <= accounts.size()) {
                            lastViewedAccount = accounts[index - 1];
                            accounts[index - 1]->viewAccountDetails();
                        }
                        else {
                            std::cout << "Invalid account index.\n";
                        }
                    }
                    catch (const std::exception&) {
                        std::cout << "Error: Invalid input for account index.\n";
                    }
                }
                else if (parameters.size() == 1) { // View all accounts
                    for (size_t i = 0; i < accounts.size(); ++i) {
                        accounts[i]->viewAccountDetails();
                    }
                }
                else {
                    std::cout << "Invalid input, usage: view [index]\n";
                }
            }
            // Command to withdraw an amount from selected account's balance
            else if (command.compare("withdraw") == 0) {
                if (parameters.size() < 2) {
                    std::cout << "Invalid input, usage: withdraw sum\n";
                    continue;
                }

                try {
                    double amount = std::stod(parameters[1]);
                    if (lastViewedAccount) {
                        lastViewedAccount->withdraw(amount, 0);
                    }
                    else {
                        std::cout << "No account selected. Use 'view' to select an account.\n";
                    }
                }
                catch (const std::exception&) {
                    std::cout << "Error: Invalid input for withdrawal amount.\n";
                }
            }
            // Command to deposit an amount to selected account's balance
            else if (command.compare("deposit") == 0) {
                if (parameters.size() < 2) {
                    std::cout << "Invalid input, usage: deposit sum\n";
                    continue;
                }

                try {
                    double amount = std::stod(parameters[1]);
                    if (lastViewedAccount) {
                        lastViewedAccount->deposit(amount, 0);
                    }
                    else {
                        std::cout << "No account selected. Use 'view' to select an account.\n";
                    }
                }
                catch (const std::exception&) {
                    std::cout << "Error: Invalid input for deposit amount.\n";
                }
            }
            // Command to transfer a specified amount between 2 selected accounts
            else if (command.compare("transfer") == 0) {
                if (parameters.size() < 4) {
                    std::cout << "Invalid input, usage: transfer src dest sum\n";
                    continue;
                }

                try {
                    int src = std::stoi(parameters[1]); // Source account index
                    int dest = std::stoi(parameters[2]); // Destination account index
                    double amount = std::stod(parameters[3]); // Transfer amount

                    if (src > 0 && src <= accounts.size() && dest > 0 && dest <= accounts.size()) {
                        if (accounts[src - 1]->getBalance() >= amount) {
                            accounts[src - 1]->withdraw(amount, dest, true);
                            accounts[dest - 1]->deposit(amount, src, true);

                            std::cout << "Transfer successful!\n";
                        }
                        else {
                            std::cout << "Insufficient funds in source account.\n";
                        }
                    }
                    else {
                        std::cout << "Invalid account indices.\n";
                    }
                }
                catch (const std::exception&) {
                    std::cout << "Error: Invalid input for transfer.\n";
                }
            }
            // Command to "project" the amount of money savings/ISA account will have in x years
            else if (command.compare("project") == 0) {
                if (parameters.size() < 2) {
                    std::cout << "Invalid input, usage: project years\n";
                    continue;
                }

                try {
                    double years = std::stod(parameters[1]);
                    if (years <= 0) {
                        std::cout << "Enter valid number of years, must be greater than 0.\n";
                    }
                    else {
                        if (lastViewedAccount) {
                            InterestEarning* ie = dynamic_cast<InterestEarning*>(lastViewedAccount);
                            if (ie) {
                                double projected_balance = ie->computeInterest(years);
                                std::cout << "Projected balance after " << years << " years: " << gbp << std::fixed << std::setprecision(2) << projected_balance << "\n";
                            }
                            else {
                                std::cout << "Selected account does not earn interest.\n";
                            }
                        }
                        else {
                            std::cout << "No account selected. Use 'view' to select an account.\n";
                        }
                    }
                }
                catch (const std::exception&) {
                    std::cout << "Error: Invalid input for projection.\n";
                }
            }
            // Command to search through a selected account's transactions by their value
            else if (command.compare("search") == 0) {
                if (parameters.size() < 2) {
                    std::cout << "Invalid input, usage: search value\n";
                    continue;
                }

                try {
                    double value = std::stod(parameters[1]);
                    if (lastViewedAccount) {
                        lastViewedAccount->searchTransactions(value);
                    }
                    else {
                        std::cout << "No account selected. Use 'view' to select an account.\n";
                    }
                }
                catch (const std::exception&) {
                    std::cout << "Error: Invalid input for search value.\n";
                }
            }
            else if (command.compare("exit") == 0) {
                break;
            }
            else {
                std::cout << "Invalid input, please type 'options' for a list of commands.\n";
            }
        }
        catch (const std::exception&) {
            std::cout << "Unexpected error occurred. Please try again.\n";
        }
    }

    std::cout << "Press any key to quit...";
    std::getchar();
    return 0;
}