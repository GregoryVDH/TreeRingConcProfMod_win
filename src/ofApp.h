#pragma once

#include "ofMain.h"
#include "../header/ReadCSV.h"
#include "../header/DataPlot.h"
#include "../header/plot.h"
#include "../header/ModelParameter.h"
#include "../header/utils.h"
#include "../header/DrawTable.h"
#include "../header/SaveToFile.h"
#include <vector>
#include <fstream>
#include <cmath>
#include <string>
#include <array>
#include <iostream>
#include <variant>

class ofApp : public ofBaseApp{

	public:
		void setup();
		void update();
		void draw();

		void keyPressed(int key);
		void keyReleased(int key);
		void mouseMoved(int x, int y );
		void mouseDragged(int x, int y, int button);
		void mousePressed(int x, int y, int button);
		void mouseReleased(int x, int y, int button);
		void mouseScrolled(int x, int y, float scrollX, float scrollY);
		void mouseEntered(int x, int y);
		void mouseExited(int x, int y);
		void windowResized(int w, int h);
		void dragEvent(ofDragInfo dragInfo);
		void gotMessage(ofMessage msg);

		void nextSample(bool save);
		void initializeSample();
		void initializePar(std::vector<double> measData);

		std::string pathToInputData;
		
		std::vector<double> data;
		std::vector<std::string> siteList;
		std::vector<std::string> elementList;
		std::string x_header;
		std::string y_header;
		
		DataPlot dataPlot;
		DataPlot modelPlot;
		DataPlot modelSaved;
		DataPlot errorPlot;
		DataPlot errorSaved;
		bool displayModelPlot = true;

		ModelParameter modelPar;
		
		// iterators
		size_t parSelect = 0;
		size_t siteSelect = 0;
		size_t elementSelect = 0;
		size_t treeSelect = 1;
		size_t nTreeSite = 10;

		ReadCSV genTab;
		ReadCSV tab;

		Plot plot_1;
		Plot plot_2;
		std::array<double, 4> plotCoord_1;
		std::array<double, 4> plotCoord_2;
		DrawTable table;
		
		ofTrueTypeFont title;
		ofTrueTypeFont tablefont;
		ofTrueTypeFont parfont;
		
		ofColor mouseLineCol;
		ofColor modelLineCol;
		ofColor modelSavedLineCol;
		ofColor black;

		bool CtrlLeftKeyDown = false;
		bool CtrlRightKeyDown = false;
		int activeKey = 0;

		SaveToFile parFile;
};
