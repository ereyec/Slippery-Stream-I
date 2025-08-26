#ifndef CHUNKGRID_H
#define CHUNKGRID_H

#include "common.h"
#include "context.h"

void updateChunkGrid(Context& context){
	glm::vec3 playerPosition = context.camera.cameraPos;
	glm::ivec2 chunkPosition;

	chunkPosition.x = floor(playerPosition.x / 16.0);
	chunkPosition.y = floor(playerPosition.z / 16.0);
	
	context.currentNeighboringChunks.clear();

	int minExtent = -7;
	int maxExtent = 7;
	for (int x = minExtent; x <= maxExtent; x++) {
		for (int z = minExtent; z <= maxExtent; z++) {
			glm::ivec2 c = glm::ivec2(chunkPosition.x + x, chunkPosition.y + z);
			context.currentNeighboringChunks.push_back(c);
		}
	}


	//Compare last with current neighboring chunks.
	//Deallocation search:
	for (int i = 0; i < context.lastNeighboringChunks.size(); i++) {
		glm::ivec2 c1 = context.lastNeighboringChunks[i];
		bool found = false;
		for (int j = 0; j < context.currentNeighboringChunks.size(); j++) {
			glm::ivec2 c2 = context.currentNeighboringChunks[j];
			if (c1 == c2) {
				found = true;
				break;
			}
		}
		if (!found) {
			//push c1 as a deallocation request
			glm::ivec2 pos = context.lastNeighboringChunks[i];
			context.chunk_requests.push({ pos, DEALLOC });
		}
	}

	//Allocation search:
	for (int i = 0; i < context.currentNeighboringChunks.size(); i++) {
		glm::ivec2 c1 = context.currentNeighboringChunks[i];
		bool found = false;
		for (int j = 0; j < context.lastNeighboringChunks.size(); j++) {
			glm::ivec2 c2 = context.lastNeighboringChunks[j];
			if (c1 == c2) {
				found = true;
				break;
			}
		}
		if (!found) {
			//push c1 as an allocation request.
			glm::ivec2 pos = context.currentNeighboringChunks[i];
			context.chunk_requests.push({ pos, ALLOC });
			//std::cout << "Allocation request: " << pos.x << ", " << pos.y << std::endl;
		}
	}

	//Set last = current
	context.lastNeighboringChunks = context.currentNeighboringChunks;
}

void process_chunk_queue(Context& context) {
	//Process all chunk requests in the queue and do a few things:
	//Remove or add chunks to/from vector chunks

	//std::cout << "Queue size: " << context.chunk_requests.size() << std::endl;

	auto start = std::chrono::high_resolution_clock::now();
	while (!context.chunk_requests.empty()) {
		

		ChunkRequest current = context.chunk_requests.front();
		context.chunk_requests.pop();
		glm::ivec2 chunkPos = current.position;

		if (current.flag == ALLOC) {
			//std::cout << "ALLOC\n";
			
			//Chunk request:			
			std::vector<float> tempbuffer;
			loadChunkFromFileToBuffer(context, tempbuffer, chunkPos);
			allocate_chunk(context, tempbuffer, chunkPos);
			std::vector<float> chunkBuffer;
			request_chunk_data(context, chunkBuffer, chunkPos);

			Chunk newChunk;
			newChunk.pos = chunkPos;
			newChunk.size = chunkBuffer.size();
			newChunk.aabbTree = std::make_unique<AABBNode>();

			//Physics:
			if(chunkPos.x >= 0 && chunkPos.x < 1024 && chunkPos.y >= 0 && chunkPos.y < 1024){
				std::vector<PhysicsTriangle> physicsTriangles;
				std::vector<BoundingBox> sceneObjects;

				for (int i = 0; i < chunkBuffer.size(); i += 33) {
					glm::vec3 v1 = glm::vec3(chunkBuffer[i], chunkBuffer[i + 1], chunkBuffer[i + 2]);
					glm::vec3 v2 = glm::vec3(chunkBuffer[11 + i], chunkBuffer[11 + i + 1], chunkBuffer[11 + i + 2]);
					glm::vec3 v3 = glm::vec3(chunkBuffer[22 + i], chunkBuffer[22 + i + 1], chunkBuffer[22 + i + 2]);
					glm::vec3 normal = glm::vec3(chunkBuffer[i + 8], chunkBuffer[i + 9], chunkBuffer[i + 10]);
					float color = chunkBuffer[i + 5];
					if(color != 1.1f) physicsTriangles.push_back({ v1, v2, v3, normal }); //1.1f for all plants
				}
				physTrianglesToBoxes(physicsTriangles, sceneObjects);
				constructAABBTree(sceneObjects, 0, sceneObjects.size() - 1, newChunk.aabbTree);
			}		

			bufferV3T2C3N3(chunkBuffer, newChunk.VAO, newChunk.VBO); //buffer to the GPU
			
			context.chunks.push_back(std::move(newChunk));

			


		}
		else if (current.flag == DEALLOC) {
			//std::cout << "DEALLOC\n";			

			deallocate_chunk(context, chunkPos);

			for (int i = 0; i < context.chunks.size(); i++) {
				glm::ivec2 pos = context.chunks[i].pos;

				if (pos == chunkPos) {
					glDeleteVertexArrays(1, &context.chunks[i].VAO);
					glDeleteBuffers(1, &context.chunks[i].VBO);					
					context.chunks.erase(context.chunks.begin() + i);					
					break;
				}

			}

		}
		
	}
	
	auto end = std::chrono::high_resolution_clock::now();
	auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);

	/*auto rest = 50000000 - duration.count();
	std::this_thread::sleep_for(std::chrono::nanoseconds(rest)); //Human perception test
	end = std::chrono::high_resolution_clock::now();
	duration = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);*/

	std::cout << "duration in queue: " << duration.count() << std::endl;

}

void updateChunkGridState(Context& context) {
	if (glfwGetTime() > context.chunkTimer + 1.0f) {
		
		updateChunkGrid(context);
		process_chunk_queue(context);

		context.chunkTimer = glfwGetTime();
	}
}

#endif