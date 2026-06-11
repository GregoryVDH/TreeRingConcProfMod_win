#pragma once

#include "ofMain.h"
#include "plot.h"
#include "ModelParameter.h"
#include <cmath>
#include <vector>
#include <array>
#include <span>

double modelEq(double age, const std::vector<double>& par);

class DataPlot {
	public:
		using Func = double(*)(double, const std::vector<double>&);   
		DataPlot();
		DataPlot(const std::vector<double>& x,
					 const std::vector<double>& y,
					 Plot plottedArea,
					 char plotType, 
					 ofColor col, 
					 int lineWidth,
					 int pointSize = 1);
		DataPlot(Func ModelEquation, 
					 std::span<const double> parIn, 
					 Plot plottedArea,
					 char plotType, 
					 ofColor col, 
					 int lineWidth,
					 int res, 
					 int pointSize = 1);
		DataPlot(const std::vector<double>& x, 
					Func ModelEquation,
					std::span<const double> parIn,
					Plot plottedArea,
					char plotType,
					ofColor col,
					int lineWidth,
					int res,
					int pointSize = 1);
		void Draw();
		void DrawError();
		void genPolyLine();
		void updateParameters(std::vector<double> newPar);
		void calculateError(std::vector<ofPoint> measData);

		std::vector<ofPoint> getDataPoints();
		std::vector<double> par;
		bool updatedPar = true;
		double ME;
		double MAE;
		double RMSE;
		std::vector<ofPoint> ptError;

	private:
		void getMinMax();
		std::vector<ofPoint> plotAreaLim(ofPoint pt1, ofPoint pt2);

		std::vector<double> x;
		std::vector<double> y;	
		std::vector<ofPoint> pt;
		std::vector<ofPoint> ptCoord;
		std::vector<double> newPar;
		Func equation;
		Plot plotArea;
		char plotType;
		ofColor col;
		int lineWidth;
		int pointSize;
		int res;
		bool modelData;
		bool modelPtData;
		ofPoint min, max;
};