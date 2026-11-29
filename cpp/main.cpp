/**
 * ============================================================================
 * Project: Inventory Management System — DSA Mini Project
 * Language: C++17
 * Author: Vijay Kota
 * Repository: https://github.com/vijayKota2776/Inventory-Management-System-DSA-Mini-Project-.git
 *
 * Core DSA Concepts Implemented:
 *  1. Vector (Dynamic Array)      - Dynamic storage, size vs capacity
 *  2. Struct                      - Structured data representation (Product)
 *  3. Ordered Insertion / Sorting - Maintains sorted order by Product ID
 *  4. Binary Search               - O(log n) product lookup
 *  5. Prefix Sum Array            - O(1) total stock & O(log n) range stock queries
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
/**
 * @brief Represents a single product entity in the inventory.
 * 
 * In C++, a struct is functionally identical to a class except members default
 * to public. It groups logically related attributes together into a contiguous
 * memory block.
 */
struct Product {
    int id;           // Unique product identifier (used as key for binary search)
    std::string name; // Human-readable product name
    int quantity;     // Available stock quantity (always >= 0)

    // Constructor for convenient initialization
    Product(int p_id = 0, const std::string& p_name = "", int p_qty = 0)
        : id(p_id), name(p_name), quantity(p_qty) {}
};

// ============================================================================
// 2. CLASS: Inventory
// ============================================================================
/**
 * @brief Manages the collection of products using DSA principles.
 * 
 * Encapsulates the product vector and prefix sum array. Enforces strict
 * invariants:
 *   - Products are ALWAYS stored sorted by Product ID in ascending order.
 *   - Product IDs are strictly unique (no duplicates).
 *   - Quantities are strictly non-negative.
 *   - Prefix sum array is synchronized after any state mutation.
 */
class Inventory {
private:
    // Core dynamic storage for products
    std::vector<Product> products;

    // Prefix sum array: prefix[i] stores the sum of quantities of the first i products
    // prefix[0] is always 0 (identity element for summation)
    // prefix.size() is always products.size() + 1
    std::vector<long long> prefixSum;

    /**
     * @brief Rebuilds the prefix sum array from the current products vector.
     * Time Complexity: O(n)
     * Space Complexity: O(n) auxiliary space
     * 
     * Why O(n)? We must iterate once through all n products to compute cumulative sums:
     *   prefixSum[0] = 0
     *   prefixSum[i] = prefixSum[i - 1] + products[i - 1].quantity
     */
    void rebuildPrefixSum() {
        prefixSum.assign(products.size() + 1, 0);
        for (size_t i = 0; i < products.size(); ++i) {
            prefixSum[i + 1] = prefixSum[i] + products[i].quantity;
        }
    }

public:
    Inventory() {
        // Initialize prefix sum with base 0
        prefixSum.push_back(0);
    }

    // ========================================================================
    // ALGORITHM: Custom Binary Search
    // Time Complexity: O(log n)
    // Space Complexity: O(1)
    // ========================================================================
    /**
     * @brief Performs standard iterative binary search on the sorted products vector.
     * @param targetId The product ID to find.
     * @return Index of product if found; -1 if not found.
     * 
     * Step-by-Step Mechanism:
     *  1. Initialize left boundary = 0, right boundary = n - 1.
     *  2. Calculate middle index: mid = left + (right - left) / 2 (avoids integer overflow).
     *  3. If products[mid].id == targetId: Found! Return mid.
     *  4. If products[mid].id < targetId: Target is in the right half -> left = mid + 1.
     *  5. If products[mid].id > targetId: Target is in the left half -> right = mid - 1.
     *  6. If left > right: Search space exhausted, product does not exist.
     */
    int binarySearch(int targetId) const {
        if (products.empty()) return -1;

        int left = 0;
        int right = static_cast<int>(products.size()) - 1;

        while (left <= right) {
            int mid = left + (right - left) / 2;

            if (products[mid].id == targetId) {
                return mid; // Target found
            } else if (products[mid].id < targetId) {
                left = mid + 1; // Discard left half
            } else {
                right = mid - 1; // Discard right half
            }
        }
        return -1; // Target not found
    }

