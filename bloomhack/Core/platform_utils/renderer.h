#pragma once

#include "../../ImGui/imgui.h"
#include "../../ImGui/imgui_impl_dx9.h"
#include "../SDK.h"

enum FontSize 
{
	SMALL = 0,
	BIG = 1,
	EXTRASMALL = 2
};

class Font : public Singleton<Font>
{
public:
	ImFont* menu_font;
	void create_fonts();
	int font_size = 13.0f;
};

#define M_PI 3.14159265358979323846f

class ImDraw
{
public:
	float font_size = 14.f;
	ImDraw(IDirect3DDevice9* device)
	{
		_context = ImGui::CreateContext();
		_device = device;
		_texture = nullptr;
		_drawList = nullptr;
	}
	~ImDraw()
	{
		ImGui::DestroyContext(_context);
	}

	void CreateObjects(float scaling);
	void InvalidateObjects();
	void BeginRendering();
	void EndRendering();
	ImColor convert_color_to_imcolor(Color clr);
	ImVec4 convert_color_to_imvec4(Color clr);
	Vector2D GetTextSize(const char* text);
	void SetDropShadowAlpha(float value);
	void SetDropShadowAlpha(int value);
	void DrawString(int x, int y, int font_flags, Color clrColor, bool bCenter, std::string text, ...);
	void DrawFilledRect(int x, int y, int w, int h, Color clrColor, float rounding);
	void DrawRect(int x, int y, int w, int h, Color clrColor, float rounding, float thickness);
	void DrawLine(int x, int y, int x1, int y1, Color clrColor, float thickness);
	void Circle(Vector2D position, float points, float radius, Color color, float thickness);
	void DrawQuad(Vector2D a, Vector2D b, Vector2D c, Vector2D d, Color color, float thickness = 1.0f);
	void DrawQuadFilled(Vector2D a, Vector2D b, Vector2D c, Vector2D d, Color color);
	void DrawTriangle(Vector2D a, Vector2D b, Vector2D c, Color color, float thickness = 1.0f);
	void DrawTriangleFilled(Vector2D a, Vector2D b, Vector2D c, Color color);
	void DrawMulticolorFilledRect(Vector2D a, Vector2D b, Color col_upr_left, Color col_upr_right, Color col_bot_right, Color col_bot_left);
	void FilledCircle(Vector2D position, float points, float radius, Color color);

private:
	ImDrawData* GetDrawData()
	{
		if (!_drawList->VtxBuffer.empty())
		{
			_drawData.Valid = true;
			_drawData.CmdLists = &_drawList;
			_drawData.CmdListsCount = 1;
			_drawData.TotalVtxCount = _drawList->VtxBuffer.Size;
			_drawData.TotalIdxCount = _drawList->IdxBuffer.Size;
		}
		return &_drawData;
	};

	IDirect3DDevice9*   _device;
	IDirect3DTexture9*  _texture;
	ImGuiContext*       _context;
	ImDrawList*         _drawList;
	ImDrawData          _drawData;
	ImFontAtlas         _fonts;
	int                 dropshadow_alpha = 255;
};

extern std::unique_ptr<ImDraw> renderer;

