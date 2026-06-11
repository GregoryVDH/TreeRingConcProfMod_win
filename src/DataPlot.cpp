#include "../header/DataPlot.h"

double modelEq(double age, const std::vector<double>& par)
{
	if (age <= par[2] - par[7]) {
		return (par[0] - par[1]) * (1 - 1 / (1 + exp(-par[3] * (age - par[2])))) + par[1] +
			par[4] * exp(-par[5] * age) +
			par[6] * exp(-0.5 * std::pow(age - (par[2] - par[7]), 2) / std::pow(par[8], 2));
	}
	else {
		return (par[0] - par[1]) * (1 - 1 / (1 + exp(-par[3] * (age - par[2])))) + par[1] +
			par[4] * exp(-par[5] * age) +
			par[6] * exp(-0.5 * std::pow(age - (par[2] - par[7]), 2) / std::pow(par[9], 2));
	}
}

DataPlot::DataPlot() {

}

// Constructor for the case when x and y are supplied
DataPlot::DataPlot(	const std::vector<double>& x, 
					const std::vector<double>& y, 
					Plot plotArea,
					char plotType, 
					ofColor col, 
					int lineWidth,
					int pointSize) :
	x(x),
	y(y),
	plotArea(plotArea),
	plotType(plotType),
	col(col),
	lineWidth(lineWidth),
	pointSize(pointSize)
{
	pt.reserve(x.size());
	for (int i = 0; i < x.size(); i++) {
		pt.push_back(ofPoint(x[i], y[i]));
	}
	modelData = false;
	modelPtData = false;
}

// Constructor for the case when y values are not supplied and y values are calculated from a model equation
DataPlot::DataPlot(	Func ModelEquation,
					std::span<const double> parIn,
					Plot plotArea,
					char plotType,
					ofColor col,
					int lineWidth,
					int res,
					int pointSize) :
	equation(ModelEquation),
	par(parIn.begin(), parIn.end()),
	plotArea(plotArea),
	plotType(plotType),
	col(col),
	lineWidth(lineWidth),
	pointSize(pointSize),
	res(res)
{
	
	modelData = true;
	modelPtData = false;
}

DataPlot::DataPlot(const std::vector<double>& x, 
					Func ModelEquation, 
					std::span<const double> parIn, 
					Plot plotArea, 
					char plotType, ofColor col, 
					int lineWidth, 
					int res, 
					int pointSize) :
	x(x), 
	equation(ModelEquation),
	par(parIn.begin(), parIn.end()),
	plotArea(plotArea),
	plotType(plotType),
	col(col),
	lineWidth(lineWidth),
	pointSize(pointSize),
	res(res)

{
	modelData = false;
	modelPtData = true;
}

void DataPlot::genPolyLine()
{	
	if (updatedPar) {
		if (modelData) 
		{ // Model the y data for a sequence of x-points spanning over an interval 
			ptCoord.clear();
			pt.clear();
			this->pt.reserve(res);
			ptCoord.reserve(res);
		
			double xStep = (plotArea.xlim.max - plotArea.xlim.min) / res;
			for (int i = 0; i < res; i++) {
				double xVal = plotArea.xlim.min + i * xStep;
				double yVal = equation(xVal, par);
				pt.push_back(ofPoint(xVal, yVal));
				ptCoord.push_back(ofPoint(ofMap(pt[i].x, plotArea.xAxis.min, plotArea.xAxis.max, plotArea.coord[0], plotArea.coord[1]),
					ofMap(pt[i].y, plotArea.yAxis.min, plotArea.yAxis.max, plotArea.coord[2], plotArea.coord[3])));
			}
		}
		else if (modelPtData) {
			// model the y data for the descreet values of x
			ptCoord.clear();
			pt.clear();
			this->pt.reserve(x.size());
			ptCoord.reserve(x.size());
			for (int i = 0; i < x.size(); i++) {
				double yVal = equation(x[i], par);
				pt.push_back(ofPoint(x[i], yVal));
				ptCoord.push_back(ofPoint(ofMap(pt[i].x, plotArea.xAxis.min, plotArea.xAxis.max, plotArea.coord[0], plotArea.coord[1]),
					ofMap(pt[i].y, plotArea.yAxis.min, plotArea.yAxis.max, plotArea.coord[2], plotArea.coord[3])));
			}
		}
		else 
		{ // use input y data 
			ptCoord.reserve(pt.size());
			getMinMax();
			for (int i = 0; i < pt.size(); i++) {
				ptCoord.push_back(ofPoint(ofMap(pt[i].x, plotArea.xAxis.min, plotArea.xAxis.max, plotArea.coord[0], plotArea.coord[1]),
					ofMap(pt[i].y, plotArea.yAxis.min, plotArea.yAxis.max, plotArea.coord[2], plotArea.coord[3])));
			}
		}
	}
}

