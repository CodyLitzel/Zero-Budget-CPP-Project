#define CPPHTTPLIB_OPENSSL_SUPPORT
#pragma comment(lib, "libssl.lib")
#pragma comment(lib, "libcrypto.lib")
#pragma comment(lib, "crypt32.lib")

#include "httplib.h"
#include "json.hpp"
#include <iostream>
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

// Logic sends GET request, fetches API data, and ensures success or failure.
bool loadExchangeRates(map<string, double>& rates) {
    cout << "Fetching live exchange rates from the web..." << endl;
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

    // Parse and converts JSON response rates
    try {
        json data = json::parse(res->body);

        if (!data.contains("rates") || !data["rates"].is_object()) {
            cout << "Error: JSON response does not contain 'rates' data." << endl;
            return false;
        }

        rates = data["rates"].get<map<string, double>>();
        rates["USD"] = 1.0;
        cout << "Success! Data loaded." << endl << endl;
        return true;

    } catch (const json::parse_error& e) {
        cout << "Error: Failed to parse JSON response: " << e.what() << endl;
        return false;   
    }
}

// Additional logic to input for currency conversion based on provided currency code.
void convertCurrency(const map<string, double>& rates) {
    double budgetUSD = 0.0;
    string targetCurrency;

    cout << endl << "Enter your budget in USD: ";
    while (!(cin >> budgetUSD) || budgetUSD < 0) {
        cout << "INVALID. Enter a positive USD value: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cout << "Enter the 3-letter currency code to convert to (e.g., EUR, JPY): ";
    cin >> targetCurrency;

    for (char& c : targetCurrency) {
        c = static_cast<char>(toupper(static_cast<unsigned char>(c)));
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

void getNeeds(Category& category) {
    double amount;
    string item;

    cout << endl << "Where's the money going?: ";
    getline(cin >> ws, item);

    cout << endl << "How much?: $";
    while (!(cin >> amount) || amount < 0) {
        cout << "INVALID. Positive value only: $";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    Transaction newTransaction(item, amount);
    category.addTransaction(newTransaction);
    cout << endl << "Added '" << item << "' to " << category.getName() << "." << endl;
}

int main() {
    map<string, double> exchangeRates;

    if (!loadExchangeRates(exchangeRates)) {
        cout << "Terminating program due to exchange fetch failure." << endl;
        return 1;
    }

    double income = 0.0;
    
    map<int, Category> categories = {
        {1, Category("Essentials")},
        {2, Category("Wants")},
        {3, Category("Savings")}
    };

    cout << "| ZERO-BASED BUDGET TOOL |" << endl;
    cout << endl << "Enter today's income: $";
    while (!(cin >> income) || income < 0) {
        cout << endl << "INVALID. Enter a valid income: $";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    int choice = 0;
    while (choice != 6) {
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
        cout << "5. Convert Currency" << endl; // new option in budget app
        cout << "6. Exit" << endl;
        cout << endl << "Enter a number (1-6): ";

        if (!(cin >> choice)) {
            cout << endl << "INVALID. Please enter a number between 1 and 6." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = 0;
            continue;
        }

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
                case 6:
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