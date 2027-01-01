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

float column_to_offset(float column, float scale, float screen_width, float screen_height) {
	return column * (6 / screen_width * scale * 2 * (screen_width/screen_height));
}

float row_to_offset(float row, float scale, float screen_width, float screen_height) {
	return row * (8 / screen_height * scale * 2);
}

static void get_character_uniforms(char c, float scale, float screen_width, float screen_height,
		float *dimension_x, float *dimension_y,
		float *starting_uv_x, float *starting_uv_y,
		float *uv_x, float *uv_y
		) {
	float ndc_dimension_x = 6 / screen_width * scale * 2 * (screen_width/screen_height);
	float ndc_dimension_y = 8 / screen_height * scale * 2;

	*dimension_x = ndc_dimension_x;
	*dimension_y = ndc_dimension_y;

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

	*starting_uv_x = 6 * index / 234.;
	*starting_uv_y = 1;

	*uv_x = 6 / 234.;
	*uv_y = -1;
}

static void set_character_uniforms(GLuint shader, char c, float scale, float screen_width, float screen_height) {
	float ndc_dimension_x;
	float ndc_dimension_y;

	float uv_start_x;
	float uv_start_y;

	float uv_dimension_x;
	float uv_dimension_y;

	get_character_uniforms(c, scale, screen_width, screen_height,
			&ndc_dimension_x, &ndc_dimension_y,
			&uv_start_x, &uv_start_y,
			&uv_dimension_x, &uv_dimension_y
			);


	glUniform2f(glGetUniformLocation(shader, "uDimensions"), ndc_dimension_x, ndc_dimension_y);

	glUniform2f(glGetUniformLocation(shader, "uStartingUV"), uv_start_x, uv_start_y);

	glUniform2f(glGetUniformLocation(shader, "uDimensionsUV"), uv_dimension_x, uv_dimension_y);
}

void draw_string(GLuint shader, const char *string, float offset_x, float offset_y, float scale, float screen_width, float screen_height) {
	int line_lengths[16];
	int max_line_length;
	int lines;
	get_string_info(string, line_lengths, 16, &max_line_length, &lines);

	int line_top = 0;
	int x = 0;
	int y = 0;

	glUseProgram(shader);
	glUniform1f(glGetUniformLocation(shader, "uAspectRatio"), screen_width/screen_height);

	glUniform4f(glGetUniformLocation(shader, "uColor"), 1, 1, 1, 1);


	for(int i = 0; string[i]; ++i) {
		if(string[i] == '\n') {
			y--;
			x = 0;
			line_top++;
			continue;
		}
		set_character_uniforms(shader, string[i], scale, screen_width, screen_height);
		glUniform2f(glGetUniformLocation(shader, "uPosition"), column_to_offset((x - (line_lengths[line_top]-1)/2.), scale, screen_width, screen_height) + offset_x, row_to_offset(y, scale, screen_width, screen_height) + offset_y);
		glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
		x++;
	}
}

void draw_string_bounds(GLuint shader, const char *string, float offset_x, float offset_y, float max_scale, float bound_x, float bound_y, int alignment, float screen_width, float screen_height) {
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

	bound_x -= 6/screen_width * 2 * (screen_width/screen_height) * scale;
	bound_y -= 8/screen_height * 2 * scale;// * (screen_width/screen_height);

	int line = 0;
	int x = 0;
	int y = 0;

	glUseProgram(shader);
	glUniform1f(glGetUniformLocation(shader, "uAspectRatio"), screen_width/screen_height);

	glUniform4f(glGetUniformLocation(shader, "uColor"), 1, 1, 1, 1);

	float ndc_dimension_x;
	float ndc_dimension_y;

	float uv_start_x;
	float uv_start_y;

	float uv_dimension_x;
	float uv_dimension_y;

	for(int i = 0; string[i]; ++i) {
		if(string[i] == '\n') {
			y--;
			x = 0;
			line++;
			continue;
		}
		get_character_uniforms(string[i], scale, screen_width, screen_height,
				&ndc_dimension_x, &ndc_dimension_y,
				&uv_start_x, &uv_start_y,
				&uv_dimension_x, &uv_dimension_y
				);


		set_character_uniforms(shader, string[i], scale, screen_width, screen_height);
		glUniform2f(glGetUniformLocation(shader, "uPosition"), column_to_offset(x, scale, screen_width, screen_height) + offset_x - bound_x/2, row_to_offset(y, scale, screen_width, screen_height) + offset_y + bound_y/2);
		glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
		x++;
	}
}
