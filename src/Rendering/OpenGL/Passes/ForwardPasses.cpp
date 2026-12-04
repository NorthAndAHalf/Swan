#include "ForwardPasses.h"
#include <glm/gtc/type_ptr.hpp>
#include <spdlog/spdlog.h>

void ForwardPass(Framebuffer& writeBuffer, const Mesh** meshBuffer, uint32_t meshCount, ShaderProgram& shader, const Camera* camera)
{
	glViewport(0, 0, writeBuffer.GetWidth(), writeBuffer.GetHeight());
	glEnable(GL_DEPTH_TEST);

	writeBuffer.Bind();
	shader.Use();

	int modelLoc = glGetUniformLocation(shader.GetID(), "model");
	int viewProjLoc = glGetUniformLocation(shader.GetID(), "viewProjection");
	glm::mat4 viewProjection = camera->GetVPMatrix();
	
	for (int i = 0; i < meshCount; i++) {
		const Mesh& mesh = *meshBuffer[i];
		for (int j = 0; j < mesh.GetSubmeshCount(); j++) {
			const Submesh& submesh = mesh.GetSubmeshArray()[j];

			glm::mat4 model = mesh.GetModelMatrix();

			glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
			glUniformMatrix4fv(viewProjLoc, 1, GL_FALSE, glm::value_ptr(viewProjection));

			glDrawElementsBaseVertex(
				GL_TRIANGLES,
				submesh.m_bufferLocation.indexCount,
				GL_UNSIGNED_INT,
				(void*)(uintptr_t)(submesh.m_bufferLocation.indexLocation * sizeof(uint32_t)),
				submesh.m_bufferLocation.vertexLocation
			);
		}
	}
	writeBuffer.Unbind();
}