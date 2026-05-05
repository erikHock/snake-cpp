#pragma once


class Texture 
{
public:
	Texture();
	~Texture();

	void unbind();
	void bind(unsigned int slot);
	unsigned int getID() { return m_tex; };
	void setTexture(int& width, int& height, unsigned char* data, bool hasAlpha);


private:
	unsigned int m_tex;
};