    // ========================================================================
    // ALGORITHM: Ordered Insertion
    // Time Complexity: O(log n) search + O(n) element shifting = O(n) overall
    // ========================================================================
    /**
     * @brief Adds a new product while maintaining sorted order by Product ID.
     * @param id Unique Product ID
     * @param name Product Name
     * @param quantity Initial Stock Quantity (must be >= 0)
     * @return true if added successfully, false if duplicate or invalid.
     */
    bool addProduct(int id, const std::string& name, int quantity) {
        if (id <= 0) {
            std::cout << " [!] Error: Product ID must be a positive integer.\n";
            return false;
        }
        if (name.empty()) {
            std::cout << " [!] Error: Product name cannot be blank.\n";
            return false;
        }
        if (quantity < 0) {
            std::cout << " [!] Error: Stock quantity cannot be negative.\n";
            return false;
        }

        // Use std::lower_bound (Binary Search) to find insertion position in O(log n)
        // lower_bound returns iterator to first element with id >= targetId
        auto it = std::lower_bound(
            products.begin(), products.end(), id,
            [](const Product& prod, int val) {
                return prod.id < val;
            }
        );

        // Check for duplicate ID
        if (it != products.end() && it->id == id) {
            std::cout << " [!] Error: Duplicate Product ID (" << id << ") already exists!\n";
            return false;
        }

        // Insert at the identified position to maintain sorted order
        // Note: vector::insert shifts elements to the right, which takes O(n) time.
        products.insert(it, Product(id, name, quantity));

        // Rebuild prefix sum to maintain invariant
        rebuildPrefixSum();

        std::cout << " [+] Product added successfully! [ID: " << id << " | " << name 
                  << " | Qty: " << quantity << "]\n";
        return true;
    }

    // ========================================================================
    // FEATURE: Stock Update
    // Time Complexity: O(log n) search + O(n) prefix rebuild = O(n) overall
    // ========================================================================
    /**
     * @brief Updates the stock quantity of an existing product.
     * @param id Target Product ID
     * @param changeDelta Quantity change (+ve to add stock, -ve to remove stock)
     * @return true if update succeeded, false otherwise.
     */
    bool updateStock(int id, int changeDelta) {
        if (products.empty()) {
            std::cout << " [!] Inventory is empty. No products to update.\n";
            return false;
        }

        int index = binarySearch(id);
        if (index == -1) {
            std::cout << " [!] Error: Product with ID " << id << " not found in inventory.\n";
            return false;
        }

        int currentQty = products[index].quantity;
        int newQty = currentQty + changeDelta;

        if (newQty < 0) {
            std::cout << " [!] Error: Cannot deduct " << (-changeDelta) 
                      << " units. Available stock is only " << currentQty 
                      << " (negative stock prevented).\n";
            return false;
        }

        products[index].quantity = newQty;
        rebuildPrefixSum();

        std::cout << " [*] Stock updated for Product ID " << id << " (" << products[index].name << "):\n";
        std::cout << "     Previous: " << currentQty << " -> New: " << newQty;
        if (newQty == 0) {
            std::cout << " (WARNING: Product is now OUT OF STOCK)";
        }
        std::cout << "\n";
        return true;
    }

    // ========================================================================
    // FEATURE: Search and Display Single Product
    // Time Complexity: O(log n)
    // ========================================================================
    bool searchProduct(int id) const {
        if (products.empty()) {
            std::cout << " [!] Inventory is empty.\n";
            return false;
        }

        int index = binarySearch(id);
        if (index == -1) {
            std::cout << " [x] Product with ID " << id << " NOT FOUND.\n";
            return false;
        }

        const Product& p = products[index];
        std::cout << "\n================ PRODUCT DETAILS ================\n";
        std::cout << "  Product ID    : " << p.id << "\n";
        std::cout << "  Product Name  : " << p.name << "\n";
        std::cout << "  Stock Quantity: " << p.quantity << (p.quantity == 0 ? " (Out of Stock)" : "") << "\n";
        std::cout << "  Vector Index  : " << index << " (0-indexed position in sorted array)\n";
        std::cout << "=================================================\n\n";
        return true;
    }

