#pragma once

#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

#include <fstream>
#include <variant>
#include <vector>
#include <string>

class SaveToFile
{
public:
	SaveToFile();
	~SaveToFile();
	void open(std::string filePath);
	void writeToFile(const std::vector<std::variant<double, size_t, std::string>>& line);
private:
	std::ofstream file;
	std::string filePath;
    std::string filename(const std::string& base);
};
