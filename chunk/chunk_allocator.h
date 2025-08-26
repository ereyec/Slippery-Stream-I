#ifndef CHUNKALLOCATOR_H
#define CHUNKALLOCATOR_H

#include "common.h"
#include "context.h"

void allocate_chunk(Context& context, std::vector<float>& buffer, glm::ivec2 chunkPos){
	unsigned int chunkSizeBytes = buffer.size() * sizeof(float);
	unsigned int numPagesNeeded = ceil(chunkSizeBytes / 127984.0);
	
	//Find free pages
	std::vector<int> pageIndicesFound; //points to index of page
	for(int i = 0; i < 8192000; i += 32000){
		bool used = (bool)context.chunk_pool_buffer[i+1];
		if(!used){
			pageIndicesFound.push_back(i);
			if(pageIndicesFound.size() >= numPagesNeeded) break;
		}
	}
	if(numPagesNeeded > pageIndicesFound.size()) {
		std::cout << "Chunk pool full " << std::endl;
		return;
	}



	//Allocate
	int N = pageIndicesFound.size();
	for(int i = 0; i < N; i++){
		int pageIndex = pageIndicesFound[i];
		int tempBufStart = i * 31996;
		int tempBufEnd = (i == N-1) ? ((chunkSizeBytes / 4) % 31996 + i* 31996) : (i+1) * 31996;
		//std::cout << "(alloc) tempBufStart: " << tempBufStart << std::endl;
		//std::cout << "(alloc) tempBufEnd: " << tempBufEnd << std::endl;
		//std::cout << "(alloc) pageIndex: " << pageIndex << std::endl;
		std::copy(buffer.begin() + tempBufStart, buffer.begin() + tempBufEnd, context.chunk_pool_buffer + pageIndex + 4);

		//Size field
		unsigned int pageSizeBytes = (i == N - 1) ? (chunkSizeBytes % 127984) : 127984;
		context.chunk_pool_buffer[pageIndex] = pageSizeBytes;

		//Used field
		context.chunk_pool_buffer[pageIndex + 1] = (float)true;

		//Chunk X and Z fields
		context.chunk_pool_buffer[pageIndex + 2] = (float)chunkPos.x;
		context.chunk_pool_buffer[pageIndex + 3] = (float)chunkPos.y;
	}
}

/*void allocate_chunk(Context& context, std::vector<float>& buffer, glm::ivec2 chunkPos) {
	unsigned int chunkSizeBytes = buffer.size() * sizeof(float);
	unsigned int numPages
}*/

void deallocate_chunk(Context& context, glm::ivec2 chunkPos) {
	//To deallocate, search the page space for references to the chunk and just set used = false
	for (int i = 0; i < 8192000; i += 32000) {
		int chunkX = context.chunk_pool_buffer[i + 2];
		int chunkZ = context.chunk_pool_buffer[i + 3];
		if (chunkPos == glm::ivec2(chunkX, chunkZ)) {
			context.chunk_pool_buffer[i + 1] = (float)false;
		}
	}
}

#endif