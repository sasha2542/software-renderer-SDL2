#ifndef TOOLS_H
#define TOOLS_H
#include <xmmintrin.h>
#include <memory>

namespace GL_TOOLS {

	unsigned strLen(const char* str);

	char* subStr(const char* str, unsigned indx0, unsigned indx1);

	unsigned countStrDiv(const char* str, char sym);


	char** divStr(const char* str, char sym);

	unsigned strArrSize(char** arr);

	void freeStrArr(char** arr);

	float strToFloat(const char* str);

}

#endif