    // ========================================================================
    // FEATURE: Display All Products
    // Time Complexity: O(n)
    // ========================================================================
    void displayInventory() const {
        if (products.empty()) {
            std::cout << "\n [i] Inventory is currently empty.\n";
            return;
        }

        std::cout << "\n======================================================================\n";
        std::cout << "                     CURRENT PRODUCT INVENTORY                        \n";
        std::cout << "======================================================================\n";
        std::cout << std::left << std::setw(8) << "Index" 
                  << std::setw(12) << "Product ID" 
                  << std::setw(28) << "Product Name" 
                  << std::setw(12) << "Quantity" 
                  << std::setw(10) << "Status" << "\n";
        std::cout << "----------------------------------------------------------------------\n";

        for (size_t i = 0; i < products.size(); ++i) {
            std::string status = (products[i].quantity == 0) ? "OUT OF STOCK" : "IN STOCK";
            std::cout << std::left << std::setw(8) << i 
                      << std::setw(12) << products[i].id 
                      << std::setw(28) << products[i].name 
                      << std::setw(12) << products[i].quantity 
                      << std::setw(10) << status << "\n";
        }
        std::cout << "----------------------------------------------------------------------\n";
        std::cout << " Total Products Listed: " << products.size() 
                  << " | Vector Capacity: " << products.capacity() << "\n";
        std::cout << "======================================================================\n\n";
    }

    // ========================================================================
    // FEATURE: Total Stock Calculation via Prefix Sum
    // Time Complexity: O(1)
    // ========================================================================
    long long getTotalStock() const {
        if (products.empty()) return 0;
        // The last element of the prefix sum array represents the sum of all elements!
        return prefixSum.back();
    }

    // ========================================================================
    // FEATURE: Range Stock Query via Prefix Sum + Binary Search
    // Time Complexity: O(log n)
    // Formula: RangeSum = prefix[rightIdx + 1] - prefix[leftIdx]
    // ========================================================================
    /**
     * @brief Calculates total stock between two Product IDs, inclusive.
     * @param startId Starting Product ID (inclusive)
     * @param endId Ending Product ID (inclusive)
     * @return Total quantity of products in the given ID range.
     * 
     * Mechanism:
     *  1. Use std::lower_bound to find the first product with id >= startId in O(log n).
     *  2. Use std::upper_bound to find the first product with id > endId in O(log n).
     *  3. The inclusive index range is [firstIdx, lastIdx].
     *  4. If firstIdx > lastIdx, no products exist in the range -> returns 0.
     *  5. Otherwise, calculate sum in O(1): prefixSum[lastIdx + 1] - prefixSum[firstIdx].
     */
    long long getRangeStock(int startId, int endId) const {
        if (products.empty()) {
            std::cout << " [!] Inventory is empty.\n";
            return 0;
        }

        if (startId > endId) {
            std::cout << " [!] Warning: startId (" << startId << ") > endId (" << endId 
                      << "). Swapping boundaries automatically.\n";
            std::swap(startId, endId);
        }

        // Binary search for left boundary: first product with id >= startId
        auto itLeft = std::lower_bound(
            products.begin(), products.end(), startId,
            [](const Product& prod, int val) {
                return prod.id < val;
            }
        );

        // Binary search for right boundary: first product with id > endId
        auto itRight = std::upper_bound(
            products.begin(), products.end(), endId,
            [](int val, const Product& prod) {
                return val < prod.id;
            }
        );

        // Check if any products fall within the range
        if (itLeft == products.end() || itLeft >= itRight) {
            std::cout << " [i] No products found in the ID range [" << startId << " - " << endId << "].\n";
            return 0;
        }

        int leftIdx = static_cast<int>(std::distance(products.begin(), itLeft));
        int rightIdx = static_cast<int>(std::distance(products.begin(), itRight)) - 1;

        // Apply Prefix Sum formula: prefix[rightIdx + 1] - prefix[leftIdx]
        long long rangeSum = prefixSum[rightIdx + 1] - prefixSum[leftIdx];

        std::cout << "\n---------------- RANGE STOCK CALCULATION ----------------\n";
        std::cout << " Queried ID Range         : [" << startId << " .. " << endId << "]\n";
        std::cout << " Matched Product ID Range : [" << products[leftIdx].id << " .. " << products[rightIdx].id << "]\n";
        std::cout << " Vector Index Range       : [" << leftIdx << " .. " << rightIdx << "]\n";
        std::cout << " Formula Used             : prefix[" << (rightIdx + 1) << "] - prefix[" << leftIdx << "]\n";
        std::cout << " Calculation              : " << prefixSum[rightIdx + 1] << " - " << prefixSum[leftIdx] 
                  << " = " << rangeSum << " units\n";
        std::cout << "---------------------------------------------------------\n";

        return rangeSum;
    }

