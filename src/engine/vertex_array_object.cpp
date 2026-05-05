#include "vertex_array_object.h"
#include "vertex_array_object.h"
#include <glad.h>

VertexArrayObject::VertexArrayObject()
{
	glGenVertexArrays(1, &m_Vao);
}

VertexArrayObject::~VertexArrayObject()
{
	unbind();
	glDeleteVertexArrays(1, &m_Vao);
}
void VertexArrayObject::bind()
{
	glBindVertexArray(m_Vao);
}
void VertexArrayObject::unbind()
{
	glBindVertexArray(0);
}

void VertexArrayObject::setAttributePointer(unsigned int index, unsigned int size, GLenum type, bool normalized, unsigned int stride, unsigned int offset)
{
    unsigned int glType = GLTypeSize(type);
	Attribute attribute(index, size, type, normalized, stride, offset);
	attributeLayout.push_back(attribute);

	glVertexAttribPointer(index, size, type, normalized, stride * sizeof(glType), (void*)(offset * sizeof(glType)));
	glEnableVertexAttribArray(attribute.index);
}

unsigned int VertexArrayObject::GLTypeSize(GLenum type)
{
    switch (type)
    {
    case GL_FLOAT:         return 4;
    case GL_UNSIGNED_INT:  return 4;
    case GL_INT:           return 4;
    case GL_UNSIGNED_BYTE: return 1;
    case GL_BYTE:          return 1;
    case GL_SHORT:         return 2;
    case GL_UNSIGNED_SHORT:return 2;
    case GL_DOUBLE:        return 8;
    }

    //TODO: Add assert
    return 0;
}
