/**
 * ============================================================================
 * Project: Inventory Management System (DSA Mini Project)
 * Language: C++17
 * Author: Vijay Kota
 * Repository: https://github.com/vijayKota2776/Inventory-Management-System-DSA-Mini-Project-.git
 *
 * Project Statement:
 *   "Maintain product quantities, update stock and calculate total stock
 *    across a given range of product IDs."
 *
 * Core DSA Implemented:
 *   1. Vector (Dynamic Array) : Contiguous memory storage of products
 *   2. Struct (Product)       : Groups product ID, name, and stock quantity
 *   3. Ordered Insertion      : Keeps products sorted by ID for fast lookups
 *   4. Binary Search          : O(log n) product search and boundary lookup
 *   5. Prefix Sum Array       : O(1) total stock & O(log n) range stock query
 *   6. File Storage           : Automatically persists inventory to inventory_data.txt
 * ============================================================================
 */

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <limits>
#include <fstream>
#include <sstream>

// ============================================================================
// 1. DATA STRUCTURE: Product Struct
// ============================================================================
struct Product {
    int id;           // Unique Product ID
    std::string name; // Product Name
    int quantity;     // Stock Quantity (always >= 0)

    Product(int p_id = 0, const std::string& p_name = "", int p_qty = 0)
        : id(p_id), name(p_name), quantity(p_qty) {}
};

// ============================================================================
// 2. CLASS: Inventory
// ============================================================================
class Inventory {
private:
    std::vector<Product> products;      // Dynamic array storing products sorted by ID
    std::vector<long long> prefixSum;   // Prefix sum array for constant-time range sums
    const std::string filename = "inventory_data.txt"; // Persistent file storage

    /**
     * @brief Recomputes the prefix sum array in O(n) time.
     * prefixSum[0] = 0
     * prefixSum[i] = prefixSum[i - 1] + products[i - 1].quantity
     */
    void rebuildPrefixSum() {
        prefixSum.assign(products.size() + 1, 0);
        for (size_t i = 0; i < products.size(); ++i) {
            prefixSum[i + 1] = prefixSum[i] + products[i].quantity;
        }
    }

public:
    Inventory() {
        prefixSum.push_back(0);
        // Automatically load persistent data from file on startup
        loadFromFile();
    }

    // ========================================================================
    // FILE STORAGE: Save to File
    // ========================================================================
    bool saveToFile() const {
        std::ofstream outFile(filename);
        if (!outFile.is_open()) {
            std::cout << " [!] Warning: Could not write to file '" << filename << "'.\n";
            return false;
        }

        outFile << "# INVENTORY DATABASE (Format: ID,Product_Name,Quantity)\n";
        for (const auto& prod : products) {
            outFile << prod.id << "," << prod.name << "," << prod.quantity << "\n";
        }

        outFile.close();
        return true;
    }

    // ========================================================================
    // FILE STORAGE: Load from File
    // ========================================================================
    bool loadFromFile() {
        std::ifstream inFile(filename);
        if (!inFile.is_open()) {
            // If file doesn't exist yet, start fresh
            return false;
        }

        products.clear();
        std::string line;
        int count = 0;

        while (std::getline(inFile, line)) {
            if (line.empty() || line[0] == '#') continue; // Skip comments and empty lines

            std::stringstream ss(line);
            std::string idStr, name, qtyStr;

            if (std::getline(ss, idStr, ',') &&
                std::getline(ss, name, ',') &&
                std::getline(ss, qtyStr)) {
                try {
                    int id = std::stoi(idStr);
                    int qty = std::stoi(qtyStr);

                    // Insert maintaining sorted order
                    auto it = std::lower_bound(
                        products.begin(), products.end(), id,
                        [](const Product& p, int val) { return p.id < val; }
                    );

                    if (it == products.end() || it->id != id) {
                        products.insert(it, Product(id, name, qty));
                        count++;
                    }
                } catch (...) {
                    // Skip invalid lines
                }
            }
        }

        inFile.close();
        rebuildPrefixSum();

        if (count > 0) {
            std::cout << " [*] Automatically loaded " << count 
                      << " product(s) from '" << filename << "'.\n";
        }
        return true;
    }

    // ========================================================================
    // DSA ALGORITHM: Binary Search by Product ID (O(log n))
    // ========================================================================
    int binarySearch(int targetId) const {
        if (products.empty()) return -1;

        int left = 0;
        int right = static_cast<int>(products.size()) - 1;

        while (left <= right) {
            int mid = left + (right - left) / 2; // Prevents integer overflow

            if (products[mid].id == targetId) {
                return mid; // Found
            } else if (products[mid].id < targetId) {
                left = mid + 1; // Search right half
            } else {
                right = mid - 1; // Search left half
            }
        }
        return -1; // Not found
    }

