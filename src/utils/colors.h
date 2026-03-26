#pragma once
#include <vector>
inline std::vector<float> RED = {1.0f, 0.0f, 0.0f};
inline std::vector<float> GREEN = {0.0f, 1.0f, 0.0f};
inline std::vector<float> BLUE = {0.0f, 0.0f, 1.0f};
inline std::vector<float> WHITE = {1.0f, 1.0f, 1.0f};
inline std::vector<float> BLACK = {.0f, .0f, .0f};
inline std::vector<float> BROWN = {.525f, .376f, .263f};

inline std::vector<float> FlattenColors(const std::vector<std::vector<float>> colors){
        std::vector<float> out;
        for(auto &c : colors){
                out.insert(out.end(), c.begin(), c.end());
        }
        return out;
}

