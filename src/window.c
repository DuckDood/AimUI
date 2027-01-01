#include <aim/window.h>

bool in_title_bar(float x, float y, aim_window window) {
	return (x > window.position_x - window.size_x/2 &&
	x < window.position_x + window.size_x/2 &&
	y > window.position_y + window.size_y/2 - window.title_size * 2 &&
	y < window.position_y + window.size_y/2);
}

void draw_window(GLuint shader, GLuint text_shader, aim_window window, float screen_width, float screen_height) {
	glUseProgram(shader);

	glUniform1f(glGetUniformLocation(shader, "uAspectRatio"), screen_width/screen_height);
	glUniform2f(glGetUniformLocation(shader, "uPosition"), window.position_x, window.position_y);
	glUniform2f(glGetUniformLocation(shader, "uDimensions"), window.size_x, window.size_y);

	glUniform1f(glGetUniformLocation(shader, "uTitlebarCutoff"), window.title_size);
	glUniform1i(glGetUniformLocation(shader, "uTitlebarDirection"), 1);


	glUniform4f(glGetUniformLocation(shader, "uBodyColor"), 0.2, 0.2, 0.2, 1);
	glUniform4f(glGetUniformLocation(shader, "uTitleColor"), 0.2, 0.2, 0.7, 1);


	glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
	draw_string(text_shader, window.title, 0, 0, window.position_x, window.position_y + window.size_y/2 - window.title_size/2 - 2/600., 600./8 * window.title_size/2 / 1.2, screen_width, screen_height);

	aim_widget widget;
	widget.type = AIM_WIDGET_TEXT;
	widget.text = "widget example 123";

	draw_string_bounds(text_shader, widget.text, 0, 0, window.position_x, window.position_y - window.title_size/2, 2, window.size_x - 0.05, window.size_y - window.title_size - 0.05, 0, screen_width, screen_height);
}
