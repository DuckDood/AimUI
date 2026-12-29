#version 300 es
precision mediump float;

out vec4 FragColor;

in vec2 eTexCoord;

uniform vec2 uStartingUV;
uniform vec2 uDimensionsUV;

void main() {
	FragColor = vec4(eTexCoord * uDimensionsUV + uStartingUV, 0., 1.);
}
