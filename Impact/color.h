#pragma once

class Color
{
public:
	unsigned char r;
	unsigned char g;
	unsigned char b;
	unsigned char a;

	Color()
	{
		this->r = 0;
		this->g = 0;
		this->b = 0;
		this->a = 255;
	}

	Color(int r, int g, int b)
	{
		this->r = r;
		this->g = g;
		this->b = b;
		this->a = 255;
	}

	Color(int r, int g, int b, int a)
	{
		this->r = r;
		this->g = g;
		this->b = b;
		this->a = a;
	}

	Color operator / (float div)
	{
		Color color = *this;
		color.r = color.r / div;
		color.g = color.g / div;
		color.b = color.b / div;
		return color;
	}

	Color& operator /= (float div)
	{
		Color& color = *this;
		color.r /= div;
		color.g /= div;
		color.b /= div;
		return color;
	}

	Color& operator *= (float coeff)
	{
		Color& color = *this;
		color.r *= coeff;
		color.g *= coeff;
		color.b *= coeff;
		return color;
	}

	Color CustomAlpha(float factor)
	{
		if (factor < 0.f) factor = 0.f;
		else if (factor > 1.f) factor = 1.f;
		return Color(r, g, b, 255.f * factor);
	}

	float fr()
	{
		return r / 255.f;
	}

	float fg()
	{
		return g / 255.f;
	}

	float fb()
	{
		return b / 255.f;
	}

	float fa()
	{
		return a / 255.f;
	}

	Color Invert()
	{
		return Color(255 - this->r, 255 - this->g, 255 - this->b, 255 - this->a);
	}
};