    // ========================================================================
    // FEATURE 1: Maintain Product Quantities — Add New Product (Ordered Insertion)
    // ========================================================================
    bool addProduct(int id, const std::string& name, int quantity) {
        if (id <= 0) {
            std::cout << " [!] Error: Product ID must be a positive integer.\n";
            return false;
        }
        if (name.empty()) {
            std::cout << " [!] Error: Product name cannot be empty.\n";
            return false;
        }
        if (quantity < 0) {
            std::cout << " [!] Error: Initial stock quantity cannot be negative.\n";
            return false;
        }

        // Binary search for insertion position using lower_bound: O(log n)
        auto it = std::lower_bound(
            products.begin(), products.end(), id,
            [](const Product& p, int val) { return p.id < val; }
        );

        // Prevent duplicate IDs
        if (it != products.end() && it->id == id) {
            std::cout << " [!] Error: Duplicate Product ID (" << id << ") already exists!\n";
            return false;
        }

        // Ordered insertion: O(n) shifting to maintain strictly sorted order
        products.insert(it, Product(id, name, quantity));

        // Rebuild prefix sum array
        rebuildPrefixSum();

        // Automatically save updated inventory to file
        saveToFile();

        std::cout << " [+] Product added successfully and saved to '" << filename << "':\n";
        std::cout << "     [ID: " << id << " | Name: " << name << " | Quantity: " << quantity << "]\n";
        return true;
    }

    // ========================================================================
    // FEATURE: Remove Product by ID
    // ========================================================================
    bool removeProduct(int id) {
        if (products.empty()) {
            std::cout << " [!] Inventory is empty. No products to remove.\n";
            return false;
        }

        int index = binarySearch(id);
        if (index == -1) {
            std::cout << " [!] Error: Product with ID " << id << " not found.\n";
            return false;
        }

        std::string removedName = products[index].name;

        // Erase element from vector (shifts subsequent elements left)
        products.erase(products.begin() + index);

        // Rebuild prefix sum array
        rebuildPrefixSum();

        // Automatically save updated inventory to file
        saveToFile();

        std::cout << " [-] Product removed successfully and updated in '" << filename << "':\n";
        std::cout << "     [ID: " << id << " | Name: " << removedName << "]\n";
        return true;
    }

    // ========================================================================
    // FEATURE 2: Search Product by ID (O(log n))
    // ========================================================================
    bool searchProduct(int id) const {
        if (products.empty()) {
            std::cout << " [!] Inventory is empty.\n";
            return false;
        }

        int index = binarySearch(id);
        if (index == -1) {
            std::cout << " [x] Product with ID " << id << " not found in inventory.\n";
            return false;
        }

        const Product& p = products[index];
        std::cout << "\n---------------- PRODUCT DETAILS ----------------\n";
        std::cout << "  Product ID    : " << p.id << "\n";
        std::cout << "  Product Name  : " << p.name << "\n";
        std::cout << "  Stock Quantity: " << p.quantity;
        if (p.quantity == 0) std::cout << " (OUT OF STOCK)";
        std::cout << "\n-------------------------------------------------\n";
        return true;
    }

    // ========================================================================
    // FEATURE 3: Update Stock Quantity
    // ========================================================================
    int getProductQuantity(int id, std::string& outName) const {
        int idx = binarySearch(id);
        if (idx == -1) return -1;
        outName = products[idx].name;
        return products[idx].quantity;
    }

    bool updateStockDirect(int id, int option, int amount) {
        if (products.empty()) {
            std::cout << " [!] Inventory is empty.\n";
            return false;
        }

        int index = binarySearch(id);
        if (index == -1) {
            std::cout << " [!] Error: Product with ID " << id << " not found.\n";
            return false;
        }

        int currentQty = products[index].quantity;
        int newQty = currentQty;

        if (option == 1) { // Add
            if (amount < 0) {
                std::cout << " [!] Error: Quantity to add cannot be negative.\n";
                return false;
            }
            newQty = currentQty + amount;
        } else if (option == 2) { // Deduct
            if (amount < 0) {
                std::cout << " [!] Error: Quantity to deduct cannot be negative.\n";
                return false;
            }
            if (amount > currentQty) {
                std::cout << " [!] Error: Cannot deduct " << amount 
                          << " units. Current stock is only " << currentQty << ".\n";
                return false;
            }
            newQty = currentQty - amount;
        } else if (option == 3) { // Set exact
            if (amount < 0) {
                std::cout << " [!] Error: Stock quantity cannot be negative.\n";
                return false;
            }
            newQty = amount;
        } else {
            std::cout << " [!] Invalid option.\n";
            return false;
        }

        products[index].quantity = newQty;
        rebuildPrefixSum();

        // Automatically save updated inventory to file
        saveToFile();

        std::cout << "\n [+] Stock updated successfully:\n";
        std::cout << "     Product       : " << products[index].name << " (ID: " << id << ")\n";
        std::cout << "     Previous Stock: " << currentQty << "\n";
        std::cout << "     Updated Stock : " << newQty;
        if (newQty == 0) std::cout << " (OUT OF STOCK)";
        std::cout << "\n";
        return true;
    }

