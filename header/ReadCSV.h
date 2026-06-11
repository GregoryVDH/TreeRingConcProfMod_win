#ifndef READCSV_H
#define READCSV_H

/*
Title: ReadCSV
date: 19/02/2026
author: Gregory van der Heijden
objective: read a csv file and parse the data into vectors
description: 
	1 - reads in the headers from the first line of the csv file
	2 - reads in all the data from the csv file (skipping first line) in a string format
	3 - converts the imported straing data table to columns
*/

#include <vector>
#include <string>
#include <fstream>
#include <iostream>
#include <sstream>

class Column 
{
	public:
		std::string header;
		std::vector<double> num;
		std::vector<std::string> str;
		bool isNum;
		double min, max;
		private:
	};
	
	class ReadCSV 
	{
		public:
		ReadCSV(); // constructor
		void importCSV(std::string filePath);
		// Get single cell values from csv data table
		double getNum(int row, int col);
		double getNum(int row, std::string header);
		void getMinMax(std::string header);
		// Get multiple cell values from csv table
		ReadCSV subTabStr(std::string match, std::string matchHeader);
		ReadCSV subTabStr(double match, std::string matchHeader);

		std::vector<std::string> getStrList(std::string header);

		std::vector<double> getColumn(std::string header);
		
		std::vector<std::string> headers;
		std::vector< std::vector<std::string> > sTab; // 2D-vector containing all the data in string format
		std::vector<Column> columns;
		int nCol;
		int nRow;

	private:
		std::string _filePath; // contains file path/address to the input csv file
		std::ifstream _file;
		
		void openFile();
		void getCSVsize();
		void readHeader();
		void readStrData();
		void convertToColumns();
		bool is_number(const std::string& s);
		void print(std::string out);
		void print(double out);
		int findHeader(std::string h);
};

#endif