//
// Created by Shlok Jain on 09/06/25.
//

#include <fstream>
#include <iostream>
#include <string>

std::string get_api_key() {
    std::ifstream file("/Users/shlokjain/CLionProjects/takshi/.env");
    if (!file.is_open()) {
        std::cerr << "Error: Could not open .env file!" << std::endl;
        return "";
    }

    std::string line;
    while (std::getline(file, line)) {
        // Trim whitespace if needed (not required in this simple example)
        if (line.rfind("BINANCE_API_KEY=", 0) == 0) { // starts with BINANCE_API_KEY=
            // Get everything after "BINANCE_API_KEY="
            return line.substr(std::string("BINANCE_API_KEY=").length());
        }
    }

    std::cerr << "Error: BINANCE_API_KEY not found in .env file!" << std::endl;
    return "";
}