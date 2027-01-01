#pragma once

enum AIM_WIDGET_TYPE {
	AIM_WIDGET_TEXT,
	AIM_WIDGET_COLOR,
};

typedef struct {
	union {
		struct {
			const char *text;
		};
		struct {
			float r;
			float g;
			float b;
			float a;
		};
	};
	enum AIM_WIDGET_TYPE type;
} aim_widget;
