#include <SDL3/SDL_video.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <glad/gl.h>

#include <aim/window.h>
#include <aim/text.h>

struct progstate {
	SDL_Window *window;
	SDL_GLContext context;

	float screen_width;
	float screen_height;

	GLuint quad_vao;

	GLuint text_shader;
	GLuint text_atlas;

	GLuint window_shader;

	aim_window test_win;

	bool holding;
	float holding_x;
	float holding_y;
	float hold_win_x;
	float hold_win_y;
};

GLuint ppm_to_texture(const char *ppm_path) {
	FILE *ppm_file = fopen(ppm_path, "r");

	fseek(ppm_file, 0, SEEK_END);
	int ppm_file_size = ftell(ppm_file);
	rewind(ppm_file);

	char *ppm_data = malloc(ppm_file_size + 1);

	fread(ppm_data, 1, ppm_file_size, ppm_file);
	ppm_data[ppm_file_size] = '\0';

	fclose(ppm_file);

	int width;
	int height;
	int data_start;
	

	
	sscanf(ppm_data, "P6%d%d%*d%n", &width, &height, &data_start); // ppm will always put whitespace here so you can just get all 3 digits easy

	GLuint texture;
	glGenTextures(1, &texture);
	glBindTexture(GL_TEXTURE_2D, texture);
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RED, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, ppm_data+data_start+1);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);


	free(ppm_data);
	return texture;
}

GLuint shader_program_from_paths(const char *vertex_shader, const char *fragment_shader) {
	FILE *vertex_file = fopen(vertex_shader, "r");

	fseek(vertex_file, 0, SEEK_END);
	int vertex_file_size = ftell(vertex_file);
	rewind(vertex_file);

	char *vertex_shader_source = malloc(vertex_file_size + 1);

	fread(vertex_shader_source, 1, vertex_file_size, vertex_file);
	vertex_shader_source[vertex_file_size] = '\0';

	fclose(vertex_file);

	FILE *fragment_file = fopen(fragment_shader, "r");

	fseek(fragment_file, 0, SEEK_END);
	int fragment_file_size = ftell(fragment_file);
	rewind(fragment_file);

	char *fragment_shader_source = malloc(fragment_file_size + 1);

	fread(fragment_shader_source, 1, fragment_file_size, fragment_file);
	fragment_shader_source[fragment_file_size] = '\0';

	fclose(fragment_file);

	GLuint vertex_shader_id = glCreateShader(GL_VERTEX_SHADER);
	GLuint fragment_shader_id = glCreateShader(GL_FRAGMENT_SHADER);

	int compile_status;
	char info_log[1024];

	glShaderSource(vertex_shader_id, 1, (const char **)&vertex_shader_source, NULL);
	glCompileShader(vertex_shader_id);

	glGetShaderiv(vertex_shader_id, GL_COMPILE_STATUS, &compile_status);
	if(!compile_status) {
		glGetShaderInfoLog(vertex_shader_id, 1024, NULL, info_log);
		fprintf(stderr, "Failed to compile vertex shader: %s\n", info_log);
		return 0;
	}

	glShaderSource(fragment_shader_id, 1, (const char **)&fragment_shader_source, NULL);
	glCompileShader(fragment_shader_id);

	glGetShaderiv(fragment_shader_id, GL_COMPILE_STATUS, &compile_status);
	if(!compile_status) {
		glGetShaderInfoLog(fragment_shader_id, 1024, NULL, info_log);
		fprintf(stderr, "Failed to compile fragment shader: %s\n", info_log);
		return 0;
	}

	GLuint shader_program = glCreateProgram();
	glAttachShader(shader_program, vertex_shader_id);
	glAttachShader(shader_program, fragment_shader_id);

	glLinkProgram(shader_program);

	return shader_program;
}

SDL_AppResult SDL_AppInit(void **appstate, int argc, char **argv) {
	*appstate = calloc(1, sizeof(struct progstate));
	struct progstate *state = *appstate;
	if(state == NULL) {
		fprintf(stderr, "Failed to allocate memory for program state\n");
		return SDL_APP_FAILURE;
	}

	if(!SDL_Init(SDL_INIT_VIDEO)) {
		fprintf(stderr, "Failed initialize SDL3: %s\n", SDL_GetError());
		return SDL_APP_FAILURE;
	}

	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);

	state->screen_width = 1800;
	state->screen_height = 600;
	state->window = SDL_CreateWindow("aim", state->screen_width, state->screen_height, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);
	if(state->window == NULL) {
		fprintf(stderr, "Failed to create SDL3 window: %s\n", SDL_GetError());
		return SDL_APP_FAILURE;
	}

	state->context = SDL_GL_CreateContext(state->window);
	if(state->context == NULL) {
		fprintf(stderr, "Failed to create SDL3 GL context: %s\n", SDL_GetError());
		return SDL_APP_FAILURE;
	}

	gladLoadGL(SDL_GL_GetProcAddress);

	glGenVertexArrays(1, &state->quad_vao);
	glBindVertexArray(state->quad_vao);

	GLuint quad_vbo;
	glGenBuffers(1, &quad_vbo);
	glBindBuffer(GL_ARRAY_BUFFER, quad_vbo);

	GLfloat quad_data[] = {
		-1,-1, 0,0,
		1,-1, 1,0,
		-1,1, 0,1,
		1,1, 1,1
	};

	glBufferData(GL_ARRAY_BUFFER, sizeof(quad_data), quad_data, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(GLfloat), (void*)(0 * sizeof(GLfloat)));
	glEnableVertexAttribArray(0);

	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(GLfloat), (void*)(2 * sizeof(GLfloat)));
	glEnableVertexAttribArray(1);
	glBindVertexArray(0);


	state->text_shader = shader_program_from_paths("src/quad.vert", "src/text.frag");
	state->text_atlas = ppm_to_texture("atlas.ppm");

	state->window_shader = shader_program_from_paths("src/quad.vert", "src/window.frag");

	state->test_win.position_x = 0;
	state->test_win.position_y = 0;
	state->test_win.size_x = 0.6;
	state->test_win.size_y = 0.6;
	state->test_win.title_size = 0.06;
	state->test_win.title = "TESTING WINDOW";

	state->holding = false;

	return SDL_APP_CONTINUE;

}