    // ========================================================================
    // FEATURE: Display Prefix Sum Array (Educational Demonstration)
    // ========================================================================
    void displayPrefixSumDetails() const {
        if (products.empty()) {
            std::cout << " [i] Inventory is empty. Prefix sum is: [ 0 ]\n";
            return;
        }

        std::cout << "\n================== PREFIX SUM ARRAY TRACE ==================\n";
        std::cout << " Vector Index (i) : ";
        for (size_t i = 0; i < prefixSum.size(); ++i) {
            std::cout << std::setw(6) << i;
        }
        std::cout << "\n Prefix Value     : ";
        for (long long val : prefixSum) {
            std::cout << std::setw(6) << val;
        }
        std::cout << "\n Product Ref (i-1): " << std::setw(6) << "base";
        for (size_t i = 0; i < products.size(); ++i) {
            std::string ref = "#" + std::to_string(products[i].id);
            std::cout << std::setw(6) << ref;
        }
        std::cout << "\n============================================================\n";
        std::cout << " Explanation: prefix[i] stores the sum of quantities of the\n"
                  << " first i products. Range [L..R] = prefix[R+1] - prefix[L].\n\n";
    }

    // Utility getters for inspectability
    size_t size() const { return products.size(); }
    size_t capacity() const { return products.capacity(); }
    bool empty() const { return products.empty(); }

    /**
     * @brief Populates sample products for quick viva demonstration.
     */
    void loadSampleData() {
        if (!products.empty()) {
            std::cout << " [!] Inventory already has data. Clear or keep existing data.\n";
            return;
        }
        // Ordered insertion handles sorted placement
        addProduct(101, "Mechanical Keyboard", 25);
        addProduct(102, "Wireless Mouse", 40);
        addProduct(103, "USB-C Hub", 12);
        addProduct(104, "Gaming Monitor 27-inch", 50);
        addProduct(105, "Noise Cancelling Headphones", 8);
        std::cout << " [+] 5 Sample products loaded successfully for demonstration!\n";
    }

    // ========================================================================
    // FEATURE: Persistent File I/O (Save & Load)
    // ========================================================================
    /**
     * @brief Saves the current inventory to a persistent text/CSV file.
     * @param filename Path of the file to write to.
     * @return true on success, false if file could not be opened.
     */
    bool saveToFile(const std::string& filename = "inventory_data.txt") const {
        std::ofstream outFile(filename);
        if (!outFile.is_open()) {
            std::cout << " [!] Error: Could not open/create file '" << filename << "' for writing.\n";
            return false;
        }

        // Header comments explaining file structure
        outFile << "# INVENTORY DATABASE FILE (Format: ID,Product_Name,Quantity)\n";
        outFile << "# Maintained in sorted order by Product ID for Binary Search\n";

        for (const auto& prod : products) {
            outFile << prod.id << "," << prod.name << "," << prod.quantity << "\n";
        }

        outFile.close();
        std::cout << " [+] Successfully saved " << products.size() << " product(s) to '" << filename << "'.\n";
        return true;
    }