void DataPlot::updateParameters(std::vector<double> newPar)
{
	updatedPar = true;
	for (int i = 0; i < par.size(); i++) {
		updatedPar *= (newPar[i] == par[i]);
		par[i] = newPar[i];
	}
	updatedPar = !updatedPar;
}

void DataPlot::calculateError(std::vector<ofPoint> measData)
{
	if (updatedPar) {
		std::vector<double> predVal;
		ptError.clear();
		ptError.reserve(measData.size());
		predVal.reserve(measData.size());

		ME = 0;
		MAE = 0;
		RMSE = 0;

		for (int i = 0; i < measData.size(); i++) {
			predVal.push_back(equation(measData[i].x, par));
			ptError.push_back(ofPoint(measData[i].x, predVal[i] - measData[i].y));
			ME += predVal[i] - measData[i].y;
			MAE += std::abs(predVal[i] - measData[i].y);
			RMSE += std::pow(predVal[i] - measData[i].y, 2);
		}
		ME = ME / measData.size();
		MAE = MAE / measData.size();
		RMSE = std::pow(RMSE / measData.size(), 0.5);
	}
}



std::vector<ofPoint> DataPlot::getDataPoints()
{
	return pt;
}

void DataPlot::getMinMax()
{
	this->min = ofPoint(1e9, 1e9);
	this->max = ofPoint(-1e9, -1e9);
	for (int i = 0; i < this->pt.size(); i++) {
		if (min.x > pt[i].x) { min.x = pt[i].x; }
		if (min.y > pt[i].y) { min.y = pt[i].y; }
		if (max.x < pt[i].x) { max.x = pt[i].x; }
		if (max.y < pt[i].y) { max.x = pt[i].y; }
	}
}



void DataPlot::Draw()
{
	double ylimH = plotArea.coord[3];
	double ylimL = plotArea.coord[2];
	if (plotType == 'o' || plotType == 'l') {
		ofSetLineWidth(lineWidth);
		ofSetColor(col);
		for (int i = 0; i < ptCoord.size() - 1; i++) {
			ofPoint pt1 = ofPoint(ofMap(pt[i].x, plotArea.xAxis.min, plotArea.xAxis.max, plotArea.coord[0], plotArea.coord[1]),
				ofMap(pt[i].y, plotArea.yAxis.min, plotArea.yAxis.max, ylimL, ylimH));
			ofPoint pt2 = ofPoint(ofMap(pt[i + 1].x, plotArea.xAxis.min, plotArea.xAxis.max, plotArea.coord[0], plotArea.coord[1]),
				ofMap(pt[i + 1].y, plotArea.yAxis.min, plotArea.yAxis.max, ylimL, ylimH));

			std::vector<ofPoint> vec = plotAreaLim(pt1, pt2);
			for (int j = 0; j < vec.size() - 1; j++) {
				if (vec[j + 1].x < plotArea.coord[1]) {
					ofDrawLine(vec[j], vec[j + 1]);
				}
			}
		}
		if (plotType == 'o') {
			for (int i = 0; i < ptCoord.size(); i++) {
				ofPoint pt1 = ptCoord[i];
				if (pt1.y > ylimH && pt1.y < ylimL && pt1.x < plotArea.coord[1]) {
					ofFill();
					ofDrawCircle(pt1, pointSize);
				}
			}
		}
	}
}


void DataPlot::DrawError()
{
	double ylimH = plotArea.coord[3];
	double ylimL = plotArea.coord[2];
	ofSetLineWidth(1);
	ofSetColor(100);
	ofDrawLine(plotArea.coord[0], 
				ofMap(0, plotArea.yAxis.min, plotArea.yAxis.max, ylimL, ylimH), 
				plotArea.coord[1], 
				ofMap(0, plotArea.yAxis.min, plotArea.yAxis.max, ylimL, ylimH));

	if (plotType == 'o' || plotType == 'l') {
		ofSetLineWidth(lineWidth);
		ofSetColor(col);
		for (int i = 0; i < ptError.size() - 1; i++) {
			ofPoint pt1 = ofPoint(ofMap(ptError[i].x, plotArea.xAxis.min, plotArea.xAxis.max, plotArea.coord[0], plotArea.coord[1]),
									ofMap(ptError[i].y, plotArea.yAxis.min, plotArea.yAxis.max, ylimL, ylimH));
			ofPoint pt2 = ofPoint(ofMap(ptError[i + 1].x, plotArea.xAxis.min, plotArea.xAxis.max, plotArea.coord[0], plotArea.coord[1]),
				ofMap(ptError[i + 1].y, plotArea.yAxis.min, plotArea.yAxis.max, ylimL, ylimH));

			std::vector<ofPoint> vec = plotAreaLim(pt1, pt2);
			for (int j = 0; j < vec.size() - 1; j++) {
				if (vec[j + 1].x < plotArea.coord[1]) {
					ofDrawLine(vec[j], vec[j + 1]);
				}
			}
			
		}
		if (plotType == 'o') {
			for (int i = 0; i < ptError.size(); i++) {
				ofPoint pt1 = ofPoint(ofMap(ptError[i].x, plotArea.xAxis.min, plotArea.xAxis.max, plotArea.coord[0], plotArea.coord[1]),
										ofMap(ptError[i].y, plotArea.yAxis.min, plotArea.yAxis.max, ylimL, ylimH));
				if (pt1.y > ylimH && pt1.y < ylimL && pt1.x < plotArea.coord[1]) {
					ofFill();
					ofSetColor(col);
					ofDrawCircle(pt1, pointSize);
				}
			}
		}
	}
}


