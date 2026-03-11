#include "Pdata.h"
#include <iostream>

/*int main() {
    ProcessingData pdata;
    std::map<std::string, std::vector<std::vector<int>>> S;
    std::vector<std::string> sort_item;

    int seq_count = pdata.datap("demo.txt", S, sort_item);

    std::cout << "Loaded " << seq_count << " sequences.\n";

    // 印 sort_item
    std::cout << "Items (sorted): ";
    for (const auto& item : sort_item) {
        std::cout << item << " ";
    }
    std::cout << "\n\n";

    // 印 map 內容
    for (const auto& pair : S) {
        const std::string& sid = pair.first;
        const std::vector<std::vector<int>>& transactions = pair.second;

        std::cout << "SID: " << sid << "\n";

        for (size_t i = 0; i < transactions.size(); ++i) {
            std::cout << "  Transaction " << i << ": ";
            for (int item : transactions[i]) {
                std::cout << item << " ";
            }
            std::cout << "\n";
        }
        std::cout << "\n";
    }

    return 0;
}*/
