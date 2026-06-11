#include "ofApp.h"
#include <thread>
#include <chrono>

//--------------------------------------------------------------
void ofApp::setup(){
	// Import R parameters from the json file
	if (!pathToInputData.empty()) {
		// Look one folder up from 'data/' because R writes it straight to 'bin/'
		std::string safeJsonPath = ofToDataPath(pathToInputData);

		std::cout << "Attempting to load JSON from: " << safeJsonPath << std::endl;
		ofJson json = ofLoadJson(safeJsonPath);

		// Check if the file was found and parsed successfully before accessing keys
		if (!json.is_null() && json.contains("siteSelect")) {
			// .value(key, default) prevents crashes if a key is missing
			siteSelect = json.value("siteSelect", 1);
			elementSelect = json.value("elementSelect", 1);
			treeSelect = json.value("treeSelect", 1);
			nTreeSite = json.value("nTreeSite", 1);
			std::cout << "JSON loaded successfully! Site: " << siteSelect << std::endl;
			siteSelect--;
			elementSelect--;
		} else {
			std::cout << "WARNING: JSON file was empty or could not be read. Using defaults." << std::endl;
			siteSelect = 0;
			elementSelect = 0;
			treeSelect = 1;
		}
	} else {
		std::cout << "Using defaults." << std::endl;
		siteSelect = 0;
		elementSelect = 0;
		treeSelect = 1;

	}


	// General Colors and fonts
		ofBackground(255);
		mouseLineCol.setHsb(255, 200, 150);
		modelLineCol.setHsb(255, 255, 200);
		modelSavedLineCol.setHsb(195, 180, 200);
		title.load("arial.ttf", 40, true, true);
		tablefont.load("arial.ttf", 25, true, true);
		parfont.load("arial.ttf", 15, true, true);

	// Import empirical dataset
		genTab.importCSV("inputCSV/concentrations.csv");
		siteList = genTab.getStrList("site");
		elementList = genTab.getStrList("element");
		std::cout << "CSV file imported." << std::endl;
		//std::string dummy;
		//std::cin >> dummy;

	// Output file
		parFile.open("output/fitted parameters.csv");
		std::cout << "output file created." << std::endl;

	x_header = "age";
	y_header = "meas";

	// Select  a tree individual
		tab = genTab.subTabStr(siteList[siteSelect], "site");
		tab = tab.subTabStr(elementList[elementSelect], "element");
		tab = tab.subTabStr(treeSelect, "site_num");
		tab.getMinMax("age");
		tab.getMinMax("meas");

	//std::cin >> dummy;
	int winWidth = 1500;
	int winHeight = 1000;
	plotCoord_1 = { 0.05 * winWidth, 0.45 * winWidth, 0.6 * winHeight, 0.1 * winHeight };
	plotCoord_2 = { 0.55 * winWidth, 0.95 * winWidth, 0.6 * winHeight, 0.1 * winHeight };

	modelPar = ModelParameter(std::vector<double>{0.8, 0.5, 10, 2, 0.01, 2, 0.5, 3, 0.5 , 0.5}, 
		std::vector<double>{0.0, 0.0, 1, 0.01, 0, 0.01, 0, -5, 0.01 , 0.01}, 
		std::vector<double>{2, 2, 40, 5, 2, 5, 2, 30, 5, 5},
		{ "SigmaConcHigh", "SigmaConcLow", "SigmaPos", "SigmaSlope", "CambConc", "CambSlope", "hwswConc", "hwswPos", "hwswSkewLeft", "hwswSkewRight" });
	parSelect = 0;

	table = DrawTable(ofPoint(0.05 * winWidth, 0.7 * winHeight), 3, 3, 80, 200);

	//std::cin >> dummy;

	plot_1 = Plot(ofPoint(0, 40), ofPoint(utils::min(tab.getColumn(y_header)), utils::max(tab.getColumn(y_header))), plotCoord_1, 10, 10, 2);
	dataPlot = DataPlot(tab.getColumn(x_header), tab.getColumn(y_header), plot_1, 'o', ofColor::black, 2, 5);
	dataPlot.genPolyLine();
	modelPlot = DataPlot(modelEq, modelPar.val, plot_1, 'l', modelLineCol, 2, 100);
	modelPlot.genPolyLine();
	modelPlot.calculateError(dataPlot.getDataPoints());
	modelSaved = DataPlot(modelEq, modelPar.saved, plot_1, 'l', modelSavedLineCol, 2, 100);
	modelSaved.genPolyLine();
	modelSaved.calculateError(dataPlot.getDataPoints());

	//std::cin >> dummy;

	ofPoint ofPt = utils::ofPointMinMax(modelPlot.ptError, 'y');
	double maxAbsVal = std::max(std::abs(ofPt.x), std::abs(ofPt.y));
	plot_2 = Plot(ofPoint(0, 40), ofPoint(-maxAbsVal, maxAbsVal), plotCoord_2, 10, 10, 2);
	errorPlot = DataPlot(tab.getColumn(x_header), modelEq, modelPar.val, plot_2, 'o', modelLineCol, 2, 100, 5);
	errorPlot.genPolyLine();
	errorPlot.calculateError(dataPlot.getDataPoints());

	errorSaved = DataPlot(tab.getColumn(x_header), modelEq, modelPar.val, plot_2, 'o', modelSavedLineCol, 2, 100, 5);
	errorSaved.genPolyLine();
	errorSaved.calculateError(dataPlot.getDataPoints());
	std::cout << "Setup complete." << std::endl;
	std::this_thread::sleep_for(std::chrono::milliseconds(500));
}

