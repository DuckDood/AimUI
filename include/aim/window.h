#pragma once
#include <stdbool.h>
#include <aim/text.h>
#include <aim/widget.h>

typedef struct {
	float position_x;
	float position_y;

	float size_x;
	float size_y;

	float title_size;

	char *title;
} aim_window;

bool in_title_bar(float x, float y, aim_window window);

void draw_window(GLuint shader, GLuint text_shader, aim_window window, float screen_width, float screen_height);
