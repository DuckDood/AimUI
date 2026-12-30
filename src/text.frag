#version 300 es
precision mediump float;

out vec4 FragColor;

in vec2 eTexCoord;

uniform vec2 uStartingUV;
uniform vec2 uDimensionsUV;

uniform sampler2D atlas;

void main() {
	vec3 col = texture(atlas, eTexCoord * uDimensionsUV + uStartingUV).xyz;
	//FragColor = vec4(eTexCoord * uDimensionsUV + uStartingUV, 0., 1.);
	FragColor = vec4(col, 1.);
}
