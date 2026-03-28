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
	switch(face){
		case BlockFace::South:
			// Front / South
			faceData = 
			{left, bottom, front, fUV[0], fUV[1],
                	right, bottom, front, fUV[0]+texOffset, fUV[1],
                	right, top, front, fUV[0]+texOffset, fUV[1]+texOffset,
                	left, top, front, fUV[0], fUV[1]+texOffset};
			break;

		case BlockFace::East:
                	// Right / East
			faceData = 
			{right, bottom, front, fUV[0], fUV[1],
                	right, bottom, back, fUV[0]+texOffset, fUV[1],
                	right, top, back, fUV[0]+texOffset, fUV[1]+texOffset,
                	right, top, front, fUV[0], fUV[1]+texOffset};
			break;
		case BlockFace::North:
                	// Back / North
			faceData = 
			{left, bottom, back, fUV[0], fUV[1],
                	right, bottom, back, fUV[0]+texOffset, fUV[1],
                	right, top, back, fUV[0]+texOffset, fUV[1]+texOffset,
                	left, top, back, fUV[0], fUV[1]+texOffset};
			break;

		case BlockFace::West:
                	// Left / West
			faceData = 
			{left, bottom, front, fUV[0], fUV[1],
                	left, bottom, back, fUV[0]+texOffset, fUV[1],
                	left, top, back, fUV[0]+texOffset, fUV[1]+texOffset,
                	left, top, front, fUV[0], fUV[1]+texOffset};
			break;

		case BlockFace::Top:
                	// Top
			faceData = 
			{left, top, front, tUV[0], tUV[1],
                	left, top, back, tUV[0]+texOffset, tUV[1],
                	right, top, back, tUV[0]+texOffset, tUV[1]+texOffset,
                	right, top, front, tUV[0], tUV[1]+texOffset};
			break;

		case BlockFace::Bottom:
                	// Bottom
			faceData = 
			{left, bottom, front, bUV[0], bUV[1],
                	left, bottom, back, bUV[0]+texOffset, bUV[1],
                	right, bottom, back, bUV[0]+texOffset, bUV[1]+texOffset,
                	right, bottom, front, bUV[0], bUV[1]+texOffset};
			break;
	}

	buffer.insert(buffer.end(), faceData.begin(), faceData.end());
}
