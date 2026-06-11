#include "../header/ModelParameter.h"

ModelParameter::ModelParameter()
{
}

ModelParameter::ModelParameter(const std::vector<double>& vals,
	const std::vector<double>& minVals, 
	const std::vector<double>& maxVals,
	const std::vector<std::string>& names) :
	min(minVals),
	max(maxVals),
	val(vals),
	names(names),
	saved(vals)
{}

void ModelParameter::update(size_t parSelect, double xIndex, double yIndex, Plot plot)
{
	double x2;
	switch (parSelect) {
	case 0: // X_2
		val[parSelect] = ofMap(yIndex, 0, 100, plot.yAxis.min, plot.yAxis.max);
		break;
	case 1: // X_1
		val[parSelect] = ofMap(yIndex, 0, 100, plot.yAxis.min, plot.yAxis.max);
		break;
	case 2: // dx
		val[parSelect] = ofMap(xIndex, 0, 100, plot.xAxis.min, plot.xAxis.max);
		break;
	case 3: // alpha
		val[parSelect] = ofMap(yIndex, 0, 100, min[parSelect], max[parSelect]);
		break;
	case 4: // X_0
		x2 = ofMap(val[0], plot.yAxis.min, plot.yAxis.max, 0, 100);
		if (yIndex > x2) val[parSelect] = ofMap(yIndex, x2, 100, 0, plot.yAxis.max - val[0]);
		else val[parSelect] = 0;
		break;
	case 5: // beta
		val[parSelect] = ofMap(yIndex, 0, 100, min[parSelect], max[parSelect]);
		break;
	case 6: // X_3
		x2 = ofMap(val[0], plot.yAxis.min, plot.yAxis.max, 0, 100);
		if (yIndex > x2) val[parSelect] = ofMap(yIndex, x2, 100, 0, plot.yAxis.max - val[0]);
		else val[parSelect] = 0;
		val[parSelect + 1] = ofMap(xIndex, 0, 100, plot.xAxis.min, plot.xAxis.max);
		val[parSelect+1] = val[2] - val[parSelect+1];
		break;
	case 7: // m
		break;
	case 8: // stdev left
		val[parSelect] = ofMap(yIndex, 0, 100, min[parSelect], max[parSelect]);
		break;
	case 9: // stdev right
		val[parSelect] = ofMap(yIndex, 0, 100, min[parSelect], max[parSelect]);
		break;

	}
}

