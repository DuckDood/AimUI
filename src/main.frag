#version 300 es
precision mediump float;

out vec4 FragColor;

in vec2 eTexCoord;

void main() {
	FragColor = vec4(eTexCoord, 0., 1.);
}
