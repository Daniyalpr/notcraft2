#pragma once

#include <fstream>
#include <sstream>
#include <string>
#include <iostream>

std::string readFile(std::string &path){
	std::ifstream fileReader(path);
	if(!fileReader){
		std::cerr << "Couln't read file: " << path << "\n";
		return "";
	}

	std::stringstream outStream;

	outStream << fileReader.rdbuf();

	return outStream.str();

}
