#define CPPHTTPLIB_OPENSSL_SUPPORT
#pragma comment(lib, "libssl.lib")
#pragma comment(lib, "libcrypto.lib")
#pragma comment(lib, "crypt32.lib")

#include "httplib.h"
#include "json.hpp"
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <limits>
#include <cmath>
#include <map>
#include <cctype>
#include "Category.h"
#include "Transaction.h"

using namespace std;
using json = nlohmann::json;

// Validates numeric input to prevent crashes from non-numeric, negative, or trailing characters.
double getValidDouble(const string& prompt, const string& errorMessage) {
    double value = 0.0;
    while (true) {
        cout << prompt;
        if (cin >> value && isfinite(value) && value >= 0.0) {
            char nextChar = static_cast<char>(cin.peek());
            if (nextChar == '\n' || nextChar == EOF || isspace(static_cast<unsigned char>(nextChar))) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return value;
            }
        }
        cout << errorMessage;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Logic sends GET request, fetches API data, and ensures success or failure.
bool loadExchangeRates(map<string, double>& rates) {
    cout << "Fetching live exchange rates from the web..." << endl;
    try {
        httplib::Client cli("http://api.frankfurter.app");
        cli.set_follow_location(true);
        cli.enable_server_certificate_verification(false);
        auto res = cli.Get("/latest?from=USD");

        if (!res) {
            cout << "Error: Failed to connect to the exchange rate server ("
                << httplib::to_string(res.error()) << ")." << endl;
            return false;
        }

        if (res->status != 200) {
            cout << "Error: Received unexpected HTTP status code: "
                << res->status << endl;
            return false;
        }
        json data = json::parse(res->body);
        // Parse and converts JSON response rates

        if (!data.contains("rates") || !data["rates"].is_object()) {
            cout << "Error: JSON response does not contain 'rates' data." << endl;
            return false;
        }

        rates = data["rates"].get<map<string, double>>();
        rates["USD"] = 1.0;
        cout << "Success! Data loaded." << endl << endl;
        return true;

    } catch (const exception& e) {
        cout << "Error: Exception occurred. Failed to parse JSON response: " << e.what() << endl;
        return false;   
    }
}

// Additional logic to input for currency conversion based on provided currency code.
void convertCurrency(const map<string, double>& rates) {
    double budgetUSD = getValidDouble(
        "\nEnter your budget in USD: $",
        "\nINVALID! Enter a valid positive USD number: "
    );

    string targetCurrency;
    cout << endl << "Enter the target currency code (e.g., EUR, GBP, JPY): ";
    getline(cin >> ws, targetCurrency);

    while (!targetCurrency.empty() && isspace(static_cast<unsigned char>(targetCurrency.back()))) {
        targetCurrency.pop_back();
    }
    
    for (char& c : targetCurrency) {
        c = static_cast<char>(toupper(static_cast<unsigned char>(c)));
    }

    if (targetCurrency.length() != 3) {
        cout << endl << "INVALID! Currency code must be 3 letters exactly." << endl;
        return;
    }

    auto it = rates.find(targetCurrency);
    if (it == rates.end()) {
        cout << endl << "Currency code " << targetCurrency << " not found in available rates." << endl;
        return;
    }

    double rate = it->second;
    double convertedAmount = budgetUSD * rate;

    cout << fixed << setprecision(2);
    cout << endl << "Current USD to " << targetCurrency << " exchange rate: " << rate << endl;
    cout << "Your converted budget is: " << convertedAmount << " " << targetCurrency << endl;
}

// Prompts user for a description and validated dollar amount, then adds it to a category.
void getNeeds(Category& category) {
    string item;
    cout << endl << "Where's the money going?: ";
    getline(cin >> ws, item);

    if (item.empty()) {
        cout << endl << "Oops! Don't leave it blank." << endl;
        return;
    }

    double amount = getValidDouble(
        "\nHow much?: $",
        "\nINVALID! Positive dollar amount only."
    );

    Transaction newTransaction(item, amount);
    category.addTransaction(newTransaction);
    cout << endl << "Added '" << item << "' to " << category.getName() << "." << endl;
}

// Serializes current income and all category transactions to an external text file using try/catch.
void saveBudget(const string& filename, double income, const map<int, Category>& categories) {
    try {
        ofstream outFile;
        outFile.exceptions(ofstream::failbit | ofstream::badbit);
        outFile.open(filename);

        outFile << fixed << setprecision(2);
        outFile << "INCOME|" << income << "\n";
        for (const auto& pair : categories) {
            for (const auto& tx : pair.second.getTransactions()) {
                outFile << "ITEM|" << pair.first << "|" << tx.getItem() << "|" << tx.getAmount() << "\n";
            }
        }
        outFile.close();
        cout << endl << "Budget saved to '" << filename << "'." << endl;
    } catch (const ios_base::failure& e) {
        cout << endl << "ERROR: Failed to save file '" << filename << "' (" << e.what() << ")." << endl;
    } catch (const exception& e) {
        cout << endl << "Unexpected error while saving: " << e.what() << endl;
    }
}

// Reads and validates saved budget data from an external text file with exception handling.
void loadBudget(const string& filename, double& income, map<int, Category>& categories) {
    try {
        ifstream inFile(filename);
        if (!inFile.is_open()) {
            cout << endl << "ERROR: Could not open '" << filename << "'. Have you saved a budget yet?" << endl;
            return;
        }

        double loadedIncome = 0.0;
        map<int, Category> tempCategories = {
            {1, Category("Essentials")},
            {2, Category("Wants")},
            {3, Category("Savings")}
        };

        string line;
        while (getline(inFile, line)) {
            if (line.empty()) continue;

            if (line.rfind("INCOME|", 0) == 0) {
                string valueString = line.substr(7);
                size_t idx = 0;
                loadedIncome = stod(valueString, &idx);
                if (idx != valueString.length() || !isfinite(loadedIncome) || loadedIncome < 0.0) {
                    throw runtime_error("Corrupted income value.");
                }
            } else if (line.rfind("ITEM|", 0) == 0) {
                size_t p1 = line.find('|', 5);
                size_t p2 = line.rfind('|');
                if (p1 == string::npos || p2 == string::npos || p2 <= p1) {
                    throw runtime_error("Malformed item line.");
                }
                string categoryName = line.substr(5, p1 - 5);
                string itemName = line.substr(p1 + 1, p2 - (p1 + 1));
                string amountString = line.substr(p2 + 1);

                size_t categoryIdx = 0, amountIdx = 0;
                int categoryId = stoi(categoryName, &categoryIdx);
                double amount = stod(amountString, &amountIdx);

                if (categoryIdx != categoryName.length() || amountIdx != amountString.length() ||
                    itemName.empty() || tempCategories.find(categoryId) == tempCategories.end() ||
                    !isfinite(amount) || amount < 0.0) {
                    throw runtime_error("Invalid category, name, or amount.");
                }
                tempCategories.at(categoryId).addTransaction(Transaction(itemName, amount));
            }
        }
        inFile.close();

        income = loadedIncome;
        categories = move(tempCategories);
        cout << endl << "Budget loaded successfully from '" << filename << "'!" << endl;
    } catch (const exception& e) {
        cout << endl << "ERROR: Failed to load '" << filename << "' (" << e.what() << ")." << endl;
    }
}

// Initializes the core zero-based budgeting CLI loop.
int main() {
    map<string, double> exchangeRates;

    if (!loadExchangeRates(exchangeRates)) {
        cout << "Terminating program due to exchange fetch failure." << endl;
        return 1;
    }

    map<int, Category> categories = {
        {1, Category("Essentials")},
        {2, Category("Wants")},
        {3, Category("Savings")}
    };

    cout << "| ZERO-BASED BUDGET TOOL |" << endl;
    double income = getValidDouble(
        "\nEnter today's income: $",
        "\nINVALID. Enter a valid positive income: $"
    );

    int choice = 0;
    while (choice != 8) {
        double totalAllocated = 0.0;
        for (const auto& pair : categories) {
            totalAllocated += pair.second.getTotal();
        }
        double leftover = income - totalAllocated;

        if (abs(leftover) < 0.005) {
            leftover = 0.0;
        }

        cout << endl << "| ASSIGN INCOME |" << endl;
        cout << fixed << setprecision(2);
        cout << endl << "Income:    $" << income << endl;
        cout << "Allocated: $" << totalAllocated << endl;
        cout << "Leftover:  $" << leftover;

        if (leftover == 0.0) {
            cout << " PERFECT!" << endl;
        } else if (leftover < 0.0) {
            cout << " OVER BUDGET!" << endl;
        } else {
            cout << " Remaining" << endl;
        }
        cout << endl << "| OPTIONS |" << endl;

        cout << endl << "1. Essentials" << endl;
        cout << "2. Wants" << endl;
        cout << "3. Savings" << endl;
        cout << "4. Budget Breakdown" << endl;
        cout << "5. Convert Currency" << endl;
        cout << "6. Save Budget" << endl;
        cout << "7. Load Budget" << endl;
        cout << "8. Exit" << endl;
        cout << endl << "Enter a number (1-8): ";

        if (!(cin >> choice) || (cin.peek() != '\n' && cin.peek() != EOF && !isspace(static_cast<unsigned char>(cin.peek())))){
            cout << endl << "INVALID. Please enter a number between 1 and 8." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = 0;
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (categories.find(choice) != categories.end()) {
            getNeeds(categories.at(choice));
        } else {
            switch (choice) {
                case 4:
                    for (const auto& pair : categories) {
                        pair.second.displayItems();
                    }
                    break;
                case 5: // new case for conversion
                    convertCurrency(exchangeRates);
                    break;
                case 6: // Save budget to file
                    saveBudget("budget_data.txt", income, categories);
                    break;
                case 7: // Load budget from file
                    loadBudget("budget_data.txt", income, categories);
                    break;
                case 8:
                    if (leftover != 0.0) {
                        cout << endl << "A Zero-Based Budget should end with $0.00!" << endl;
                        cout << "All funds should receive a purpose." << endl;
                    }
                    cout << endl << "HAPPY BUDGETING!" << endl;
                    break;
                default:
                    cout << endl << "INVALID. Try again." << endl;
            }
        }
    }

    return 0;
}