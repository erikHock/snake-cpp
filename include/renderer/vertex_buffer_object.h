#pragma once

#include <glad.h>

class VertexBufferObject
{
public:
	VertexBufferObject();
	~VertexBufferObject();
	
	void bind() const;
	void unbind() const;
	void setData(unsigned int count, const void* data, bool dynamic);
	unsigned int getVbo() { return m_Vbo; };

private:
	unsigned int m_Vbo;
};