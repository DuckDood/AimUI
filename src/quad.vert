#version 300 es
precision mediump float;

layout (location = 0) in vec2 aPos;
layout (location = 1) in vec2 aCoord;

out vec2 eTexCoord;

uniform vec2 uPosition;
uniform vec2 uDimensions;

void main() {
	gl_Position = vec4(aPos * uDimensions * 0.5 + uPosition, 0., 1.);
	eTexCoord = aCoord;
}