//--------------------------------------------------------------
void ofApp::update(){
	modelPlot.updateParameters(modelPar.val);
	modelPlot.genPolyLine();
	modelPlot.calculateError(dataPlot.getDataPoints());
	modelSaved.updateParameters(modelPar.saved);
	modelSaved.genPolyLine();
	modelSaved.calculateError(dataPlot.getDataPoints());
	errorPlot.updateParameters(modelPar.val);
	errorPlot.genPolyLine();
	errorPlot.calculateError(dataPlot.getDataPoints());
	errorSaved.updateParameters(modelPar.saved);
	errorSaved.genPolyLine();
	errorSaved.calculateError(dataPlot.getDataPoints());
}

//--------------------------------------------------------------
void ofApp::draw(){
	plot_1.Draw();
	plot_2.Draw();
	dataPlot.Draw();
	if (displayModelPlot) modelPlot.Draw();
	modelSaved.Draw();
	if (displayModelPlot) errorPlot.DrawError();
	errorSaved.DrawError();

	table.draw();
	table.printCol(std::vector<std::string>{"ME", "MAE", "RMSE"}, 0, tablefont);
	table.printCol(std::vector<double>{modelPlot.ME, modelPlot.MAE, modelPlot.RMSE}, 3, 1, tablefont);
	table.printCol(std::vector<double>{modelSaved.ME, modelSaved.MAE, modelSaved.RMSE}, 3, 2, tablefont);

	// draw mouse position indicating lines
	ofSetColor(mouseLineCol);
	ofSetLineWidth(1);
	if ((mouseX > plot_1.coord[0]) && (mouseX < plot_1.coord[1]) && (mouseY > plot_1.coord[3]) && (mouseY < plot_1.coord[2])) {
		ofDrawLine(plot_1.coord[0], mouseY, plot_1.coord[1], mouseY);
		ofDrawLine(mouseX, plot_1.coord[2], mouseX, plot_1.coord[3]);
	}
	std::string parString = modelPar.names[parSelect] + " = " + ofToString(modelPlot.par[parSelect], 2);
	utils::drawCenteredString(parfont, parString,
		plot_1.coord[1] - 0.02 * (plot_1.coord[1] - plot_1.coord[0]), 
		plot_1.coord[3] + 0.02 * (plot_1.coord[2] - plot_1.coord[3]),
		3, 1);
	
	ofSetColor(0);
	std::string titleStr = siteList[siteSelect] + " - " + elementList[elementSelect] + " - " + ofToString(treeSelect, 0);
	utils::drawCenteredString(title, titleStr , ofGetWidth() * 0.5, 0.05 * ofGetHeight(), 2, 2);

}





