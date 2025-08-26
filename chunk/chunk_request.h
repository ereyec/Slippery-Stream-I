#ifndef CHUNKREQUEST_H
#define CHUNKREQUEST_H

#include "common.h"
#include "context.h"

void request_chunk_data(Context& context, std::vector<float>& buffer, glm::ivec2 chunkPos){
	//&buffer is assumed to be size 0

	std::vector<int> pagesFound;
	for (int i = 0; i < 8192000; i += 32000) {
		bool c1 = (bool)context.chunk_pool_buffer[i + 1];
		bool c2 = ((int)context.chunk_pool_buffer[i + 2] == chunkPos.x);
		bool c3 = ((int)context.chunk_pool_buffer[i + 3] == chunkPos.y);
		if (c1 && c2 && c3) {
			pagesFound.push_back(i);
		}
	}

	//std::cout << "(request) pages Found: " << pagesFound.size() << std::endl;

	//No chunk data found
	if (pagesFound.size() == 0) {
		return;
	}

	//Get all data into the buffer
	int N = pagesFound.size();
	for (int i = 0; i < N; i++) {
		unsigned int index = pagesFound[i];
		unsigned int pageSizeBytes = context.chunk_pool_buffer[index];

		unsigned int readStart = index + 4;
		unsigned int readEnd = index + 4 + pageSizeBytes / 4;

		unsigned int writeIndex = buffer.size();
		buffer.resize(buffer.size() + pageSizeBytes / 4);
		std::copy(context.chunk_pool_buffer + readStart, context.chunk_pool_buffer + readEnd, buffer.begin() + writeIndex);
		

	}
}



#endif