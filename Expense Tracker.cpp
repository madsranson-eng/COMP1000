#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <windows.h>
#include <cctype>  // for tolower()
#include <map> // stores the category totals
#include <fstream> // for file input/output
#include <sstream>
#include <stdexcept>

class Expense
{
private:
    std::string description; // what it was
    double amount; // how much
    std::string type; // what group
public:
    Expense(std::string d, double a, std::string c)
    {
        description = d;
        amount = a;
        type = c;
    }
    std::string getDescription() const { return description; }
    double getAmount() const { return amount; }
    std::string getType() const { return type; }
};
void listExpenses(const std::vector<Expense> &expenses)
{
    if (expenses.empty())
    {
        std::cout << "No expenses to display.\n";
        return;
    }
    for (const Expense &expense : expenses)
    {
        std::cout << expense.getDescription() << " - £" << expense.getAmount()
                  << " (" << expense.getType() << ")\n";
    }
}
int readInt(const std::string &prompt, int min, int max)
{
    int value;
    while (true)
    {
        std::cout << prompt;
        if (std::cin >> value && value >= min && value <= max)
        {
            std::cin.ignore(10000, '\n');
            return value;
        }
        std::cout << "Please enter a number from " << min << " to " << max << ".\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }
}
double readPositiveDouble(const std::string &prompt)
{
    double value;
    while (true)
    {
        std::cout << prompt;
        if (std::cin >> value && value > 0)
        {
            std::cin.ignore(10000, '\n');
            return value;
        }
        std::cout << "Please enter an amount greater than 0.\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }
}
void addExpense(std::vector<Expense> &expenses)
{
    std::string description;
    while (true)
    {
        std::cout << "Description: ";
        std::getline(std::cin, description);
        if (description.find('|') == std::string::npos)
        {
            break;
        }
        std::cout << "Sorry, the '|' character isn't allowed.\n";
    }

    double amount = readPositiveDouble("Amount: ");

    std::string type;
    while (true)
    {
        std::cout << "Category (e.g. Food, Travel, Bills): ";
        std::getline(std::cin, type);
        if (type.find('|') == std::string::npos)
        {
            break;
        }
        std::cout << "Sorry, the '|' character isn't allowed.\n";
    }

    expenses.push_back(Expense(description, amount, type));
    std::cout << "Expense added.\n";
}
void waitForEnter()
{
    std::cout << "\nPress Enter to return to the menu...";
    std::cin.get(); // waits until the user presses Enter
}
double totalSpent(const std::vector<Expense> &expenses)
{
    double total = 0.0; // start at zero
    for (const Expense &expense : expenses)
    {
        total += expense.getAmount(); // add each expense's amount
    }
    return total; // hand the answer back
}
std::string toLower(std::string text)
{
    for (char &c : text)
    {
        c = std::tolower(static_cast<unsigned char>(c)); // make each letter lowercase
    }
    return text;
}
void filterByCategory(const std::vector<Expense> &expenses)
{
    std::string wanted;
    std::cout << "Category to show: ";
    std::getline(std::cin, wanted); // read what the user wants
    wanted = toLower(wanted); // convert to lowercase for comparison

    bool found = false; // nothing found yet

    for (const Expense &expense : expenses) // check every expense
    {
        if (toLower(expense.getType()) == wanted) // does this one match?
        {
            std::cout << expense.getDescription() << " - £" << expense.getAmount()
                      << " (" << expense.getType() << ")\n";

            found = true; // remember we found one
        }
    }

    if (!found)
    {
        std::cout << "No expenses in that category.\n";
    }
}
void summaryByCategory(const std::vector<Expense> &expenses)
{
    std::map<std::string, double> totals;

    for (const Expense &expense : expenses)
    {
        totals[toLower(expense.getType())] += expense.getAmount();
    }

    for (const auto &entry : totals)
    {
        std::cout << entry.first << ": £" << entry.second << "\n";
    }
}
bool saveExpenses(const std::vector<Expense> &expenses, const std::string &filename)
{
    std::ofstream file(filename); // open (or create) the file for writing

    if (!file) // did it fail to open?
    {
        std::cout << "Error: could not save to " << filename << "\n";
        return false; // tell the caller it failed
    }

    file << std::fixed << std::setprecision(2); // ensure amounts are formatted correctly

    for (const Expense &expense : expenses) // one line per expense
    {
        file << expense.getDescription() << '|' << expense.getAmount() << '|' << expense.getType() << '\n';
    }

    std::cout << "Saved " << expenses.size() << " expenses.\n";
    return true;
}
bool loadExpenses(std::vector<Expense> &expenses, const std::string &filename)
{
    std::ifstream file(filename); // open the file for READING
    if (!file)
    {
        std::cout << "No saved file found.\n";
        return false;
    }

    std::vector<Expense> loaded; // read into a new list first
    std::string line;
    int skipped = 0; // count broken lines

    while (std::getline(file, line)) // read one whole line at a time
    {
        std::stringstream ss(line); // treat this line as a stream
        std::string description, amountText, type;

        if (std::getline(ss, description, '|') && // read up to the first |
            std::getline(ss, amountText, '|') &&  // read up to the second |
            std::getline(ss, type)) // read the rest of the line
        {
            try
            {
                double amount = std::stod(amountText); // text → number ("3.50" → 3.5)
                if (amount > 0)
                {
                    loaded.push_back(Expense(description, amount, type));
                }
                else
                {
                    skipped++; // amount wasn't positive
                }
            }
            catch (const std::invalid_argument &)
            {
                skipped++; // amount wasn't a number
            }
            catch (const std::out_of_range &)
            {
                skipped++; // amount was a number but out of range
            }
        }
        else
        {
            skipped++;
        }
    }

    expenses = loaded; // replace the old list with what we read
    std::cout << "Loaded " << expenses.size() << " expenses.\n";
    if (skipped > 0)
    {
        std::cout << skipped << " broken line(s) were skipped.\n";
    }
    return true;
}
// Program entry point
int main()
{
    SetConsoleOutputCP(CP_UTF8); // so the £ symbol displays correctly in the Windows terminal
    std::cout << std::fixed << std::setprecision(2); // show all amounts with 2 decimal places
    std::vector<Expense> expenses;

    bool unsavedChanges = false; // true when there are changes not yet saved to file
    int choice;
    do
    {
        std::cout << "\n--- Expense Tracker ---\n";
        std::cout << "1. Add an expense\n";
        std::cout << "2. List all expenses\n";
        std::cout << "3. Filter by category\n";
        std::cout << "4. Total amount spent\n";
        std::cout << "5. Summary by category\n";
        std::cout << "6. Save expenses\n";
        std::cout << "7. Load expenses\n";
        std::cout << "0. Quit\n";
        choice = readInt("Enter your choice (0-7): ", 0, 7);
        switch (choice)
        {
        case 1:
            addExpense(expenses);
            unsavedChanges = true; // something new that isn't saved
            break;
        case 2:
            listExpenses(expenses);
            break;
        case 3:
            filterByCategory(expenses);
            break;
        case 4:
            if (expenses.empty())
            {
                std::cout << "No expenses to total.\n";
            }
            else
            {
                std::cout << "Total amount spent: £" << totalSpent(expenses) << "\n";
            }
            break;
        case 5:
            if (expenses.empty())
            {
                std::cout << "No expenses to summarise.\n";
            }
            else
            {
                summaryByCategory(expenses);
            }
            break;
        case 6:
            if (saveExpenses(expenses, "expenses.txt"))
            {
                unsavedChanges = false;
            }
            break;
        case 7:
            if (loadExpenses(expenses, "expenses.txt"))
            {
                unsavedChanges = false;
            }
            break;
        case 0:
            if (unsavedChanges)
            {
                char answer = 'n';
                std::cout << "You have unsaved expenses. Save before quitting? (y/n): ";
                std::cin >> answer;
                if (answer == 'y' || answer == 'Y')
                {
                    saveExpenses(expenses, "expenses.txt");
                }
            }
            std::cout << "Goodbye!\n";
            break;
        default:
            std::cout << "That's not an option, please choose 0-7.\n";
        } // closes the switch

        if (choice != 0)
        {
            waitForEnter(); // pause so the user can read the output
        }
    } while (choice != 0); // closes the do loop

    return 0;
}