#include "../header/ReadCSV.h"
#include "ofMain.h"

ReadCSV::ReadCSV(){}

void ReadCSV::importCSV(std::string filePath)
{
	this->_filePath = ofToDataPath(filePath);
	this->getCSVsize();
	this->readHeader();
	this->readStrData();
	this->convertToColumns();
}

void ReadCSV::openFile()
{
	this->_file = std::ifstream(this->_filePath);
	if (this->_file) {
		std::cout << "File Open OK" << '\n';
	} else {
		std::cout << "File Open ERROR" << '\n';
	}

}

void ReadCSV::getCSVsize()
{
	this->openFile();
	std::string iString;
	std::getline(this->_file, iString);
	this->nCol = 0;
	int pos;
	do {
		this->nCol++;
		iString.erase(0, iString.find(';') + 1);
	} while (iString.find(';') != -1);
	if (iString != "") {
		this->nCol++;
	}
	this->headers.reserve(this->nCol);
	this->columns.reserve(this->nCol);

	std::getline(this->_file, iString);
	this->nRow = 0;
	do {
		this->nRow++;		
		//std::getline(this->_file, iString);
	} while (std::getline(this->_file, iString));
	this->sTab.reserve(this->nRow);
	this->_file.close();
}

void ReadCSV::readHeader()
// Read the first line of the file to extract the column headers
{
	this->openFile();
	std::string iString;
	std::getline(this->_file, iString);
	if (!iString.empty() && iString.back() == '\r') {
		iString.pop_back();
	}
	do {
		this->headers.push_back(iString.substr(0, iString.find(';'))); 
		iString.erase(0, iString.find(';') + 1);
		// std::cout << headers[headers.size() - 1] << std::endl;
	} while (iString.find(';') != -1);
	if (iString != "") {
		this->headers.push_back(iString);
	}
	this->_file.close();
}

void ReadCSV::readStrData() 
// read the all data from the file as strings
{
	this->openFile();
	std::string iString;
	std::getline(this->_file, iString); // skip the first line of the file => Headers

	std::vector<std::string> row;
	row.reserve(this->nCol);
	std::getline(this->_file, iString);
	if (!iString.empty() && iString.back() == '\r') {
		iString.pop_back();
	}
	do {
		do {
			row.push_back(iString.substr(0, iString.find(';'))); 
			iString.erase(0, iString.find(';') + 1);
		} while (iString.find(';') != -1);
		if (iString != "") {
			row.push_back(iString);
		}
		this->sTab.push_back(row);
		row.clear();
		
		std::getline(this->_file, iString);
		if (!iString.empty() && iString.back() == '\r') {
			iString.pop_back();
		}
	} while (iString != "");
	
	this->_file.close();
}

void ReadCSV::convertToColumns()
{
	Column newCol;
	for (int col = 0; col < this->headers.size(); col++) {
		newCol.header = this->headers[col];
		if (this->is_number(this->sTab[0][col]) ) {
			newCol.isNum = true;
			for (int row = 0; row < this->sTab.size(); row++){
				double numerical;
				std::istringstream ss( this->sTab[row][col] ) ;
				ss >> numerical;
				// this->print(numerical);
				newCol.num.push_back(numerical);
			}
		} else {
			newCol.isNum = false;
			for (int row = 0; row < this->sTab.size(); row++){
				newCol.str.push_back(this->sTab[row][col]);
			}
		}
		this->columns.push_back(newCol);
		newCol.num.clear();
		newCol.str.clear();
	}
	

}

double ReadCSV::getNum(int row, int col)
{
	if (col < 0 | col > (this->nCol - 1)) {
		return -1e9;
	} 
	if ( row < 0 | row > this->nRow) {
		return -1e9;
	} 

	if (this->columns[col].isNum) {
		return this->columns[col].num[row]; 
	} else {
		return -1e9;
	}
}

double ReadCSV::getNum(int row, std::string header)
{
	if ( row < 0 | row > this->nRow) {
		return -1e9;
	}
	int col = -1;
	for (int i = 0; i < this->nCol; i++) {
		if (this->headers[i] == header) {
			col = i;
			break;
		}
	} 
	if (col >= 0 & this->columns[col].isNum) {
		return this->columns[col].num[row]; 
	} else {
		return -1e9;
	}
}

