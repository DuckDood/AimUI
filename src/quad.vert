#version 300 es
precision mediump float;

layout (location = 0) in vec2 aPos;
layout (location = 1) in vec2 aCoord;

out vec2 eTexCoord;

uniform vec2 uPosition;
uniform vec2 uDimensions;

uniform float uAspectRatio;

void main() {
	vec2 aspectVector = vec2(1./uAspectRatio, 1);
	
	gl_Position = vec4(aPos * aspectVector * uDimensions * 0.5 + uPosition * aspectVector, 0., 1.);
	eTexCoord = aCoord;
}