    /**
     * @brief Loads inventory records from a persistent text/CSV file.
     * @param filename Path of the file to read from.
     * @return true on success, false if file could not be opened.
     */
    bool loadFromFile(const std::string& filename = "inventory_data.txt") {
        std::ifstream inFile(filename);
        if (!inFile.is_open()) {
            std::cout << " [!] Error: Could not open file '" << filename << "' for reading.\n";
            return false;
        }

        products.clear();
        std::string line;
        int loadedCount = 0;

        while (std::getline(inFile, line)) {
            // Skip empty lines or comment lines starting with '#'
            if (line.empty() || line[0] == '#') continue;

            std::stringstream ss(line);
            std::string idStr, name, qtyStr;

            if (std::getline(ss, idStr, ',') &&
                std::getline(ss, name, ',') &&
                std::getline(ss, qtyStr)) {
                
                try {
                    int id = std::stoi(idStr);
                    int qty = std::stoi(qtyStr);
                    // Add via ordered insertion
                    addProduct(id, name, qty);
                    loadedCount++;
                } catch (...) {
                    // Ignore malformed rows
                }
            }
        }

        inFile.close();
        rebuildPrefixSum();
        std::cout << " [+] Finished loading " << loadedCount << " product(s) from '" << filename << "'.\n";
        return true;
    }
};

// ============================================================================
// HELPER FUNCTIONS FOR USER INTERACTION
// ============================================================================
void clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void printBanner() {
    std::cout << "\n===============================================================\n";
    std::cout << "           INVENTORY MANAGEMENT SYSTEM (DSA MINI PROJECT)      \n";
    std::cout << "       Vector | Struct | Binary Search | Prefix Sum Array      \n";
    std::cout << "===============================================================\n";
}

void printMenu() {
    std::cout << "\n----------------------- MAIN MENU -----------------------------\n";
    std::cout << "  1. Add New Product (Ordered Insertion by ID)                 \n";
    std::cout << "  2. Search Product by ID (Binary Search - O(log n))           \n";
    std::cout << "  3. Update Stock Quantity (Add / Deduct)                      \n";
    std::cout << "  4. Display All Products (Sorted Table)                       \n";
    std::cout << "  5. Calculate Total Stock (Prefix Sum - O(1))                 \n";
    std::cout << "  6. Calculate Range Stock (Prefix Sum + Binary Search)        \n";
    std::cout << "  7. View Prefix Sum Array Trace (Educational Walkthrough)     \n";
    std::cout << "  8. Load Sample Demo Data                                     \n";
    std::cout << "  9. Display DSA Complexity Table                              \n";
    std::cout << " 10. Save Inventory to File (inventory_data.txt)               \n";
    std::cout << " 11. Load Inventory from File (inventory_data.txt)             \n";
    std::cout << "  0. Exit Application                                          \n";
    std::cout << "---------------------------------------------------------------\n";
    std::cout << " Enter your choice [0-11]: ";
}

