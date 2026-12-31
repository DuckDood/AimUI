#version 300 es
precision mediump float;

out vec4 FragColor;

in vec2 eTexCoord;

uniform vec2 uStartingUV;
uniform vec2 uDimensionsUV;

uniform sampler2D atlas;

uniform vec4 uColor;

void main() {
	if(texture(atlas, eTexCoord * uDimensionsUV + uStartingUV).x > 0.5) discard;
	FragColor = uColor;
}