    // ========================================================================
    // FEATURE 4: Display All Products (Sorted by Product ID)
    // ========================================================================
    void displayInventory() const {
        if (products.empty()) {
            std::cout << "\n [i] Inventory is currently empty.\n";
            return;
        }

        std::cout << "\n======================================================================\n";
        std::cout << "                     CURRENT PRODUCT INVENTORY                        \n";
        std::cout << "======================================================================\n";
        std::cout << std::left << std::setw(6) << "#" 
                  << std::setw(14) << "Product ID" 
                  << std::setw(28) << "Product Name" 
                  << std::setw(12) << "Quantity" 
                  << "Status\n";
        std::cout << "----------------------------------------------------------------------\n";

        for (size_t i = 0; i < products.size(); ++i) {
            std::string status = (products[i].quantity == 0) ? "OUT OF STOCK" : "IN STOCK";
            std::cout << std::left << std::setw(6) << (i + 1) 
                      << std::setw(14) << products[i].id 
                      << std::setw(28) << products[i].name 
                      << std::setw(12) << products[i].quantity 
                      << status << "\n";
        }
        std::cout << "----------------------------------------------------------------------\n";
        std::cout << " Total Products: " << products.size() << "\n";
        std::cout << "======================================================================\n\n";
    }

    // ========================================================================
    // FEATURE 5: Calculate Total Stock Across All Products (O(1))
    // ========================================================================
    long long getTotalStock() const {
        if (products.empty()) return 0;
        // prefixSum.back() holds the sum of all elements in constant time
        return prefixSum.back();
    }

    // ========================================================================
    // FEATURE 6: Calculate Total Stock Across a Given Range of Product IDs (O(log n))
    // ========================================================================
    long long getRangeStock(int startId, int endId) const {
        if (products.empty()) {
            std::cout << " [!] Inventory is empty.\n";
            return 0;
        }

        // Auto-correct if user gives inverted range
        if (startId > endId) {
            std::swap(startId, endId);
        }

        // Binary search for left boundary: first product with id >= startId
        auto itLeft = std::lower_bound(
            products.begin(), products.end(), startId,
            [](const Product& p, int val) { return p.id < val; }
        );

        // Binary search for right boundary: first product with id > endId
        auto itRight = std::upper_bound(
            products.begin(), products.end(), endId,
            [](int val, const Product& p) { return val < p.id; }
        );

        // Check if any product falls within the queried range
        if (itLeft == products.end() || itLeft >= itRight) {
            std::cout << " [i] No products found in the ID range [" << startId << " .. " << endId << "].\n";
            std::cout << "     Total Stock in Range: 0 units\n";
            return 0;
        }

        int leftIdx = static_cast<int>(std::distance(products.begin(), itLeft));
        int rightIdx = static_cast<int>(std::distance(products.begin(), itRight)) - 1;

        // Prefix Sum formula: RangeSum = prefix[rightIdx + 1] - prefix[leftIdx]
        long long rangeSum = prefixSum[rightIdx + 1] - prefixSum[leftIdx];

        std::cout << "\n----------------- RANGE STOCK RESULT -----------------\n";
        std::cout << " Product ID Range         : [" << startId << " .. " << endId << "]\n";
        std::cout << " Matched Products         : ID #" << products[leftIdx].id << " to #" << products[rightIdx].id << "\n";
        std::cout << " Total Stock in Range     : " << rangeSum << " units\n";
        std::cout << "------------------------------------------------------\n";

        return rangeSum;
    }
};

// ============================================================================
// HELPER FUNCTIONS FOR USER INPUT
// ============================================================================
void clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void printBanner() {
    std::cout << "\n===============================================================\n";
    std::cout << "                  INVENTORY MANAGEMENT SYSTEM                  \n";
    std::cout << "===============================================================\n";
}

void printMenu() {
    std::cout << "\n------------------------- MENU --------------------------------\n";
    std::cout << "  1. Add New Product                                           \n";
    std::cout << "  2. Remove Product                                            \n";
    std::cout << "  3. Search Product by ID                                      \n";
    std::cout << "  4. Update Stock Quantity                                     \n";
    std::cout << "  5. Display All Products                                      \n";
    std::cout << "  6. Calculate Total Stock                                     \n";
    std::cout << "  7. Calculate Stock in ID Range                               \n";
    std::cout << "  0. Exit Application                                          \n";
    std::cout << "---------------------------------------------------------------\n";
    std::cout << " Enter your choice [0-7]: ";
}

