/**
 * The BLOOM Project
 * @maintainers mistine, bean07, fsnaix
 * @project_started 5/2/2018
 * @discord https://discord.gg/bloomify
 */

#pragma once
#include "SDK.h"
#include "Draw.h"
#include "Utilities.h"
class ColorLine
{
public:
	ColorLine() {}

	ColorLine(std::string text, Color color = Color(255, 255, 255))
	{
		texts.push_back(text);
		colors.push_back(color);
	}

	void PushBack(std::string text, Color color = Color(255, 255, 255))
	{
		texts.push_back(text);
		colors.push_back(color);
	}

	void PushFront(std::string text, Color color = Color(255, 255, 255))
	{
		texts.insert(texts.begin(), text);
		colors.insert(colors.begin(), color);
	}

	void ChangeAlpha(int alpha)
	{
		m_alpha = alpha;
		for (auto& color : colors)
			color = Color(color.r(), color.g(), color.b(), alpha);
	}
	int GetAlpha()
	{
		return m_alpha;
	}
	void Draw(int x, int y);

	std::string Text()
	{
		std::string text;
		for (const auto string : texts)
			text += string;

		return text;
	}

private:
	int m_alpha = 255;
	std::vector<std::string> texts;
	std::vector<Color> colors;
};

class InGameLogger
{
public:
	struct Log
	{
		Log()
		{
			time = 5.f;
		}

		Log(std::string text, Color color)
		{
			color_line = ColorLine(text, color);
			time = 5.f;
		}

		ColorLine color_line;
		float time;
	};

public:
	void Do();

	void AddToLog(Log log);
			
	Log PrepareLog(Color color, std::string text, ...)
	{
		Log log;

		std::string buffer; int length = 0; va_list va;
		if (text.empty()) return log;
		va_start(va, text);
		length = std::vsnprintf(nullptr, 0, text.c_str(), va);
		if (length < 0)
		{
			va_end(va);
			return log;
		}
		buffer.resize(length);
		std::vsnprintf(&buffer[0], length + 1, text.c_str(), va);
		va_end(va);

		log.color_line = ColorLine(buffer, color);
		log.time = text_time;

		return log;
	}

private:
	std::vector<Log> log_queue;

private:
	const float text_time = 5.f;
	const float text_fade_in_time = 0.3f;
	const float text_fade_out_time = 0.2f;

	const int max_lines_at_once = 10;

	const int ideal_height = 5;
	const int ideal_width = 5;

	const int slide_in_distance = 20;
	const int slide_out_distance = 20;
	const float slide_out_speed = 0.2f;
};

extern InGameLogger EventLog;