ReadCSV ReadCSV::subTabStr(std::string match, std::string matchHeader)
{
	ReadCSV subCSV;
	int matchCol = this->findHeader(matchHeader);
	int sub_i = 0;
	if (matchCol >= 0) {
		// Count the number of lines to extract to subCSV
		int nLines = 0;
		for (int r = 0; r < this->nRow; r++) {
			if (this->columns[matchCol].str[r] == match) {
				nLines++;
			}
		}
		// Define the sizes of the vectors in subCSV
		subCSV.columns.resize(this->nCol);
		for (int col = 0; col < subCSV.nCol; col++) {
			if (this->columns[col].isNum) {
				subCSV.columns[col].num.reserve(nLines);
			}
			else {
				subCSV.columns[col].str.reserve(nLines);
			}
		}
		// Run through the data and copy the lines to subCSV
		for (int r = 0; r < this->nRow; r++) {
			if (this->columns[matchCol].str[r] == match) {
				for (int col = 0; col < this->nCol; col ++) {
					if (this->columns[col].isNum) {
						subCSV.columns[col].header = this->columns[col].header;
						subCSV.columns[col].isNum = this->columns[col].isNum;
						subCSV.columns[col].num.push_back(this->columns[col].num[r]);
					} else {
						subCSV.columns[col].header = this->columns[col].header;
						subCSV.columns[col].isNum = this->columns[col].isNum;
						subCSV.columns[col].str.push_back(this->columns[col].str[r]);
					}
				}
			}
		}
		// Copy general parameters to subCSV
		subCSV.nCol = this->nCol;
		subCSV.nRow = nLines;
		subCSV.headers = this->headers;
	}
	return subCSV;
}

ReadCSV ReadCSV::subTabStr(double match, std::string matchHeader)
{
	ReadCSV subCSV;
	int matchCol = this->findHeader(matchHeader);
	if (matchCol >= 0) {
		// Count the number of lines to extract to subCSV
		int nLines = 0;
		for (int r = 0; r < this->nRow; r++) {
			if (this->columns[matchCol].num[r] == match) {
				nLines++;
			}
		}
		// Define the sizes of the vectors in subCSV
		subCSV.columns.resize(this->nCol);
		for (int col = 0; col < subCSV.nCol; col++) {
			if (this->columns[col].isNum) {
				subCSV.columns[col].num.reserve(nLines);
			}
			else {
				subCSV.columns[col].str.reserve(nLines);
			}
		}
		// Run through the data and copy the lines to subCSV
		for (int r = 0; r < this->nRow; r++) {
			if (this->columns[matchCol].num[r] == match) {
				for (int col = 0; col < this->nCol; col ++) {
					if (this->columns[col].isNum) {
						subCSV.columns[col].header = this->columns[col].header;
						subCSV.columns[col].isNum = this->columns[col].isNum;
						subCSV.columns[col].num.push_back(this->columns[col].num[r]);
					} else {
						subCSV.columns[col].header = this->columns[col].header;
						subCSV.columns[col].isNum = this->columns[col].isNum;
						subCSV.columns[col].str.push_back(this->columns[col].str[r]);
					}
				}
			}
		}
		// Copy general parameters to subCSV
		subCSV.nCol = this->nCol;
		if (subCSV.columns[0].isNum) {
			subCSV.nRow = subCSV.columns[0].num.size();
		}
		else {
			subCSV.nRow = subCSV.columns[0].str.size();
		}
		subCSV.headers = this->headers;
	}
	return subCSV;
}

std::vector<std::string> ReadCSV::getStrList(std::string header)
{
	std::vector<std::string> vect;
	int col = findHeader(header);
	if (col < 0) {
		return vect;
	}
	std::string strCell = "";
	for (int r = 0; r < nRow; r++) {
		if (strCell != columns[col].str[r]) {
			bool isAbsent = true;
			for (int i = 0; i < vect.size(); i++) {
				isAbsent *= vect[i] != columns[col].str[r];
			}
			if (isAbsent) vect.push_back(columns[col].str[r]);

			strCell = columns[col].str[r];
		}
	}
	return vect;
}

std::vector<double> ReadCSV::getColumn(std::string header)
{
	int col = findHeader(header);
	if (col >= 0) {
		return this->columns[col].num;
	} else {
		std::vector<double> vect;
		return vect;
	}
}

bool ReadCSV::is_number(const std::string& s)
{
	// std::string::const_iterator it = s.begin();
	// while (it != s.end() && std::isdigit(*it)) ++it;
	// return !s.empty() && it == s.end();
	bool numerical = true;
	for (int i = 0; i < s.size(); i++) {
		char letter = s[i];
		if ((int)letter == 32 & i == 0) {
			numerical *= true;
		} else if ((int)letter == 32 & i == s.size() - 1) {
			numerical *= true;
		} else {
			numerical *= (((int)letter > 47 & (int)letter < 58) | (letter == '.'));
		}
	}
	return numerical;
}

void ReadCSV::print(std::string out)
{
	std::cout << out << std::endl;
}

void ReadCSV::print(double out)
{
	std::cout << out << std::endl;
}

int ReadCSV::findHeader(std::string h)
{
	int col = -1;
	for (int i = 0; i < this->nCol; i++) {
		if (this->headers[i] == h) {
			col = i;
			break;
		}
	}
	return col;
}

void ReadCSV::getMinMax(std::string header)
{
	int col = this->findHeader(header);

	this->columns[col].min = 1E9;
	this->columns[col].max = - 1E9;
	for (int i = 0; i < this->nRow;  i++) {
		if (this->columns[col].num[i] < this->columns[col].min) {
			this->columns[col].min = this->columns[col].num[i];
		}
		if (this->columns[col].num[i] > this->columns[col].max) {
			this->columns[col].max = this->columns[col].num[i];
		}
	}
}