//--------------------------------------------------------------
void ofApp::keyPressed(int key) {
	if (key == 'Q') {
		ofExit();
	}
	else if (key == 'f') ofToggleFullscreen();
	else if (key == ' ') displayModelPlot = !displayModelPlot;
	else if (key == OF_KEY_LEFT_CONTROL) {
		CtrlLeftKeyDown = true;
		activeKey = key;
	}
	else if (key == OF_KEY_RIGHT_CONTROL) {
		CtrlRightKeyDown = true;
		activeKey = key;
	}

}

//--------------------------------------------------------------
void ofApp::keyReleased(int key){
	if (key == OF_KEY_LEFT_CONTROL) {
		CtrlLeftKeyDown = false;
	} else if (key == OF_KEY_RIGHT_CONTROL) {
		CtrlRightKeyDown = false;
	}
}

//--------------------------------------------------------------
void ofApp::mouseMoved(int x, int y ){
	// Case the mouse is within the Plot_1 area
	if (x > plot_1.coord[0] && x < plot_1.coord[1] && y > plot_1.coord[3] && y < plot_1.coord[2]) {
		// update the currently selected parameter
		double xIndex = ofMap(x, plot_1.coord[0], plot_1.coord[1], 0, 100);
		double yIndex = ofMap(y, plot_1.coord[2], plot_1.coord[3], 0, 100);
		modelPar.update(parSelect, xIndex, yIndex, plot_1);
	}
}

//--------------------------------------------------------------
void ofApp::mouseDragged(int x, int y, int button){

}

void ofApp::mouseScrolled(int x, int y, float scrollX, float scrollY) 
{
	if (x > plot_1.coord[0] && x < plot_1.coord[1] && y > plot_1.coord[3] && y < plot_1.coord[2]) {
		if (CtrlLeftKeyDown) {
			double maxVal;
			if (scrollY > 0) {
				maxVal = plot_1.yAxis.max + plot_1.yAxis.tickSpacing * scrollY;
			} else {
				maxVal = plot_1.yAxis.max + plot_1.yAxis.tickSpacing * 4 * scrollY;
			}

			std::array<double, 4> plotCoord_1 = { 0.05 * ofGetWidth(), 0.45 * ofGetWidth(), 0.6 * ofGetHeight(), 0.1 * ofGetHeight() };
			plot_1 = Plot(ofPoint(0, 40), ofPoint(utils::min(tab.getColumn(y_header)), maxVal), plotCoord_1, 10, 10, 2);
			dataPlot = DataPlot(tab.getColumn(x_header), tab.getColumn(y_header), plot_1, 'o', ofColor::black, 2, 5);
			dataPlot.genPolyLine();

			modelPlot = DataPlot(modelEq, modelPar.val, plot_1, 'l', modelLineCol, 2, 100);
			modelPlot.genPolyLine();
			modelPlot.calculateError(dataPlot.getDataPoints());

			modelSaved = DataPlot(modelEq, modelPar.val, plot_1, 'l', modelSavedLineCol, 2, 100);
			modelSaved.genPolyLine();
			modelSaved.calculateError(dataPlot.getDataPoints());

		}
	}
}

//--------------------------------------------------------------
void ofApp::mousePressed(int x, int y, int button){
	if (x > plot_1.coord[0] && x < plot_1.coord[1] && y > plot_1.coord[3] && y < plot_1.coord[2]) {
		switch (button) {
		case 0: // the left button is pressed: save current parameters and increment the parSelect value
			modelPar.saved[parSelect] = modelPar.val[parSelect];
			if (parSelect == 6) modelPar.saved[parSelect+1] = modelPar.val[parSelect+1];
			utils::increment(parSelect, 0, 9, std::vector<size_t>{7});
			break;
		case 2: // the right button is pressed: skip saving current parameters and increment the parSelect value
			modelPar.val[parSelect] = modelPar.saved[parSelect];
			if (parSelect == 6) modelPar.val[parSelect + 1] = modelPar.saved[parSelect + 1];
			utils::increment(parSelect, 0, 9, std::vector<size_t>{7});
			break;
		}
	}

	if (CtrlLeftKeyDown && activeKey == OF_KEY_LEFT_CONTROL) nextSample(true);
	else if (CtrlRightKeyDown && activeKey == OF_KEY_RIGHT_CONTROL) nextSample(false);
}

