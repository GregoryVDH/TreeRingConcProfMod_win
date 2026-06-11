#pragma once

#include "ofMain.h"
#include "plot.h"
#include <vector>

class ModelParameter
{
public:
	ModelParameter();
	ModelParameter(const std::vector<double>& vals, 
		const std::vector<double>& minVals, 
		const std::vector<double>& maxVals,
		const std::vector<std::string>& names);
	void update(size_t parSelect, double xIndex, double yIndex, Plot plot);
	std::vector<double> min;
	std::vector<double> max;
	std::vector<double> val;
	std::vector<double> saved;
	std::vector<string> names;
};

