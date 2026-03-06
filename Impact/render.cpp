#include "hacks.h"
#include "Interfaces.h"

void render::draw_text(Vector3 pos, char* text, Color color, int font) {
	size_t origsize = strlen(text) + 1;
	const size_t newsize = 100;
	size_t convertedChars = 0;
	wchar_t wcstring[newsize];
	mbstowcs_s(&convertedChars, wcstring, origsize, text, _TRUNCATE);

	I::Surface->DrawSetTextFont(font);

	I::Surface->DrawSetTextColor(color);
	I::Surface->DrawSetTextPos(pos.x, pos.y);
	I::Surface->DrawPrintText(wcstring, wcslen(wcstring));
}

void render::draw_polygon(Vertex_t* verts, Color color, int count) {
	static int Texture = I::Surface->CreateNewTextureID(true); //need to make a texture with procedural true
	unsigned char buffer[4] = { 255, 255, 255, 255 };//{ color.r(), color.g(), color.b(), color.a() };

	if (!I::Surface->IsTextureIDValid(Texture))
		Texture = I::Surface->CreateNewTextureID(true);

	//I::Surface->DrawSetTextureRGBA(Texture, buffer, 1, 1); //Texture, char array of texture, width, height
	I::Surface->DrawSetColor(color); // keep this full color and opacity use the RGBA @top to set values.
	I::Surface->DrawSetTexture(Texture); // bind texture

	I::Surface->DrawTexturedPolygon(count, verts);
}

bool render::world2screen(Vector3 vOrigin, Vector3 &vScreen)
{
	VMatrix matrix = I::Engine->WorldToScreenMatrix();

	int ScrW, ScrH;
	I::Engine->GetScreenSize(ScrW, ScrH);

	float w = matrix[3][0] * vOrigin[0] + matrix[3][1] * vOrigin[1] + matrix[3][2] * vOrigin[2] + matrix[3][3];
	if (w > 0)
	{
		float inverseWidth = 1 / w;
		vScreen.x = (ScrW / 2) + (0.5 * ((matrix[0][0] * vOrigin[0] + matrix[0][1] * vOrigin[1] + matrix[0][2] * vOrigin[2] + matrix[0][3]) * inverseWidth) * ScrW + 0.5);
		vScreen.y = (ScrH / 2) - (0.5 * ((matrix[1][0] * vOrigin[0] + matrix[1][1] * vOrigin[1] + matrix[1][2] * vOrigin[2] + matrix[1][3]) * inverseWidth) * ScrH + 0.5);
		vScreen.z = 0;
		return true;
	}
	return false;
}