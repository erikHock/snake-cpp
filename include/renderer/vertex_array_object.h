#pragma once

#include <glad.h>
#include <vector>

struct Attribute
{
	unsigned int index;
	unsigned int size;
	GLenum		 type;
	bool         isNormalized = false;
	unsigned int stride = 0; // Specifies the byte offset between consecutive generic vertex attributes 
	unsigned int offset = 0; // Specifies the byte offset of first component

	Attribute(unsigned int index, unsigned int size, GLenum type, bool normalized, unsigned int stride, unsigned int offset) :
		index(index),
		size(size),
		type(type),
		isNormalized(normalized),
		stride(stride),
		offset(offset)
	{}  
};

class VertexArrayObject
{
public:
	VertexArrayObject();
	~VertexArrayObject();

	void bind();
	void unbind();
	void setAttributePointer(unsigned int index, unsigned int size, GLenum type, bool normalized, unsigned int stride, unsigned int offset);

	std::vector<Attribute>& getAttributeLayout() { return attributeLayout; };

private:
	unsigned int GLTypeSize(GLenum type);
	
	unsigned int m_Vao;
	std::vector<Attribute> attributeLayout;
	
};