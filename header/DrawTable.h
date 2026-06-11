#pragma once

#include "ofMain.h"
#include "utils.h"
#include <string>
#include <vector>

class DrawTable
{
public:
	DrawTable();
	DrawTable(ofPoint coord, int rowN, int colN, int rowH, int colH);
	void draw();
	void printCol(std::vector<std::string> data, int col, ofTrueTypeFont font);
	void printCol(std::vector<double> data, int precision, int col, ofTrueTypeFont font);

private:
	ofPoint coord;
	int rowN;
	int colN;
	int rowHeight;
	int colWidth;
};