void SDL_AppQuit(void *appstate, SDL_AppResult result) {
	fflush(stderr);
	struct progstate *state = appstate;
	if(state == NULL) return;


	SDL_GL_DestroyContext(state->context);
	SDL_DestroyWindow(state->window);

	free(state);
	SDL_Quit();
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
	struct progstate *state = appstate;

	switch(event->type) {
		case SDL_EVENT_QUIT:
			return SDL_APP_SUCCESS;
			break;
		case SDL_EVENT_WINDOW_RESIZED:
			state->screen_width = event->window.data1;
			state->screen_height = event->window.data2;
			glViewport(0, 0, state->screen_width, state->screen_height);
			break;
		case SDL_EVENT_MOUSE_BUTTON_DOWN:
			{
				float mouse_x, mouse_y;
				SDL_GetMouseState(&mouse_x, &mouse_y);
				mouse_x /= state->screen_width;
				mouse_y /= state->screen_height;

				float aspect_ratio = state->screen_width / state->screen_height;

				mouse_x = (mouse_x * 2 - 1) * aspect_ratio;
				mouse_y = -(mouse_y * 2 - 1);

				if(in_title_bar(mouse_x, mouse_y, state->test_win)) {
					state->holding = true;
					state->holding_x = mouse_x;
					state->holding_y = mouse_y;
					state->hold_win_x = state->test_win.position_x;
					state->hold_win_y = state->test_win.position_y;
				}
			}
			break;
		case SDL_EVENT_MOUSE_BUTTON_UP:
			state->holding = false;
			break;
		case SDL_EVENT_MOUSE_MOTION:
			if(state->holding) {
				float mouse_x, mouse_y;
				SDL_GetMouseState(&mouse_x, &mouse_y);
				mouse_x /= state->screen_width;
				mouse_y /= state->screen_height;

				float aspect_ratio = state->screen_width / state->screen_height;

				mouse_x = (mouse_x * 2 - 1) * aspect_ratio;
				mouse_y = -(mouse_y * 2 - 1);

				state->test_win.position_x = state->hold_win_x + mouse_x - state->holding_x;
				state->test_win.position_y = state->hold_win_y + mouse_y - state->holding_y;

				if(state->test_win.position_y < -1 - state->test_win.size_y/2 + state->test_win.title_size) {
					state->test_win.position_y = -1 - state->test_win.size_y/2 + state->test_win.title_size;
				}
				if(state->test_win.position_y > 1 - state->test_win.size_y/2) {
					state->test_win.position_y = 1 - state->test_win.size_y/2;
				}
				if(state->test_win.position_x < aspect_ratio * (-1 + (1/aspect_ratio) * state->test_win.size_x/2)) {
					state->test_win.position_x = aspect_ratio * (-1 + (1/aspect_ratio) * state->test_win.size_y/2);
				}
				if(state->test_win.position_x > aspect_ratio * (1 - (1/aspect_ratio) * state->test_win.size_x/2)) {
					state->test_win.position_x = aspect_ratio * (1 - (1/aspect_ratio) * state->test_win.size_y/2);
				}
			}
			
			break;
	}

	return SDL_APP_CONTINUE;
}



SDL_AppResult SDL_AppIterate(void *appstate) {
	struct progstate *state = appstate;
	glClearColor(1, 0, 1, 1);
	glClear(GL_COLOR_BUFFER_BIT);


	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, state->text_atlas);
	glBindVertexArray(state->quad_vao);

	draw_string(state->text_shader, "Hello, world!\n0123456789\n\ni only have uppercase letters\nand the ! and , punctuation marks so far", 0, 0, 0, 0, 3, state->screen_width, state->screen_height);

	draw_window(state->window_shader, state->text_shader, state->test_win, state->screen_width, state->screen_height);

	SDL_GL_SwapWindow(state->window);
	return SDL_APP_CONTINUE;
}
