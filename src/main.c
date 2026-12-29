#include <SDL3/SDL_video.h>
#include <stdio.h>
#include <stdlib.h>

#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

struct progstate {
	SDL_Window *window;
	SDL_GLContext context;
};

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

	state->window = SDL_CreateWindow("aim", 800, 600, SDL_WINDOW_OPENGL);
	if(state->window == NULL) {
		fprintf(stderr, "Failed to create SDL3 window: %s\n", SDL_GetError());
		return SDL_APP_FAILURE;
	}

	state->context = SDL_GL_CreateContext(state->window);
	if(state->context == NULL) {
		fprintf(stderr, "Failed to create SDL3 GL context: %s\n", SDL_GetError());
		return SDL_APP_FAILURE;
	}

	return SDL_APP_SUCCESS;

}

void SDL_AppQuit(void *appstate, SDL_AppResult result) {
	fflush(stderr);
	struct progstate *state = appstate;
	if(state == NULL) return;


	SDL_DestroyWindow(state->window);
	SDL_Quit();
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
	struct progstate *state = appstate;

	return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *appstate) {
	struct progstate *state = appstate;

	return SDL_APP_CONTINUE;
}
