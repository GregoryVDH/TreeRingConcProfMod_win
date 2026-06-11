#include "../header/utils.h"

void utils::increment(size_t& iterator, size_t min, size_t max, std::vector<size_t> exclude)
{
    iterator++;
    for (size_t i : exclude) {
        if (iterator == i) iterator++;
        if (iterator > max) {
            iterator = min;
            for (size_t i : exclude) {
                if (iterator == i) iterator++;
                if (iterator > max) {
                    iterator = min;
                }
            }
        }
    }
}

void utils::increment(size_t& iterator, size_t min, size_t max)
{
    iterator++;
    if (iterator > max) iterator = min;
}

bool utils::incrementRetBool(size_t& iterator, size_t min, size_t max)
{
    bool reset = false;
    iterator++;
    if (iterator > max) {
        iterator = min;
        reset = true;
    }
    return reset;
}

bool utils::incrementRetBool(size_t& iterator, size_t min, size_t max, std::vector<size_t> exclude)
{
    bool reset = false;
    iterator++;
    for (size_t i : exclude) {
        if (iterator == i) iterator++;
        if (iterator > max) {
            iterator = min;
            reset = true;
            for (size_t i : exclude) {
                if (iterator == i) iterator++;
                if (iterator > max) iterator = min;
            }
        }
    }
    
    return reset;
}

void utils::drawCenteredString(ofTrueTypeFont& font,
    const std::string& text,
    float x, float y, 
    int xAlign, int yAlign)
{
    ofRectangle bounds = font.getStringBoundingBox(text, 0, 0);

    float xOffset, yOffset;
    switch (xAlign) {
    case 1:
        xOffset = 0;
        break;
    case 2:
        xOffset = 0.5f * bounds.width;
        break;
    case 3:
        xOffset = bounds.width;
        break;
    default:
        xOffset = 0;
        break;
    }

    switch (yAlign) {
    case 1:
        yOffset = bounds.height;
        break;
    case 2:
        yOffset = 0.5f * bounds.height;
        break;
    case 3:
        yOffset = 0;
        break;
    default:
        yOffset = 0;
        break;
    }

    font.drawString(
        text,
        x - xOffset,
        y + yOffset
    );
}

ofPoint utils::ofPointMinMax(std::vector<ofPoint> vec, char x_y)
{
    ofPoint output;
    output.x = 1e9;
    output.y = -1e9;
    if (x_y == 'x') {
        for (int i = 0; i < vec.size(); i++) {
            double elt = vec[i].x;
            if (elt < output.x) output.x = elt;
            if (elt > output.y) output.y = elt;
        }
    } 
    if (x_y == 'y') {
        for (int i = 0; i < vec.size(); i++) {
            double elt = vec[i].y;
            if (elt < output.x) output.x = elt;
            if (elt > output.y) output.y = elt;
        }
    }
    return output;
}

double utils::min(const std::vector<double>& vect)
{
    double min = 1e9;
    for (int i = 0; i < vect.size(); i++) {
        if (vect[i] < min) min = vect[i];
    }
    return min;
}

double utils::max(const std::vector<double>& vect)
{
    double max = -1e9;
    for (int i = 0; i < vect.size(); i++) {
        if (vect[i] > max) max = vect[i];
    }
    return max;
}

double utils::mean(const std::vector<double>& vect)
{
    double mean = 0;
    for (int i = 0; i < vect.size(); i++) {
        mean += vect[i];
    }
    return mean / vect.size();
}
