#include "../header/plot.h"

Plot::Plot()
{
}

Plot::Plot(ofPoint x, ofPoint y, std::span<const double> plotCoordIn, int nTicks, int tickSize, int lineWidth) :
	coord(plotCoordIn.begin(), plotCoordIn.end()),
    nTicks(nTicks),
    lineWidth(lineWidth)
{
	this->xAxis.min = x.x;
	this->xAxis.max = x.y;
    this->xAxis.tickSize = tickSize;
    this->yAxis.min = y.x;
	this->yAxis.max = y.y;
    this->yAxis.tickSize = tickSize;
    xlim.min = x.x;
    xlim.max = x.y;
    ylim.min = y.x;
    ylim.max = y.y;
    computeAxis(xAxis);
    computeAxis(yAxis);
}

double Plot::niceNumber(double value, bool round)
{
    double exponent = std::floor(std::log10(value));
    double fraction = value / std::pow(10.0, exponent);

    double niceFraction;
    if (round) {
        if (fraction < 1.5)      niceFraction = 1.0;
        else if (fraction < 3.0) niceFraction = 2.0;
        else if (fraction < 7.0) niceFraction = 5.0;
        else                     niceFraction = 10.0;
    }
    else {
        if (fraction <= 1.0)      niceFraction = 1.0;
        else if (fraction <= 2.0) niceFraction = 2.0;
        else if (fraction <= 5.0) niceFraction = 5.0;
        else                      niceFraction = 10.0;
    }

    return niceFraction * std::pow(10.0, exponent);
}

void Plot::computeAxis(Axis& axis)
{
    // Handle degenerate case
    if (axis.min == axis.max) {
        axis.min -= 1.0;
        axis.max += 1.0;
    }

    double range = niceNumber(axis.max- axis.min, false);
    axis.tickSpacing = niceNumber(range / (this->nTicks - 1), true);

    axis.min = std::floor(axis.min / axis.tickSpacing) * axis.tickSpacing;
    axis.max = std::ceil(axis.max / axis.tickSpacing) * axis.tickSpacing;

    axis.max += axis.tickSpacing;

    for (double t = axis.min; t <= axis.max + 0.5 * axis.tickSpacing;
        t += axis.tickSpacing)
    {
        axis.ticks.push_back(t);
    }

    if (std::floor(axis.min / axis.tickSpacing) * axis.tickSpacing == axis.min) {
        axis.min = axis.min - axis.tickSpacing * 0.2;
    } 
}

void Plot::Draw() {
    ofNoFill();
    ofSetColor(0);
    ofSetLineWidth(lineWidth);
    ofDrawRectangle(coord[0], coord[3], coord[1] - coord[0], coord[2] - coord[3]);
    
    ofTrueTypeFont scale;
    int fontSize = 15;
    scale.load("arial.ttf", fontSize, true, true);
    ofSetColor(0);

    // Draw xAxis ticks
    for (int i = 0; i < this->xAxis.ticks.size(); i++) {
        double xVal = ofMap(xAxis.ticks[i], xAxis.min, xAxis.max, coord[0], coord[1]);
        ofDrawLine(ofPoint(xVal, coord[2]), ofPoint(xVal, coord[2] - xAxis.tickSize));
        utils::drawCenteredString(scale, ofToString(xAxis.ticks[i], 0), xVal, coord[2] + fontSize * 1.5, 2, 1);
        
    }
    // Draw yAxis ticks
    int digits = - (std::floor(std::log10(yAxis.max)) - 1);
    int intPart = std::floor(std::log10(yAxis.max)) + 2 + digits;
    for (int i = 0; i < this->yAxis.ticks.size(); i++) {
        double yVal = ofMap(yAxis.ticks[i], yAxis.min, yAxis.max, coord[2], coord[3]);
        ofDrawLine(ofPoint(coord[0], yVal), ofPoint(coord[0] + yAxis.tickSize, yVal));
        utils::drawCenteredString(scale, ofToString(yAxis.ticks[i], digits), coord[0] - intPart * fontSize / 2, yVal, 3, 2);
    }



}