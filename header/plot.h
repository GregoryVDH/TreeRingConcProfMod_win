#pragma once

#include "ofMain.h"
#include "utils.h"
#include <vector>
#include <cmath>
#include <array> 

struct Axis {
	double min;
	double max;
	double tickSpacing;
	int tickSize;
	std::vector<double> ticks;
};

struct DataLim {
	double min;
	double max;
};

class Plot
{
public:
	Plot();
	Plot(ofPoint xAxis, 
		ofPoint yAxis, 
		std::span<const double> plotCoordIn, 
		int nTicks, 
		int tickSize, 
		int lineWith);
	void Draw();
	Axis xAxis;
	Axis yAxis;
	std::vector<double> coord;
	DataLim xlim;
	DataLim ylim;

private:
	void computeAxis(Axis& ax);
	double niceNumber(double value, bool round);
	int nTicks;
	int lineWidth;
};

