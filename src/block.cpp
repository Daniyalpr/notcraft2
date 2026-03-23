#include "config.h"
#include "block.h"
#include "colors.h"
#include "mesh.h"
#include <unordered_map>
#include <vector>

const std::unordered_map<int, std::vector<float>> blockColor = {
	{0, FlattenColors({WHITE, WHITE, WHITE, WHITE})},
	{1, FlattenColors({BROWN, BROWN, GREEN, GREEN})}
};
Block::Block(){
	this->id = 0;
	this->isVisible = false;
}
Block::Block(int id, bool isVisible, int x, int y, int z){
	this->id = id;
	this->isVisible = isVisible;
	this->x = x;
	this->y = y;
	this->z = z;

        float left = x - config::blockSize/2;
       	float right = x + config::blockSize/2;
        float top = y + config::blockSize/2;
        float bottom = y - config::blockSize/2;
        float front = z + config::blockSize/2;
        float back = z - config::blockSize/2;

	color = blockColor.at(id);
        data.insert(data.end(),{
                // Front / South
                left, bottom, front, color[0], color[1], color[2],
                right, bottom, front, color[3], color[4], color[5],
                right, top, front, color[6], color[7], color[8],
                left, top, front, color[9], color[10], color[11],

                // Right / East
                right, bottom, front, color[0], color[1], color[2],
                right, bottom, back, color[3], color[4], color[5],
                right, top, back, color[6], color[7], color[8],
                right, top, front, color[9], color[10], color[11],

                // Back / North
                left, bottom, back, color[0], color[1], color[2],
                right, bottom, back, color[3], color[4], color[5],
                right, top, back, color[6], color[7], color[8],
                left, top, back, color[9], color[10], color[11],

                // Left / West
                left, bottom, front, color[0], color[1], color[2],
                left, bottom, back, color[3], color[4], color[5],
                left, top, back, color[6], color[7], color[8],
                left, top, front, color[9], color[10], color[11],

                // Top
                left, top, front, color[0], color[1], color[2],
                left, top, back, color[3], color[4], color[5],
                right, top, back, color[6], color[7], color[8],
                right, top, front, color[9], color[10], color[11],

                // Bottom
                left, bottom, front, color[0], color[1], color[2],
                left, bottom, back, color[3], color[4], color[5],
                right, bottom, back, color[6], color[7], color[8],
                right, bottom, front, color[9], color[10], color[11]

        });

        this->mesh = Mesh();
        this->mesh.write(data.size() * sizeof(float), data.data(), 6);

}
void Block::draw(){
	if(this->isVisible) this->mesh.draw();
}

void Block::writeFaceData(std::vector<float> &buffer, BlockFace face){
	float left = x - config::blockSize/2;
        float right = x + config::blockSize/2;
        float top = y + config::blockSize/2;
        float bottom = y - config::blockSize/2;
        float front = z + config::blockSize/2;
        float back = z - config::blockSize/2;

	std::vector<float> faceData;
	switch(face){
		case BlockFace::South:
			// Front / South
			faceData = 
			{left, bottom, front, color[0], color[1], color[2],
                	right, bottom, front, color[3], color[4], color[5],
                	right, top, front, color[6], color[7], color[8],
                	left, top, front, color[9], color[10], color[11]};
			break;

		case BlockFace::East:
                	// Right / East
			faceData = 
			{right, bottom, front, color[0], color[1], color[2],
                	right, bottom, back, color[3], color[4], color[5],
                	right, top, back, color[6], color[7], color[8],
                	right, top, front, color[9], color[10], color[11]};
			break;

		case BlockFace::North:
                	// Back / North
			faceData = 
			{left, bottom, back, color[0], color[1], color[2],
                	right, bottom, back, color[3], color[4], color[5],
                	right, top, back, color[6], color[7], color[8],
                	left, top, back, color[9], color[10], color[11]};
			break;

		case BlockFace::West:
                	// Left / West
			faceData = 
			{left, bottom, front, color[0], color[1], color[2],
                	left, bottom, back, color[3], color[4], color[5],
                	left, top, back, color[6], color[7], color[8],
                	left, top, front, color[9], color[10], color[11]};
			break;

		case BlockFace::Top:
                	// Top
			faceData = 
			{left, top, front, color[0], color[1], color[2],
                	left, top, back, color[3], color[4], color[5],
                	right, top, back, color[6], color[7], color[8],
                	right, top, front, color[9], color[10], color[11]};
			break;

		case BlockFace::Bottom:
                	// Bottom
			faceData = 
			{left, bottom, front, color[0], color[1], color[2],
                	left, bottom, back, color[3], color[4], color[5],
                	right, bottom, back, color[6], color[7], color[8],
                	right, bottom, front, color[9], color[10], color[11]};
			break;
	}

	buffer.insert(buffer.end(), faceData.begin(), faceData.end());
}
