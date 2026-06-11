#include "../header/SaveToFile.h"
#include "ofMain.h"

SaveToFile::SaveToFile()
{
}

SaveToFile::~SaveToFile()
{
	if (file.is_open()) {
		file.flush();
		file.close(); // Tells Windows to instantly release the file lock
	}
}

void SaveToFile::open(std::string filePath) {
	this->filePath = ofToDataPath(filePath);
	this->filePath = filename(this->filePath);

	file.open(this->filePath);
	if (file.is_open()) {
		file << "element" << ";" << "site" << ";" << "treeNum" << ";" << "SigmaConcHigh" << ";" << "SigmaConcLow" << ";" << "SigmaPos" << ";" << "SigmaSlope" << ";";
		file << "CambConc" << ";" << "CambSlope" << ";" << "hwswConc" << ";" << "hwswPos" << ";" << "hwswSkewLeft" << ";" << "hwswSkewRight" << ";" << "ME" << ";" << "MAE" << ";" << "RMSE" << ";" << "\n";
		file.flush();
	} else {
		std::cout << "CRITICAL ERROR: Could not open output file at: " << this->filePath << std::endl;
	}
}

void SaveToFile::writeToFile(const std::vector<std::variant<double, size_t, std::string>>& line)
{
	// SAFETY CHECK: If the file stream is null/closed, abort immediately to prevent 0xC0000005
	if (!file.is_open()) {
		std::cout << "ERROR: Cannot write to file. Stream is not open!" << std::endl;
		return;
	}
	for (const auto& cellVal : line) {
		std::visit([this](const auto& value) {
			file << value << ";";
			}, cellVal);
	}
	file << "\n";
	file.flush();
}

std::string SaveToFile::filename(const std::string& base)
{
	auto now = std::chrono::system_clock::now();
	std::time_t t = std::chrono::system_clock::to_time_t(now);

	std::tm tm{};
#if defined(_WIN32)
	localtime_s(&tm, &t);   // Windows
#else
	localtime_r(&t, &tm);   // macOS / Linux
#endif

	std::ostringstream oss;
	oss << base << "_"
		<< std::put_time(&tm, "%Y-%m-%d_%H-%M-%S")
		<< ".csv";

	return oss.str();
}


