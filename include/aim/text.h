#pragma once
#include <glad/gl.h>

void write_character_at_pos(GLuint shader, char c, float x, float y, float offset_x, float offset_y, float scale);

void draw_string(GLuint shader, const char *string, int x, int y, float offset_x, float offset_y, float scale);

void draw_string_bounds(GLuint shader, const char *string, int x, int y, float offset_x, float offset_y, float max_scale, float bound_x, float bound_y, int alignment);
