#ifndef CHUNKFILEREGION_H
#define CHUNKFILEREGION_H

#include "common.h"
#include "context.h"

void build_region_directory(Context& context, const std::string& filename) {
	context.regionfile = fopen(filename.c_str(), "rb");
	if (context.regionfile == NULL) {
		std::cout << "could not open region file for reading." << std::endl;
		return;
	}
	uint32_t fileSizeBytes;
	uint32_t directorySizeBytes;

	fread(&fileSizeBytes, sizeof(fileSizeBytes), 1, context.regionfile);	
	fread(&directorySizeBytes, sizeof(directorySizeBytes), 1, context.regionfile);

	for (int i = 0; i < directorySizeBytes / 12; i++) {
		int chunkX;
		int chunkZ;
		int index;
		fread(&chunkX, sizeof(chunkX), 1, context.regionfile);
		fread(&chunkZ, sizeof(chunkZ), 1, context.regionfile);
		fread(&index, sizeof(index), 1, context.regionfile);
		context.chunkDirectory.push_back({ glm::ivec2(chunkX, chunkZ), index });
	}
	fseek(context.regionfile, 0, SEEK_SET);
}

void loadChunkFromFileToBuffer(Context& context, std::vector<float>& buffer, glm::ivec2 chunkPos) {
	//search the chunk directory for byte index
	int index = -1;
	for (auto& entry : context.chunkDirectory) {
		if (chunkPos == entry.chunkPos) {
			index = entry.index;
			break;
		}
	}	
	if (index == -1) return;

	fseek(context.regionfile, index, SEEK_SET);
	float chunkSizef;
	fread(&chunkSizef, sizeof(chunkSizef), 1, context.regionfile);	
	int chunkSize = (int)chunkSizef;
	buffer.resize(chunkSize / 4);

	//fread(buffer.data(), buffer.size() * sizeof(float), 1, context.regionfile); //not sure here! 
	fread(buffer.data(), sizeof(float), buffer.size(), context.regionfile);
	

}

void print_region_directory(Context& context) {	
	for (int i = 0; i < context.chunkDirectory.size(); i++) {
		glm::ivec2 chunkXZ = context.chunkDirectory[i].chunkPos;
		int index = context.chunkDirectory[i].index;
		std::cout << "Chunk[" << chunkXZ.x << "," << chunkXZ.y << "]: " << index << std::endl;
	}
}

void region_cleanup(Context& context) {
	fclose(context.regionfile);
}

#endif