//--------------------------------------------------------------
void ofApp::mouseReleased(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mouseEntered(int x, int y){

}

//--------------------------------------------------------------
void ofApp::mouseExited(int x, int y){

}

//--------------------------------------------------------------
void ofApp::windowResized(int w, int h){
	std::array<double, 4> plotCoord_1 = { 0.05 * ofGetWidth(), 0.45 * ofGetWidth(), 0.6 * ofGetHeight(), 0.1 * ofGetHeight() };
	std::array<double, 4> plotCoord_2 = { 0.55 * ofGetWidth(), 0.95 * ofGetWidth(), 0.6 * ofGetHeight(), 0.1 * ofGetHeight() };

	table = DrawTable(ofPoint(0.05 * ofGetWidth(), 0.7 * ofGetHeight()), 3, 3, 80, 200);

	plot_1 = Plot(ofPoint(0, 40), ofPoint(utils::min(tab.getColumn(y_header)), utils::max(tab.getColumn(y_header))), plotCoord_1, 10, 10, 2);
	dataPlot = DataPlot(tab.getColumn(x_header), tab.getColumn(y_header), plot_1, 'o', ofColor::black, 2, 5);
	dataPlot.genPolyLine();

	modelPlot = DataPlot(modelEq, modelPar.val, plot_1, 'l', modelLineCol, 2, 100);
	modelPlot.genPolyLine();
	modelPlot.calculateError(dataPlot.getDataPoints());

	modelSaved = DataPlot(modelEq, modelPar.saved, plot_1, 'l', modelSavedLineCol, 2, 100);
	modelSaved.genPolyLine();
	modelSaved.calculateError(dataPlot.getDataPoints());



	ofPoint ofPt = utils::ofPointMinMax(modelPlot.ptError, 'y');
	double maxAbsVal = std::max(std::abs(ofPt.x), std::abs(ofPt.y));
	plot_2 = Plot(ofPoint(0, 40), ofPoint(-maxAbsVal, maxAbsVal), plotCoord_2, 10, 10, 2);
	errorPlot = DataPlot(tab.getColumn(x_header), modelEq, modelPar.val, plot_2, 'o', modelLineCol, 2, 100, 5);
	errorPlot.genPolyLine();
	errorPlot.calculateError(dataPlot.getDataPoints());

	errorSaved = DataPlot(tab.getColumn(x_header), modelEq, modelPar.val, plot_2, 'o', modelSavedLineCol, 2, 100, 5);
	errorSaved.genPolyLine();
	errorSaved.calculateError(dataPlot.getDataPoints());
}

//--------------------------------------------------------------
void ofApp::gotMessage(ofMessage msg){

}


//--------------------------------------------------------------
void ofApp::dragEvent(ofDragInfo dragInfo){ 

}

void ofApp::nextSample(bool save)
{
	std::cout << "nextSample" << std::endl;
	if (save) {
		std::vector<std::variant<double, size_t, std::string> > outLine;
		outLine.reserve(16);
		outLine.push_back(elementList[elementSelect]);
		outLine.push_back(siteList[siteSelect]);
		outLine.push_back(treeSelect);
		for (double par : modelSaved.par) { outLine.push_back(par); }
		outLine.push_back(modelSaved.ME);
		outLine.push_back(modelSaved.MAE);
		outLine.push_back(modelSaved.RMSE);
		parFile.writeToFile(outLine);
	}

	if (utils::incrementRetBool(treeSelect, 1, nTreeSite)) {
		if (utils::incrementRetBool(siteSelect, 0, siteList.size() - 1)) {
			utils::increment(elementSelect, 0, elementList.size() - 1);
		}
	}
	initializeSample();
}

void ofApp::initializeSample()
{
	
	// Select  a tree individual
	tab = genTab.subTabStr(siteList[siteSelect], "site");
	tab = tab.subTabStr(elementList[elementSelect], "element");
	tab = tab.subTabStr(treeSelect, "site_num");
	tab.getMinMax("age");
	tab.getMinMax("meas");

	modelPar = ModelParameter(std::vector<double>{0.8, 0.5, 10, 2, 0.01, 2, 0.5, 3, 0.5, 0.5},
		std::vector<double>{0.0, 0.0, 1, 0.01, 0, 0.01, 0, -5, 0.01, 0.01},
		std::vector<double>{2, 2, 40, 5, 2, 5, 2, 30, 5, 5},
		{ "SigmaConcHigh", "SigmaConcLow", "SigmaPos", "SigmaSlope", "CambConc", "CambSlope", "hwswConc", "hwswPos", "hwswSkewLeft", "hwswSkewRight" });

	initializePar(tab.getColumn(y_header));
	parSelect = 0;

	std::array<double, 4> plotCoord_1 = { 0.05 * ofGetWidth(), 0.45 * ofGetWidth(), 0.6 * ofGetHeight(), 0.1 * ofGetHeight() };
	std::array<double, 4> plotCoord_2 = { 0.55 * ofGetWidth(), 0.95 * ofGetWidth(), 0.6 * ofGetHeight(), 0.1 * ofGetHeight() };

	table = DrawTable(ofPoint(0.05 * ofGetWidth(), 0.7 * ofGetHeight()), 3, 3, 80, 200);


	plot_1 = Plot(ofPoint(0, 40), ofPoint(utils::min(tab.getColumn(y_header)), utils::max(tab.getColumn(y_header))), plotCoord_1, 10, 10, 2);
	dataPlot = DataPlot(tab.getColumn(x_header), tab.getColumn(y_header), plot_1, 'o', ofColor::black, 2, 5);
	dataPlot.genPolyLine();
	
	modelPlot = DataPlot(modelEq, modelPar.val, plot_1, 'l', modelLineCol, 2, 100);
	modelPlot.genPolyLine();
	modelPlot.calculateError(dataPlot.getDataPoints());
	
	modelSaved = DataPlot(modelEq, modelPar.val, plot_1, 'l', modelSavedLineCol, 2, 100);
	modelSaved.genPolyLine();
	modelSaved.calculateError(dataPlot.getDataPoints());


	ofPoint ofPt = utils::ofPointMinMax(modelPlot.ptError, 'y');
	double maxAbsVal = std::max(std::abs(ofPt.x), std::abs(ofPt.y));
	plot_2 = Plot(ofPoint(0, 40), ofPoint(-maxAbsVal, maxAbsVal), plotCoord_2, 10, 10, 2);
	
	errorPlot = DataPlot(tab.getColumn(x_header), modelEq, modelPar.val, plot_2, 'o', modelLineCol, 2, 100, 5);
	errorPlot.genPolyLine();
	errorPlot.calculateError(dataPlot.getDataPoints());

	errorSaved = DataPlot(tab.getColumn(x_header), modelEq, modelPar.val, plot_2, 'o', modelSavedLineCol, 2, 100, 5);
	errorSaved.genPolyLine();
	errorSaved.calculateError(dataPlot.getDataPoints());
	
}

void ofApp::initializePar(std::vector<double> measData)
{
	modelPar.val[0] = utils::mean(utils::vectRange(measData, 0, 10));
	modelPar.val[1] = utils::mean(utils::vectRange(measData, 0.6 * measData.size(), measData.size()-1));
	modelPar.val[2] = 15;
	modelPar.val[3] = 2;
	modelPar.val[4] = utils::mean(utils::vectRange(measData, 0, 2));
	modelPar.val[5] = 2;
	modelPar.val[6] = 0.1 * modelPar.val[0];
	modelPar.val[7] = 1;
	modelPar.val[8] = 0.5;
	modelPar.val[9] = 0.5;

	for (int i = 0; i < modelPar.val.size(); i++) { modelPar.saved[i] = modelPar.val[i];}
	
}

