#include "../header/DrawTable.h"

DrawTable::DrawTable()
{
}

DrawTable::DrawTable(ofPoint coord, int rowN, int colN, int rowH, int colH):
	coord(coord),
	rowN(rowN),
	colN(colN),
	rowHeight(rowH),
	colWidth(colH)

{
}

void DrawTable::draw()
{
	ofSetColor(0);
	ofSetLineWidth(2);
	for (int i = 0; i <= rowN; i++) {
		ofDrawLine(coord.x, coord.y + i * rowHeight, coord.x + colWidth * colN, coord.y + i * rowHeight);
	}
	for (int i = 0; i <= colN; i++) {
		ofDrawLine(coord.x + i * colWidth, coord.y, coord.x + i * colWidth, coord.y + rowN * rowHeight);
	}
}

void DrawTable::printCol(std::vector<std::string> data, int col, ofTrueTypeFont font)
{
	for (int i = 0; i < data.size(); i++) {
		int y = coord.y + rowHeight * 0.5f + i * rowHeight;
		int x = coord.x + 0.5f * colWidth + col * colWidth;
		utils::drawCenteredString(font, data[i], x, y, 2, 2);
	}
}

void DrawTable::printCol(std::vector<double> data, int precision, int col, ofTrueTypeFont font)
{
	for (int i = 0; i < data.size(); i++) {
		int y = coord.y + rowHeight * 0.5f + i * rowHeight;
		int x = coord.x + 0.5f * colWidth + col * colWidth;
		utils::drawCenteredString(font, ofToString(data[i], 3), x, y, 2, 2);
	}
}