void printComplexityTable() {
    std::cout << "\n========================================================================\n";
    std::cout << "                      DSA TIME & SPACE COMPLEXITY ANALYSIS              \n";
    std::cout << "========================================================================\n";
    std::cout << std::left << std::setw(26) << "Operation" 
              << std::setw(16) << "Time Complexity" 
              << std::setw(14) << "Space" 
              << "Explanation / Algorithm\n";
    std::cout << "------------------------------------------------------------------------\n";
    std::cout << std::left << std::setw(26) << "Add Product" 
              << std::setw(16) << "O(n)" 
              << std::setw(14) << "O(1)" 
              << "Binary search O(log n) + vector shifting O(n)\n";
    std::cout << std::left << std::setw(26) << "Search Product" 
              << std::setw(16) << "O(log n)" 
              << std::setw(14) << "O(1)" 
              << "Custom Binary Search halving search space\n";
    std::cout << std::left << std::setw(26) << "Update Stock" 
              << std::setw(16) << "O(n)" 
              << std::setw(14) << "O(1)" 
              << "Binary search O(log n) + prefix sum rebuild O(n)\n";
    std::cout << std::left << std::setw(26) << "Display Inventory" 
              << std::setw(16) << "O(n)" 
              << std::setw(14) << "O(1)" 
              << "Linear traversal of vector elements\n";
    std::cout << std::left << std::setw(26) << "Calculate Total Stock" 
              << std::setw(16) << "O(1)" 
              << std::setw(14) << "O(1)" 
              << "Direct access to prefixSum.back()\n";
    std::cout << std::left << std::setw(26) << "Range Stock Query" 
              << std::setw(16) << "O(log n)" 
              << std::setw(14) << "O(1)" 
              << "Two binary searches O(log n) + O(1) prefix subtraction\n";
    std::cout << std::left << std::setw(26) << "Prefix Construction" 
              << std::setw(16) << "O(n)" 
              << std::setw(14) << "O(n)" 
              << "Single pass prefix accumulation of size N+1\n";
    std::cout << "========================================================================\n\n";
}

// ============================================================================
// MAIN FUNCTION: Menu Loop
// ============================================================================
int main() {
    Inventory inventory;
    printBanner();

    int choice = -1;
    while (choice != 0) {
        printMenu();
        if (!(std::cin >> choice)) {
            std::cout << " [!] Invalid input! Please enter a numeric choice.\n";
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
                    std::cout << " [!] Invalid ID input. Must be an integer.\n";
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
                std::cout << "\n--- Search Product by ID ---\n";
                std::cout << " Enter Product ID to search: ";
                if (!(std::cin >> id)) {
                    std::cout << " [!] Invalid ID input.\n";
                    clearInputBuffer();
                    break;
                }
                inventory.searchProduct(id);
                break;
            }
            case 3: {
                int id, delta;
                std::cout << "\n--- Update Stock Quantity ---\n";
                std::cout << " Enter Product ID: ";
                if (!(std::cin >> id)) {
                    std::cout << " [!] Invalid ID input.\n";
                    clearInputBuffer();
                    break;
                }
                std::cout << " Enter Stock Delta (+ to add, - to deduct): ";
                if (!(std::cin >> delta)) {
                    std::cout << " [!] Invalid quantity delta.\n";
                    clearInputBuffer();
                    break;
                }
                inventory.updateStock(id, delta);
                break;
            }
            case 4: {
                inventory.displayInventory();
                break;
            }
            case 5: {
                long long total = inventory.getTotalStock();
                std::cout << "\n=========================================\n";
                std::cout << " Total Stock across all products: " << total << " units\n";
                std::cout << " Time Complexity: O(1) via Prefix Sum\n";
                std::cout << "=========================================\n";
                break;
            }
            case 6: {
                int startId, endId;
                std::cout << "\n--- Range Stock Calculation ---\n";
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
            case 7: {
                inventory.displayPrefixSumDetails();
                break;
            }
            case 8: {
                inventory.loadSampleData();
                break;
            }
            case 9: {
                printComplexityTable();
                break;
            }
            case 10: {
                std::cout << "\n--- Save Inventory to File ---\n";
                inventory.saveToFile("inventory_data.txt");
                break;
            }
            case 11: {
                std::cout << "\n--- Load Inventory from File ---\n";
                inventory.loadFromFile("inventory_data.txt");
                break;
            }
            case 0: {
                std::cout << "\n Exiting Inventory Management System. Thank you!\n";
                break;
            }
            default: {
                std::cout << " [!] Unknown option (" << choice << "). Please select 0 to 11.\n";
                break;
            }
        }
    }

    return 0;
}
