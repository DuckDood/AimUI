#include <aim/text.h>
#include <ctype.h>

static void get_string_info(const char *string, int *line_lengths, int line_lengths_size, int *max_line_length, int *lines) {
	*max_line_length = 0;
	int this_line_length = 0;
	
	*lines = 0;

	string--;
	do {
		string++;
		this_line_length++;
		if(*string == '\n' || *string == '\0') {
			if(*string == '\0') this_line_length--;
			if(*lines < line_lengths_size) {
				line_lengths[*lines] = this_line_length;
			}
			if(this_line_length > *max_line_length) {
				*max_line_length = this_line_length;
			}
			(*lines)++;
			this_line_length = 0;
		}
	} while(*string);
}

void write_character_at_pos(GLuint shader, char c, float x, float y, float offset_x, float offset_y, float scale, float screen_width, float screen_height) {
	glUseProgram(shader);

	float ndc_dimension_x = 6 / screen_width * scale * 2 * (screen_width/screen_height);
	float ndc_dimension_y = 8 / screen_height * scale * 2;

	glUniform1f(glGetUniformLocation(shader, "uAspectRatio"), screen_width/screen_height);

	glUniform4f(glGetUniformLocation(shader, "uColor"), 1, 1, 1, 1);

	glUniform2f(glGetUniformLocation(shader, "uPosition"), ndc_dimension_x * x + offset_x, ndc_dimension_y * y + offset_y);
	glUniform2f(glGetUniformLocation(shader, "uDimensions"), ndc_dimension_x, ndc_dimension_y);


	int index;
	if(isalpha(c)) {
		index = toupper(c) - 65;
	} else if (isdigit(c)) {
		index = c - 22;
	} else {
		switch(c) {
			case ' ':
				index = 36;
				break;
			case '!':
				index = 37;
				break;
			case ',':
				index = 38;
				break;
		}
	}

	glUniform2f(glGetUniformLocation(shader, "uStartingUV"), 6 * index / 234., 1);



	glUniform2f(glGetUniformLocation(shader, "uDimensionsUV"), 6 / 234.,-1);
	glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
}

void draw_string(GLuint shader, const char *string, int x, int y, float offset_x, float offset_y, float scale, float screen_width, float screen_height) {
	int line_lengths[16];
	int max_line_length;
	int lines;
	get_string_info(string, line_lengths, 16, &max_line_length, &lines);

	int line_top = 0;
	int orig_x = x;
	for(int i = 0; string[i]; ++i) {
		if(string[i] == '\n') {
			y--;
			x = orig_x;
			line_top++;
			continue;
		}
		write_character_at_pos(shader, string[i], x - (line_lengths[line_top]-1)/2., y, offset_x, offset_y, scale, screen_width, screen_height);
		x++;
	}
}

void draw_string_bounds(GLuint shader, const char *string, int x, int y, float offset_x, float offset_y, float max_scale, float bound_x, float bound_y, int alignment, float screen_width, float screen_height) {
	int line_lengths[16];
	int max_line_length;
	int lines;
	get_string_info(string, line_lengths, 16, &max_line_length, &lines);

	float line_length_world = max_line_length * 6/screen_width * 2 * (screen_width/screen_height);
	float line_height_world = (lines) * 8/screen_height * 2;

	float scale_x = bound_x / line_length_world;
	float scale_y = bound_y / line_height_world;
	float scale = scale_x < scale_y? scale_x : scale_y;
	scale = scale > max_scale? max_scale : scale;



	int line = 0;
	int orig_x = x;
	for(int i = 0; string[i]; ++i) {
		if(string[i] == '\n') {
			y--;
			x = orig_x;
			line++;
			continue;
		}
		write_character_at_pos(shader, string[i], x, y, offset_x-bound_x/2 + 6./screen_width*scale, offset_y + bound_y/2 - 8./screen_height * scale, scale, screen_width, screen_height);
		x++;
	}
}
