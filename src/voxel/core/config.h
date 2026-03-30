#pragma once
inline int CHUNK_SIZE = 16;
inline int CHUNK_HEIGHT = 256;
inline float BLOCK_SIZE = 1.0f;

struct VideoConf{
    bool smoothLight;
};

inline VideoConf VideoConfig{true};
