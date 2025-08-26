#ifndef CHUNKBORDERLINES_H
#define CHUNKBORDERLINES_H

//CONTEXT VARIABLES:
//std::vector<float> borderVertices;
//unsigned int borderVerticesSize;
//unsigned int borderVAO;
//unsigned int borderVBO;
//Shader chunkborderShader;
//context.chunkborderShader = Shader("./src/shaders/chunkborderVertex.vs", "./src/shaders/chunkborderFragment.fs", true);

void meshBufferChunkBorderLines(Context& context){
	pushV3(context.borderVertices, glm::vec3(0,0,0));
	pushV3(context.borderVertices, glm::vec3(0,64,0));
	pushV3(context.borderVertices, glm::vec3(16,0,0));
	pushV3(context.borderVertices, glm::vec3(16,64,0));
	pushV3(context.borderVertices, glm::vec3(0,0,16));
	pushV3(context.borderVertices, glm::vec3(0,64,16));
	pushV3(context.borderVertices, glm::vec3(16,0,16));
	pushV3(context.borderVertices, glm::vec3(16,64,16));

	glGenVertexArrays(1, &context.borderVAO);
	glGenBuffers(1, &context.borderVBO);
	glBindVertexArray(context.borderVAO);
	glBindBuffer(GL_ARRAY_BUFFER, context.borderVBO);
	glBufferData(GL_ARRAY_BUFFER, context.borderVertices.size() * sizeof(float), context.borderVertices.data(), GL_STATIC_DRAW);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);
	glBindVertexArray(0);

	context.borderVerticesSize = context.borderVertices.size();
	context.borderVertices.clear();
}

void renderChunkBorderLines(Context& context){
	glUseProgram(context.chunkborderShader.ID);	
	glUniformMatrix4fv(glGetUniformLocation(context.chunkborderShader.ID, "projection"), 1, GL_FALSE, glm::value_ptr(context.projection));
	glUniformMatrix4fv(glGetUniformLocation(context.chunkborderShader.ID, "view"), 1, GL_FALSE, glm::value_ptr(context.view));
	glm::vec3 pos = context.camera.cameraPos;
	glUniform3f(glGetUniformLocation(context.chunkborderShader.ID, "pos"), pos.x, pos.y, pos.z);
	glBindVertexArray(context.borderVAO);
	glDrawArrays(GL_LINES, 0, context.borderVerticesSize / 3);
}

#endif