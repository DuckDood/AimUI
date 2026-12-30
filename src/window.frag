#version 300 es
precision mediump float;

out vec4 FragColor;

in vec2 eTexCoord;
in vec2 eDimensions;

uniform float uTitlebarCutoff;
uniform int uTitlebarDirection;


uniform vec2 uDimensions;
uniform vec4 uBodyColor;
uniform vec4 uTitleColor;

void main() {
	bool inTitlebar;
	float titlebarCutoffUV = uTitlebarCutoff / uDimensions[uTitlebarDirection % 2];
	if(uTitlebarDirection < 2) {
		inTitlebar = 1.-eTexCoord[uTitlebarDirection] < titlebarCutoffUV;
	} else {
		inTitlebar = eTexCoord[uTitlebarDirection-2] < titlebarCutoffUV;
	}
	FragColor = inTitlebar? uTitleColor : uBodyColor;
}
