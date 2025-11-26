#include "Utils.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <iomanip>

std::map<std::string, double> loadConfig(const std::string &filename) {
    std::map<std::string, double> config;
    std::ifstream file(filename);
    
    if(!file.is_open()) {
        std::cerr << "Config file not found: " << filename << " - Creating default config." << std::endl;
        createDefaultConfig(filename);
        return loadConfig(filename);
    }

    std::string line;
    while(std::getline(file, line)) {
        if(line.empty() || line[0] == '#') continue;
        std::stringstream ss(line);
        std::string key;
        double value;
        if(std::getline(ss, key, '=') && ss >> value) {
            config[key] = value;
        }
    }
    
    std::cout << "Loaded " << config.size() << " configuration parameters from " << filename << std::endl;
    return config;
}

void createDefaultConfig(const std::string &filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Cannot create config file: " << filename << std::endl;
        return;
    }
    
    file << "# Loan Calculator Configuration File" << std::endl;
    file << "# Generated automatically" << std::endl;
    file << std::endl;
    file << "DEFAULT_AMOUNT=100000" << std::endl;
    file << "DEFAULT_INTEREST=7.5" << std::endl;
    file << "DEFAULT_PERIOD=60" << std::endl;
    
    std::cout << "Created default configuration file: " << filename << std::endl;
}