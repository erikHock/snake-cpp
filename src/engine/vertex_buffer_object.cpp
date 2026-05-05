#include "vertex_buffer_object.h"
#include <glad.h>

VertexBufferObject::VertexBufferObject()
{
	glGenBuffers(1, &m_Vbo);
}

VertexBufferObject::~VertexBufferObject()
{
	unbind();
	glDeleteBuffers(1, &m_Vbo);
}

void VertexBufferObject::bind() const
{
	glBindBuffer(GL_ARRAY_BUFFER, m_Vbo);
}

void VertexBufferObject::unbind() const
{
	glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void VertexBufferObject::setData(unsigned int count, const void* data, bool dynamic)
{
	bind();
	glBufferData(GL_ARRAY_BUFFER, count * sizeof(float), data, dynamic ? GL_DYNAMIC_DRAW : GL_STATIC_DRAW);
}
