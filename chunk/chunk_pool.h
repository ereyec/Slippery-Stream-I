#ifndef CHUNKPOOL_H
#define CHUNKPOOL_H

#include "common.h"
#include "context.h"

void initializeChunkPool(Context& context){
	context.chunk_pool_buffer = (float*)calloc(8192000, sizeof(float));

	//Chunk X and Z must be set to an impossible value - so that the program does not try to interpret any page
	//as holding Chunk 0,0.
	const float sentinel = 1048576.0;
	for(int i = 0; i < 8192000; i += 32000){		
		context.chunk_pool_buffer[i + 2] = sentinel;
		context.chunk_pool_buffer[i + 3] = sentinel;
	}
}

#endif