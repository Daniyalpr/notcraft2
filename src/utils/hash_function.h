#pragma once
struct iVec3Hasher {
        std::size_t operator()(const glm::ivec3 &p) const{
                std::hash<int> hasher{};
                std::size_t h1 = hasher(p.x);
                std::size_t h2 = hasher(p.z);
                return h1 ^ (h2 << 1);
        }
};