// ============================================================================
// MAIN FUNCTION
// ============================================================================
int main() {
    Inventory inventory;
    printBanner();

    int choice = -1;
    while (choice != 0) {
        printMenu();
        if (!(std::cin >> choice)) {
            std::cout << " [!] Invalid input! Please enter a number between 0 and 6.\n";
            clearInputBuffer();
            continue;
        }

        switch (choice) {
            case 1: {
                int id, qty;
                std::string name;
                std::cout << "\n--- Add New Product ---\n";
                std::cout << " Enter Product ID (positive integer): ";
                if (!(std::cin >> id)) {
                    std::cout << " [!] Invalid ID. Must be an integer.\n";
                    clearInputBuffer();
                    break;
                }
                clearInputBuffer();

                std::cout << " Enter Product Name: ";
                std::getline(std::cin, name);

                std::cout << " Enter Initial Stock Quantity: ";
                if (!(std::cin >> qty)) {
                    std::cout << " [!] Invalid Quantity. Must be an integer.\n";
                    clearInputBuffer();
                    break;
                }

                inventory.addProduct(id, name, qty);
                break;
            }
            case 2: {
                int id;
                std::cout << "\n--- Remove Product ---\n";
                std::cout << " Enter Product ID to remove: ";
                if (!(std::cin >> id)) {
                    std::cout << " [!] Invalid ID. Must be an integer.\n";
                    clearInputBuffer();
                    break;
                }
                inventory.removeProduct(id);
                break;
            }
            case 3: {
                int id;
                std::cout << "\n--- Search Product by ID ---\n";
                std::cout << " Enter Product ID to search: ";
                if (!(std::cin >> id)) {
                    std::cout << " [!] Invalid ID.\n";
                    clearInputBuffer();
                    break;
                }
                inventory.searchProduct(id);
                break;
            }
            case 4: {
                int id;
                std::cout << "\n--- Update Stock Quantity ---\n";
                std::cout << " Enter Product ID: ";
                if (!(std::cin >> id)) {
                    std::cout << " [!] Invalid ID.\n";
                    clearInputBuffer();
                    break;
                }

                std::string prodName;
                int currQty = inventory.getProductQuantity(id, prodName);
                if (currQty == -1) {
                    std::cout << " [!] Product with ID " << id << " not found.\n";
                    break;
                }

                std::cout << "\n Product: " << prodName << " | Current Stock: " << currQty << " units\n";
                std::cout << "  1. Add Stock\n";
                std::cout << "  2. Deduct Stock\n";
                std::cout << "  3. Set Exact Stock Quantity\n";
                std::cout << " Choose action [1-3]: ";

                int opChoice, amount;
                if (!(std::cin >> opChoice) || opChoice < 1 || opChoice > 3) {
                    std::cout << " [!] Invalid option. Update cancelled.\n";
                    clearInputBuffer();
                    break;
                }

                if (opChoice == 1) {
                    std::cout << " Enter quantity to add: ";
                } else if (opChoice == 2) {
                    std::cout << " Enter quantity to deduct: ";
                } else {
                    std::cout << " Enter new total quantity: ";
                }

                if (!(std::cin >> amount)) {
                    std::cout << " [!] Invalid quantity entered.\n";
                    clearInputBuffer();
                    break;
                }

                inventory.updateStockDirect(id, opChoice, amount);
                break;
            }
            case 5: {
                inventory.displayInventory();
                break;
            }
            case 6: {
                long long total = inventory.getTotalStock();
                std::cout << "\n=========================================\n";
                std::cout << " Total Stock: " << total << " units\n";
                std::cout << "=========================================\n";
                break;
            }
            case 7: {
                int startId, endId;
                std::cout << "\n--- Calculate Stock in ID Range ---\n";
                std::cout << " Enter Start Product ID: ";
                if (!(std::cin >> startId)) {
                    std::cout << " [!] Invalid start ID.\n";
                    clearInputBuffer();
                    break;
                }
                std::cout << " Enter End Product ID: ";
                if (!(std::cin >> endId)) {
                    std::cout << " [!] Invalid end ID.\n";
                    clearInputBuffer();
                    break;
                }
                inventory.getRangeStock(startId, endId);
                break;
            }
            case 0: {
                std::cout << "\n Exiting Inventory Management System. Data saved to 'inventory_data.txt'. Goodbye!\n";
                break;
            }
            default: {
                std::cout << " [!] Invalid option. Please select 0 to 7.\n";
                break;
            }
        }
    }

    return 0;
}
