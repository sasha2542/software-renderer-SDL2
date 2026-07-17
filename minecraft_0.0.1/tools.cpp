#include "tools.h"

namespace GL_TOOLS {

	unsigned strLen(const char* str) {

		if (!str) { return 0; }
		unsigned long long* lPStr = (unsigned long long*) str;
		unsigned long long lStr = *lPStr;
		unsigned count = 0;

		while (1) {

			if (!(lStr & 0xff)) {
				return count;
			}
			if (!(lStr & 0xff00)) {
				return count + 1;
			}
			if (!(lStr & 0xff0000)) {
				return count + 2;
			}
			if (!(lStr & 0xff000000)) {
				return count + 3;
			}
			if (!(lStr & 0xff00000000)) {
				return count + 4;
			}
			if (!(lStr & 0xff0000000000)) {
				return count + 5;
			}
			if (!(lStr & 0xff000000000000)) {
				return count + 6;
			}
			if (!(lStr & 0xff00000000000000)) {
				return count + 7;
			}
			++lPStr; lStr = *lPStr; count += 8;

		}


	}

	char* subStr(const char* str, unsigned indx0, unsigned indx1) {

		unsigned len = indx1 - indx0 + 1;

		if (strLen(str)) {

			char* nStr = (char*)std::malloc(len + 1);
			nStr[len] = 0;
			std::memcpy(nStr, str + indx0, len);

			return nStr;

		}

		return 0;

	}

	unsigned countStrDiv(const char* str, char sym) {

		bool point0 = 0; unsigned len = strLen(str), count = 0;

		while (len--) {
			if (str[len] != sym) {
				point0 = true;
			}
			else {
				if (point0) {
					++count; point0 = false;
				}
			}
		}
		if (point0) {
			return count + 1;
		}
		return count;

	}


	char** divStr(const char* str, char sym) {

		unsigned long long len = strLen(str);
		if (len == 0 || str == 0 || (len == 1 && *str == sym)) { return 0; }

		const char* point = str;
		len = countStrDiv(str, sym);
		char** result = (char**)std::malloc(sizeof(char*) * (len + 1));
		result[len] = 0;
		str = 0;
		len = (unsigned long long) result;

		while (*point) {

			if (*point != sym) {

				if (str == 0) {

					str = point;

				}

				++point;
				continue;

			}

			if (str != 0) {

				*result = subStr(str, 0, point - str - 1);
				++result; str = 0;

			}
			++point;
		}

		if (str) {

			*result = subStr(str, 0, point - str - 1);

		}

		return (char**)len;

	}

	unsigned strArrSize(char** arr) {

		if (arr == 0) { return 0; }
		char** p = arr;
		while (*arr++) {}
		return arr - p - 1;

	}

	void freeStrArr(char** arr) {

		if (arr) {

			char** begin = arr;
			while (*arr != 0) {
				std::free(*arr++);
			}
			if (*arr) { std::free(*arr); }
			std::free(begin);

		}
	}

	float strToFloat(const char* str) {

		bool		sign = 0;
		const char* end = str + strLen(str);
		if (!str || *str == '\n' || *str == 0) { return 0; }
		if (*--end != '\n') { ++end; }
		float		res = 0, e = 1;
		if (*str == '-') {
			sign = 1; ++str;
		}
		while (end-- > str) {
			if (*end == '.') {
				res /= e; e = 1; continue;
			}
			res += ((float)*end - 48) * e; e *= 10;
		}
		return sign ? -res : res;
	}

}