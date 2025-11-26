#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <map>

std::map<std::string, double> loadConfig(const std::string& filename);
void createDefaultConfig(const std::string& filename);

#endif