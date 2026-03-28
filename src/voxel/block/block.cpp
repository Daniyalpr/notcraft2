#include "voxel/block/block_config.h"
#include "block.h"

#include <glm/glm.hpp>

#include <unordered_map>
#include <vector>

const float texRes = 32.f;
const float atlasRes = 256.f;
float texOffset = texRes/atlasRes;
unsigned short nBlock = int(atlasRes/texRes);

// Stores UV coorinate of Bottom Left corner
const std::vector<std::vector<float>> faceTexUV = {
	{0.f, 0.f}, // Void block / No block
	{0.f, (nBlock-1)*texOffset}, // Block id = 1
	{2 * texOffset, (nBlock-1)*texOffset},
	{4 * texOffset, (nBlock-1)*texOffset},
	{6 * texOffset, (nBlock-1)*texOffset}, // Wood
	{0.f, (nBlock-2)*texOffset}
};
const std::vector<std::vector<float>> topTexUV = {
	{0.f, 0.f},
	{texOffset, (nBlock-1)*texOffset},
	{3 * texOffset, (nBlock-1)*texOffset},
	{5 * texOffset, (nBlock-1)*texOffset},
	{7 * texOffset, (nBlock-1)*texOffset},
	{texOffset, (nBlock-2)*texOffset}
};
const std::vector<std::vector<float>> bottomTexUV = {
	{0.f, 0.f},
	{texOffset, (nBlock-1)*texOffset},
	{3 * texOffset, (nBlock-1)*texOffset},
	{5 * texOffset, (nBlock-1)*texOffset},
	{7 * texOffset, (nBlock-1)*texOffset},
	{texOffset, (nBlock-2)*texOffset}
};

Block::Block(){
	this->id = 0;
	this->isVisible = false;
}
Block::Block(int id, bool isVisible, glm::ivec3 position) :
    id(id),
    isVisible(isVisible),
    pos(position)
{
}

void Block::writeFaceData(std::vector<float> &buffer, BlockFace face){
	float left = pos.x - BlockConfig::BLOCK_SIZE/2;
    float right = pos.x + BlockConfig::BLOCK_SIZE/2;
    float top = pos.y + BlockConfig::BLOCK_SIZE/2;
    float bottom = pos.y - BlockConfig::BLOCK_SIZE/2;
    float front = pos.z + BlockConfig::BLOCK_SIZE/2;
    float back = pos.z - BlockConfig::BLOCK_SIZE/2;

	this->fUV = faceTexUV[id];
	this->tUV = topTexUV[id];
	this->bUV = bottomTexUV[id];
	std::vector<float> faceData;

    float topLight = 1.0f;
    float eastLight = 0.85f;
    float southLight = 0.7f;
    float westLight = 0.55f;
    float northLight = 0.5f;
    float bottomLight = 0.2f;
	switch(face){
		case BlockFace::South:
			// Front / South
			faceData = {
                left, bottom, front, fUV[0], fUV[1], southLight,
                right, bottom, front, fUV[0]+texOffset, fUV[1], southLight,
                right, top, front, fUV[0]+texOffset, fUV[1]+texOffset, southLight,
                left, top, front, fUV[0], fUV[1]+texOffset, southLight
            };
			break;

		case BlockFace::East:

            // Right / East
			faceData = {
                right, bottom, front, fUV[0], fUV[1], eastLight,
                right, bottom, back, fUV[0]+texOffset, fUV[1], eastLight,
                right, top, back, fUV[0]+texOffset, fUV[1]+texOffset, eastLight,
                right, top, front, fUV[0], fUV[1]+texOffset, eastLight
            };
			break;
		case BlockFace::North:
            // Back / North
			faceData = {
                left, bottom, back, fUV[0], fUV[1], northLight,
                right, bottom, back, fUV[0]+texOffset, fUV[1], northLight,
                right, top, back, fUV[0]+texOffset, fUV[1]+texOffset, northLight,
                left, top, back, fUV[0], fUV[1]+texOffset, northLight
            };
			break;

		case BlockFace::West:
            // Left / West
			faceData = {
                left, bottom, front, fUV[0], fUV[1], westLight,
                left, bottom, back, fUV[0]+texOffset, fUV[1], westLight,
                left, top, back, fUV[0]+texOffset, fUV[1]+texOffset, westLight,
                left, top, front, fUV[0], fUV[1]+texOffset, westLight
            };
			break;

		case BlockFace::Top:
            // Top
			faceData = {
                left, top, front, tUV[0], tUV[1], topLight,
                left, top, back, tUV[0]+texOffset, tUV[1], topLight,
                right, top, back, tUV[0]+texOffset, tUV[1]+texOffset, topLight,
                right, top, front, tUV[0], tUV[1]+texOffset, topLight
            };
			break;

		case BlockFace::Bottom:
            // Bottom
			faceData = {
                left, bottom, front, bUV[0], bUV[1], bottomLight,
                left, bottom, back, bUV[0]+texOffset, bUV[1], bottomLight,
                right, bottom, back, bUV[0]+texOffset, bUV[1]+texOffset, bottomLight,
                right, bottom, front, bUV[0], bUV[1]+texOffset, bottomLight
            };
			break;
	}

	buffer.insert(buffer.end(), faceData.begin(), faceData.end());
}