std::vector<ofPoint> DataPlot::plotAreaLim(ofPoint pt1, ofPoint pt2)
{
	std::vector<ofPoint> retVal;
	retVal.resize(2);
	
	ofPoint pt3;
	ofPoint pt4;

	double ylimH = plotArea.coord[3];
	double ylimL = plotArea.coord[2];
	int i;
	int pt1_status = 0 , pt2_status = 0;

	if (pt1.y < ylimH) pt1_status = 1;
	if (pt1.y > ylimL) pt1_status = -1;
	if (pt2.y < ylimH) pt2_status = 1;
	if (pt2.y > ylimL) pt2_status = -1;

	if ((pt1_status == 0) && (pt2_status == 0)) i = 0;
	if ((pt1_status == 0) && (pt2_status == -1)) i = 1;
	if ((pt1_status == 0) && (pt2_status == 1)) i = 2;
	if ((pt1_status == 1) && (pt2_status == 0)) i = 3;
	if ((pt1_status == 1) && (pt2_status == -1)) i = 4;
	if ((pt1_status == 1) && (pt2_status == 1)) i = 5;
	if ((pt1_status == -1) && (pt2_status == 0)) i = 6;
	if ((pt1_status == -1) && (pt2_status == -1)) i = 7;
	if ((pt1_status == -1) && (pt2_status == 1)) i = 8;

	switch (i) {
	case 0:
		retVal[0] = pt1;
		retVal[1] = pt2;
		return(retVal);
		break;
	case 1:
		pt3.x = pt1.x + std::abs(ylimL - pt1.y) / std::abs(pt1.y - pt2.y) * std::abs(pt1.x - pt2.x);
		pt3.y = ylimL;
		retVal[0] = pt1;
		retVal[1] = pt3;
		return(retVal);
		break;
	case 2:
		pt3.x = pt1.x + std::abs(ylimH - pt1.y) / std::abs(pt1.y - pt2.y) * std::abs(pt1.x - pt2.x);
		pt3.y = ylimH;
		retVal[0] = pt1;
		retVal[1] = pt3;
		return(retVal);
		break;
	case 3:
		pt3.x = pt1.x + std::abs(ylimH - pt1.y) / std::abs(pt1.y - pt2.y) * std::abs(pt1.x - pt2.x);
		pt3.y = ylimH;
		retVal[0] = pt2;
		retVal[1] = pt3;
		return(retVal);
		break;
	case 4:
		pt3.x = pt1.x + std::abs(ylimH - pt1.y) / std::abs(pt1.y - pt2.y) * std::abs(pt1.x - pt2.x);
		pt3.y = ylimH;
		pt4.x = pt1.x + std::abs(ylimL - pt1.y) / std::abs(pt1.y - pt2.y) * std::abs(pt1.x - pt2.x);
		pt4.y = ylimL;
		retVal[0] = pt4;
		retVal[1] = pt3;
		return(retVal);
		break;
	case 5:
		pt3.x = pt1.x;
		pt3.y = ylimH;
		pt4.x = pt2.x;
		pt4.y = ylimH;
		retVal[0] = pt4;
		retVal[1] = pt3;
		return(retVal); 
		break;
	case 6:
		pt3.x = pt1.x + std::abs(ylimL - pt1.y) / std::abs(pt1.y - pt2.y) * std::abs(pt1.x - pt2.x);
		pt3.y = ylimL;
		retVal[0] = pt2;
		retVal[1] = pt3;
		return(retVal);
		break;
	case 7:
		pt3.x = pt1.x;
		pt3.y = ylimL;
		pt4.x = pt2.x;
		pt4.y = ylimL;
		retVal[0] = pt4;
		retVal[1] = pt3;
		return(retVal);
		break;
	case 8:
		pt3.x = pt1.x + std::abs(ylimL - pt1.y) / std::abs(pt1.y - pt2.y) * std::abs(pt1.x - pt2.x);
		pt3.y = ylimL;
		pt4.x = pt1.x + std::abs(ylimH - pt1.y) / std::abs(pt1.y - pt2.y) * std::abs(pt1.x - pt2.x);
		pt4.y = ylimH;
		retVal[0] = pt4;
		retVal[1] = pt3;
		return(retVal);
		break;
	}
	return retVal;
}

