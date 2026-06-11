#pragma once

#include "ofMain.h"
#include <vector>
#include <cmath>



namespace utils {
    void increment(size_t& iterator, size_t min, size_t max, std::vector<size_t> exclude);
    void increment(size_t& iterator, size_t min, size_t max);
    bool incrementRetBool(size_t& iterator, size_t min, size_t max);
    bool incrementRetBool(size_t& iterator, size_t min, size_t max, std::vector<size_t> exclude);

    void drawCenteredString(ofTrueTypeFont& font,
        const std::string& text,
        float x, float y,
        int xAlign, int yAlign);

    ofPoint ofPointMinMax(std::vector<ofPoint> vec, char x_y);

    double min(const std::vector<double>& vect);
    double max(const std::vector<double>& vect);
    double mean(const std::vector<double>& vect);
    template<typename T> 
    std::vector<T> vectRange(const std::vector<T>& vect, size_t begin, size_t end);
};


namespace utils {
    template<typename T>
    std::vector<T> vectRange(const std::vector<T>& vect, size_t begin, size_t end)
    {
        std::vector<T> retVect;
        retVect.reserve(end - begin + 1);
        if (begin < 0) begin = 0;
        if (end < 0 || end >= vect.size()) return retVect;

        for (int i = begin; i <= end; i++) {
            retVect.push_back(vect[i]);
        }
        return retVect;
    }
}