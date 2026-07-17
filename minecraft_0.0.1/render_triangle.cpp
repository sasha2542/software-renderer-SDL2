#include "render_triangle.h"
#include "screen.h"
#include "struct_triangle.h"
#include <iostream>
#include "texture.h"

// ƒќЅј¬»“№ ѕ–ќ¬≈– ” Ќј ЅЋ»«ќ—“№ «Ќјћ≈Ќј“≈Ћя     Ќ”Ћё. 
// ƒЋя “ј ќ√ќ —Ћ”„јя Ќ≈ ¬џѕќЋЌя“№ »Ќ“≈–ѕќЋя÷»»

namespace GL{

	inline void showV128(__m128 v) {

		alignas(16) float vf[4];
		_mm_store_ps(vf, v);

		std::cout << " Vector128 : " << vf[0] << " ; " << vf[1] << " ; " << vf[2] << " ; " << vf[3] << std::endl;

	}

	float inline wrap(float value) {

		return value - floorf(value);

	}

	__m128 _mm_floor_ps_sse2(__m128 v) {
		// 1. ”сечение до целого (в сторону нул€)
		
		__m128i trunc = _mm_cvttps_epi32(v);
		__m128 truncated = _mm_cvtepi32_ps(trunc);

		// 2.  оррекци€ дл€ отрицательных чисел:
		// ≈сли исходное значение меньше усеченного (только дл€ отрицательных), вычитаем 1
		__m128 mask = _mm_cmplt_ps(v, truncated);
		__m128 adjust = _mm_and_ps(mask, _mm_set1_ps(1.0f));

		return _mm_sub_ps(truncated, adjust);
	}

	__m128 wrap128(__m128 v) {

		return _mm_sub_ps(v, _mm_floor_ps_sse2(v));

	}

	

	inline void _renderTriangle128(GL::Screen* screen, GL::Triangle* triangle, Texture* texture) {

		//std::cout << std::endl << "render_t : " << std::endl;


		float* coordsf = (*(*triangle).v0).data4f;

		float* attrsf = (*(*triangle).attr_0).data4f;

		__m128
			buffer128_0, buffer128_1, buffer128_2,

	
			invW0 = _mm_load1_ps(attrsf + 3),
			invW1 = _mm_load1_ps(attrsf + 7),
			invW2 = _mm_load1_ps(attrsf + 11);
		
		attrsf[3] = coordsf[2];
		attrsf[7] = coordsf[6];
		attrsf[11] = coordsf[10];

		__m128
			attr0 = _mm_load_ps(attrsf),
			attr1 = _mm_load_ps(attrsf + 4),
			attr2 = _mm_load_ps(attrsf + 8);


		// —ќ–“»–ќ¬ ј ¬≈–Ў»Ќ “–≈”√ќЋ№Ќ» ј ƒЋя јЋ√ќ–»“ћј «ј –ј— » “–≈”√ќЋ№Ќ »ј √ќ–»«ќЌ“јЋ№Ќќ… Ћ»Ќ»≈… 

		if (coordsf[1] > coordsf[9]) {

			buffer128_0 = _mm_load_ps(coordsf);

			buffer128_1 = attr0;
			buffer128_2 = invW0;

			_mm_store_ps(coordsf, _mm_load_ps(coordsf + 8));
			_mm_store_ps(coordsf + 8, buffer128_0);

			attr0 = attr2;
			attr2 = buffer128_1;

			invW0 = invW2;
			invW2 = buffer128_2;


		}

		// y0 > y1 - swap

		if (coordsf[1] > coordsf[5]) {

			buffer128_0 = _mm_load_ps(coordsf);

			buffer128_1 = attr0;
			buffer128_2 = invW0;

			_mm_store_ps(coordsf, _mm_load_ps(coordsf + 4));
			_mm_store_ps(coordsf + 4, buffer128_0);

			attr0 = attr1;
			attr1 = buffer128_1;

			invW0 = invW1;
			invW1 = buffer128_2;

		}

		// y1 > y2 - swap

		if (coordsf[5] > coordsf[9]) {

			buffer128_0 = _mm_load_ps(coordsf + 4);

			buffer128_1 = attr1;
			buffer128_2 = invW1;

			_mm_store_ps(coordsf + 4, _mm_load_ps(coordsf + 8));
			_mm_store_ps(coordsf + 8, buffer128_0);

			attr1 = attr2;
			attr2 = buffer128_1;

			invW1 = invW2;
			invW2 = buffer128_2;

		}

		// перевод в экранные координаты. формула :  (v + 1)(wind_size - 1)/2

		float
			ibuff0 = ((*screen).width - 1) * 0.5f,
			x0 = (coordsf[0] + 1) * ibuff0,
			x1 = (coordsf[4] + 1) * ibuff0,
			x2 = (coordsf[8] + 1) * ibuff0;

		ibuff0 = ((*screen).height - 1) * 0.5f;

		int
			y0 = (coordsf[1] + 1) * ibuff0,
			y1 = (coordsf[5] + 1) * ibuff0,
			y2 = (coordsf[9] + 1) * ibuff0;

		//std::cout << x0 << " ; " << y0 << std::endl << x1 << " ; " << y1 << std::endl << x2 << " ; " << y2 << std::endl;
	
		 int
			screenWidth = (*screen).width,
			screenHeight = (*screen).height,
			textureWidth = (*texture).width,
			textureHeight = (*texture).height,
			log2_width = (*texture).log2_width;
			//g2_height = (*texture).log2_height;

		unsigned
			* screenPixels = (*screen).pixels + y0 * screenWidth,
			* tPixels = (*texture).pixels;

		__m128 widthHeight128 = _mm_setr_ps(textureWidth, textureHeight, 1, 1);
		__m128i textureWidthMask128i = _mm_setr_epi32(1, textureWidth, 1, 1);


		float* zBuffer = (*screen).zBuffer + y0 * screenWidth;


		//unsigned* screenPixels = (*screen).pixels;

		//drawing first half of triangle









		float
			buffer32_0, buffer32_1;

		if (y0 != y1) {

			buffer32_0 = 1.f / (y1 - y0);
			buffer32_1 = 1.f / (y2 - y0);

			//float invY_s = 1.f / (y1 - y0);
			//float invY_e = 1.f / (y2 - y0);

			float

				dx_start_firstHalf = (x1 - x0) * buffer32_0,
				dx_end_firstHalf = (x2 - x0) * buffer32_1;

			buffer128_0 = _mm_set1_ps(buffer32_0);
			buffer128_1 = _mm_set1_ps(buffer32_1);


			__m128
				dAttr_start_firstHalf = _mm_mul_ps(_mm_sub_ps(attr1, attr0), buffer128_0),
				dAttr_end_firstHalf = _mm_mul_ps(_mm_sub_ps(attr2, attr0), buffer128_1),
				dInvW_start_firstHalf = _mm_mul_ps(_mm_sub_ps(invW1, invW0), buffer128_0),
				dInvW_end_firstHalf = _mm_mul_ps(_mm_sub_ps(invW2, invW0), buffer128_1);


			if (dx_start_firstHalf > dx_end_firstHalf) {

				//buffer32_1 = invY_s;

				buffer32_0 = dx_start_firstHalf;
				buffer128_0 = dAttr_start_firstHalf;
				buffer128_1 = dInvW_start_firstHalf;

				dx_start_firstHalf = dx_end_firstHalf;
				dAttr_start_firstHalf = dAttr_end_firstHalf;
				dInvW_start_firstHalf = dInvW_end_firstHalf;

				//invY_s = invY_e;

				dx_end_firstHalf = buffer32_0;
				dAttr_end_firstHalf = buffer128_0;
				dInvW_end_firstHalf = buffer128_1;

				//invY_e = invY_s;

			}

			// ƒЋя »Ќ“≈–ѕќЋя÷»» ћ≈∆ƒ” –≈Ѕ–јћ»

			float x_start = x0, x_end = x0;

			__m128
				attr_start = attr0,
				invW_start = invW0,

				// дл€ горизонтальной интерпол€ции между x_start и x_end

				attr_h,
				dAttr_h = _mm_mul_ps(_mm_sub_ps(dAttr_end_firstHalf, dAttr_start_firstHalf), _mm_set1_ps(1.f / (dx_end_firstHalf - dx_start_firstHalf))),
				invW_h,
				dInvW_h = _mm_mul_ps(_mm_sub_ps(dInvW_end_firstHalf, dInvW_start_firstHalf), _mm_set1_ps(1.f / (dx_end_firstHalf - dx_start_firstHalf))),

				// буффер дл€ восстановленных атрибутов. 

				attr_restored;

			for (int y = y0; y < y1; y++) {

				int x = x_start;

				_mm_prefetch((char*)(zBuffer + screenWidth + x), _MM_HINT_T0);

				attr_h = attr_start;
				invW_h = invW_start;

				for (int end = x_end; x <= end; x++) {
					
					attr_restored = _mm_div_ps(attr_h, invW_h);

					float currentZ = _mm_cvtss_f32(_mm_shuffle_ps(attr_restored, attr_restored, _MM_SHUFFLE(3, 3, 3, 3)));

					if (zBuffer[x] > currentZ) {

						zBuffer[x] = currentZ;

						__m128 wrapAttrH = _mm_mul_ps(wrap128(attr_restored), widthHeight128);

						__m128i wrapAttrH_epi32 = _mm_cvttps_epi32(wrapAttrH);

						int index = _mm_cvtsi128_si32( _mm_add_epi32(wrapAttrH_epi32, _mm_slli_epi32( _mm_shuffle_epi32(wrapAttrH_epi32, _MM_SHUFFLE(1, 1, 1, 1)), log2_width)	) );

						screenPixels[x] = tPixels[index];

					}

					attr_h = _mm_add_ps(attr_h, dAttr_h);
					invW_h = _mm_add_ps(invW_h, dInvW_h);
				
				}


				attr_start = _mm_add_ps(attr_start, dAttr_start_firstHalf);
				invW_start = _mm_add_ps(invW_start, dInvW_start_firstHalf);

				x_start += dx_start_firstHalf;
				x_end += dx_end_firstHalf;
				
				screenPixels += screenWidth;
				zBuffer += screenWidth;

			}

		}



		//drawing second half of triangle
		if (y2 != y1) {

			float
				buffer32_0 = float(y1 - y0) / float(y2 - y0),
				x_end = x1,
				x_start = x0 + (x2 - x0) * buffer32_0;

			buffer128_0 = _mm_set1_ps(buffer32_0);

			__m128
				attr_start = _mm_add_ps(attr0, _mm_mul_ps(_mm_sub_ps(attr2, attr0), buffer128_0)),
				invW_start = _mm_add_ps(invW0, _mm_mul_ps(_mm_sub_ps(invW2, invW0), buffer128_0)),
				attr_end = attr1,
				invW_end = invW1;


			if (x_start > x_end) {

				buffer32_0 = x_start;
				buffer128_0 = attr_start;
				buffer128_1 = invW_start;


				x_start = x_end;
				attr_start = attr_end;
				invW_start = invW_end;


				x_end = buffer32_0;
				attr_end = buffer128_0;
				invW_end = buffer128_1;

			}

			float second_buffer32 = 1.f / (y2 - y1);

			float
				dx_start_secondHalf = (x2 - x_start) * second_buffer32,
				dx_end_secondHalf = (x2 - x_end) * second_buffer32;

			buffer128_0 = _mm_set1_ps(second_buffer32);

			__m128
				dAttr_start_secondHalf = _mm_mul_ps(_mm_sub_ps(attr2, attr_start), buffer128_0),
				dAttr_end_secondHalf = _mm_mul_ps(_mm_sub_ps(attr2, attr_end), buffer128_0),

				dInvW_start_secondHalf = _mm_mul_ps(_mm_sub_ps(invW2, invW_start), buffer128_0),
				dInvW_end_secondHalf = _mm_mul_ps(_mm_sub_ps(invW2, invW_end), buffer128_0),



				attr_h,
				dAttr_h = _mm_mul_ps(_mm_sub_ps(dAttr_end_secondHalf, dAttr_start_secondHalf), _mm_set1_ps(1.f / (dx_end_secondHalf - dx_start_secondHalf))),
				invW_h,
				dInvW_h = _mm_mul_ps(_mm_sub_ps(dInvW_end_secondHalf, dInvW_start_secondHalf), _mm_set1_ps(1.f / (dx_end_secondHalf - dx_start_secondHalf))),

				attr_restored;

			//float* attr_restored_f = (float*)&attr_h_restored;

		


			for (int y = y1; y <= y2; y++) {

				int x = x_start;

				_mm_prefetch((char*)(zBuffer + screenWidth + x), _MM_HINT_T0);

				attr_h = attr_start;
				invW_h = invW_start;
				
				
				for (int end = x_end; x <= end; x++) {

					attr_restored = _mm_div_ps(attr_h, invW_h);

					float currentZ = _mm_cvtss_f32(_mm_shuffle_ps(attr_restored, attr_restored, _MM_SHUFFLE(3, 3, 3, 3)));

					if (zBuffer[x] > currentZ) {

						zBuffer[x] = currentZ;

						__m128 wrapAttrH = _mm_mul_ps(wrap128(attr_restored), widthHeight128);

						__m128i wrapAttrH_epi32 = _mm_cvttps_epi32(wrapAttrH);

						int index = _mm_cvtsi128_si32(_mm_add_epi32(wrapAttrH_epi32, _mm_slli_epi32(_mm_shuffle_epi32(wrapAttrH_epi32, _MM_SHUFFLE(1, 1, 1, 1)), log2_width)));

						screenPixels[x] = tPixels[index];

					}

					attr_h = _mm_add_ps(attr_h, dAttr_h);
					invW_h = _mm_add_ps(invW_h, dInvW_h);
				
				}

				x_start += dx_start_secondHalf;
				x_end += dx_end_secondHalf;

				attr_start = _mm_add_ps(attr_start, dAttr_start_secondHalf);
				
				invW_start = _mm_add_ps(invW_start, dInvW_start_secondHalf);
				

				screenPixels += screenWidth;
				zBuffer += screenWidth;
			 
			}
		}

	}

		inline void interpolate(float* v_out, float* v_out_attr, float* v_in, float* v_in_attr, int inter_index, float clip_value ) {
		

		float k = (clip_value - v_in[inter_index]) / (v_out[inter_index] - v_in[inter_index]);
		__m128 k128 = _mm_load1_ps(&k);
		__m128 a128;

		a128 = _mm_load_ps(v_in);

		_mm_store_ps(

			v_out,

			_mm_add_ps(

				a128,

				_mm_mul_ps(

					_mm_sub_ps(_mm_load_ps(v_out), a128),

					k128

				)

			)

		);

		v_out[inter_index] = clip_value;

		a128 = _mm_load_ps(v_in_attr);

		_mm_store_ps(

			v_out_attr,

			_mm_add_ps(

				a128,

				_mm_mul_ps(

					_mm_sub_ps(_mm_load_ps(v_out_attr), a128),

					k128

				)

			)

		);

	}


	inline void clip_XY_Triangle(GL::Screen* screen, GL::Triangle* tmpTriangle, Texture* color) {

		float
			* v0 = (*(*tmpTriangle).v0).data4f,
			* v1 = v0 + 4,
			* v2 = v0 + 8,
			* attr0 = (*(*tmpTriangle).attr_0).data4f,
			* attr1 = attr0 + 4,
			* attr2 = attr0 + 8;

		if ((*v2 - *v0) * (v1[1] - v0[1]) - (*v1 - *v0) * (v2[1] - v0[1]) <= 0) {

			return;

		}

		static const __m128 one128 = _mm_set1_ps(1.f);

		int mask = _mm_movemask_ps(_mm_cmpgt_ps(_mm_setr_ps(*v0, *v1, *v2, 0.f), one128));

		if (mask == 0b0111) {

			return;

		}

		if (mask == 0) {

			goto x_less;

		}

		if (mask == 0b0011) {


			interpolate(v0, attr0, v2, attr2, 0, 1.f);
			interpolate(v1, attr1, v2, attr2, 0, 1.f);
			goto x_less;

		}

		if (mask == 0b0101) {

			interpolate(v0, attr0, v1, attr1, 0, 1.f);
			interpolate(v2, attr2, v1, attr1, 0, 1.f);
			goto x_less;

		}

		if (mask == 0b0001) {

			GL::Triangle nT;

			float
				* v0_n = (*nT.v0).data4f,
				* v1_n = v0_n + 4,
				* v2_n = v0_n + 8,
				* attr0_n = (*nT.attr_0).data4f,
				* attr1_n = attr0_n + 4,
				* attr2_n = attr0_n + 8;

			_mm_store_ps(v0_n, _mm_load_ps(v0));
			_mm_store_ps(v1_n, _mm_load_ps(v1));
			_mm_store_ps(v2_n, _mm_load_ps(v2));

			_mm_store_ps(attr0_n, _mm_load_ps(attr0));
			_mm_store_ps(attr1_n, _mm_load_ps(attr1));
			_mm_store_ps(attr2_n, _mm_load_ps(attr2));

			interpolate(v0_n, attr0_n, v2_n, attr2_n, 0, 1.f);
			interpolate(v0, attr0, v1, attr1, 0, 1.f);

			_mm_store_ps(v2, _mm_load_ps(v0_n));
			_mm_store_ps(attr2, _mm_load_ps(attr0_n));

			clip_XY_Triangle(screen, &nT, color);
			goto x_less;

		}

		if (mask == 0b0110) {

			interpolate(v1, attr1, v0, attr0, 0, 1.f);
			interpolate(v2, attr2, v0, attr0, 0, 1.f);
			goto x_less;

		}

		if (mask == 0b0010) {


			GL::Triangle nT;

			float
				* v0_n = (*nT.v0).data4f,
				* v1_n = v0_n + 4,
				* v2_n = v0_n + 8,
				* attr0_n = (*nT.attr_0).data4f,
				* attr1_n = attr0_n + 4,
				* attr2_n = attr0_n + 8;

			_mm_store_ps(v0_n, _mm_load_ps(v0));
			_mm_store_ps(v1_n, _mm_load_ps(v1));
			_mm_store_ps(v2_n, _mm_load_ps(v2));

			_mm_store_ps(attr0_n, _mm_load_ps(attr0));
			_mm_store_ps(attr1_n, _mm_load_ps(attr1));
			_mm_store_ps(attr2_n, _mm_load_ps(attr2));

			interpolate(v1_n, attr1_n, v0_n, attr0_n, 0, 1.f);
			interpolate(v1, attr1, v2, attr2, 0, 1.f);

			_mm_store_ps(v0, _mm_load_ps(v1_n));
			_mm_store_ps(attr0, _mm_load_ps(attr1_n));

			clip_XY_Triangle(screen, &nT, color);
			goto x_less;

		}

		if (mask == 0b0100) {

			GL::Triangle nT;

			float
				* v0_n = (*nT.v0).data4f,
				* v1_n = v0_n + 4,
				* v2_n = v0_n + 8,
				* attr0_n = (*nT.attr_0).data4f,
				* attr1_n = attr0_n + 4,
				* attr2_n = attr0_n + 8;

			_mm_store_ps(v0_n, _mm_load_ps(v0));
			_mm_store_ps(v1_n, _mm_load_ps(v1));
			_mm_store_ps(v2_n, _mm_load_ps(v2));

			_mm_store_ps(attr0_n, _mm_load_ps(attr0));
			_mm_store_ps(attr1_n, _mm_load_ps(attr1));
			_mm_store_ps(attr2_n, _mm_load_ps(attr2));

			interpolate(v2_n, attr2_n, v1_n, attr1_n, 0, 1.f);
			interpolate(v2, attr2, v0, attr0, 0, 1.f);

			_mm_store_ps(v1, _mm_load_ps(v2_n));
			_mm_store_ps(attr1, _mm_load_ps(attr2_n));

			clip_XY_Triangle(screen, &nT, color);
			goto x_less;


		}

	x_less:

		static const __m128 one_minus128 = _mm_set1_ps(-1.f);

		mask = _mm_movemask_ps(_mm_cmplt_ps(_mm_setr_ps(*v0, *v1, *v2, 0.f), one_minus128));

		if (mask == 0b0111) {

			return;

		}
		
		if (mask == 0) {

			goto y_great;

		}

		if (mask == 0b0111) {

			return;

		}

		if (mask == 0b0011) {

			interpolate(v0, attr0, v2, attr2, 0, -1.f);
			interpolate(v1, attr1, v2, attr2, 0, -1.f);
			goto y_great;

		}

		if (mask == 0b0101) {

			interpolate(v0, attr0, v1, attr1, 0, -1.f);
			interpolate(v2, attr2, v1, attr1, 0, -1.f);
			goto y_great;

		}

		if (mask == 0b0001) {

			GL::Triangle nT;

			float
				* v0_n = (*nT.v0).data4f,
				* v1_n = v0_n + 4,
				* v2_n = v0_n + 8,
				* attr0_n = (*nT.attr_0).data4f,
				* attr1_n = attr0_n + 4,
				* attr2_n = attr0_n + 8;

			_mm_store_ps(v0_n, _mm_load_ps(v0));
			_mm_store_ps(v1_n, _mm_load_ps(v1));
			_mm_store_ps(v2_n, _mm_load_ps(v2));

			_mm_store_ps(attr0_n, _mm_load_ps(attr0));
			_mm_store_ps(attr1_n, _mm_load_ps(attr1));
			_mm_store_ps(attr2_n, _mm_load_ps(attr2));

			interpolate(v0_n, attr0_n, v2_n, attr2_n, 0, -1.f);
			interpolate(v0, attr0, v1, attr1, 0, -1.f);

			_mm_store_ps(v2, _mm_load_ps(v0_n));
			_mm_store_ps(attr2, _mm_load_ps(attr0_n));

			clip_XY_Triangle(screen, &nT, color);
			goto y_great;


		}

		if (mask == 0b0110) {

			interpolate(v1, attr1, v0, attr0, 0, -1.f);
			interpolate(v2, attr2, v0, attr0, 0, -1.f);
			goto y_great;

		}

		if (mask == 0b0010) {

			GL::Triangle nT;

			float
				* v0_n = (*nT.v0).data4f,
				* v1_n = v0_n + 4,
				* v2_n = v0_n + 8,
				* attr0_n = (*nT.attr_0).data4f,
				* attr1_n = attr0_n + 4,
				* attr2_n = attr0_n + 8;

			_mm_store_ps(v0_n, _mm_load_ps(v0));
			_mm_store_ps(v1_n, _mm_load_ps(v1));
			_mm_store_ps(v2_n, _mm_load_ps(v2));

			_mm_store_ps(attr0_n, _mm_load_ps(attr0));
			_mm_store_ps(attr1_n, _mm_load_ps(attr1));
			_mm_store_ps(attr2_n, _mm_load_ps(attr2));

			interpolate(v1_n, attr1_n, v0_n, attr0_n, 0, -1.f);
			interpolate(v1, attr1, v2, attr2, 0, -1.f);

			_mm_store_ps(v0, _mm_load_ps(v1_n));
			_mm_store_ps(attr0, _mm_load_ps(attr1_n));

			clip_XY_Triangle(screen, &nT, color);
			goto y_great;

		}

		if (mask == 0b0100) {

			GL::Triangle nT;

			float
				* v0_n = (*nT.v0).data4f,
				* v1_n = v0_n + 4,
				* v2_n = v0_n + 8,
				* attr0_n = (*nT.attr_0).data4f,
				* attr1_n = attr0_n + 4,
				* attr2_n = attr0_n + 8;

			_mm_store_ps(v0_n, _mm_load_ps(v0));
			_mm_store_ps(v1_n, _mm_load_ps(v1));
			_mm_store_ps(v2_n, _mm_load_ps(v2));

			_mm_store_ps(attr0_n, _mm_load_ps(attr0));
			_mm_store_ps(attr1_n, _mm_load_ps(attr1));
			_mm_store_ps(attr2_n, _mm_load_ps(attr2));

			interpolate(v2_n, attr2_n, v1_n, attr1_n, 0, -1.f);
			interpolate(v2, attr2, v0, attr0, 0, -1.f);

			_mm_store_ps(v1, _mm_load_ps(v2_n));
			_mm_store_ps(attr1, _mm_load_ps(attr2_n));

			clip_XY_Triangle(screen, &nT, color);
			goto y_great;

		 }

		 
		 


	y_great:

		mask = _mm_movemask_ps(_mm_cmpgt_ps(_mm_setr_ps(v0[1], v1[1], v2[1], 0.f), one128));

		if (mask == 0b0111) {

			return;

		}

		if (mask == 0) {

			goto y_less;

		}

		if (mask == 0b0011) {

			interpolate(v0, attr0, v2, attr2, 1, 1.f);
			interpolate(v1, attr1, v2, attr2, 1, 1.f);
			goto y_less;

		}

		if (mask == 0b0101) {

			interpolate(v0, attr0, v1, attr1, 1, 1.f);
			interpolate(v2, attr2, v1, attr1, 1, 1.f);
			goto y_less;

		}

		if (mask == 0b0001) {

			GL::Triangle nT;

			float
				* v0_n = (*nT.v0).data4f,
				* v1_n = v0_n + 4,
				* v2_n = v0_n + 8,
				* attr0_n = (*nT.attr_0).data4f,
				* attr1_n = attr0_n + 4,
				* attr2_n = attr0_n + 8;

			_mm_store_ps(v0_n, _mm_load_ps(v0));
			_mm_store_ps(v1_n, _mm_load_ps(v1));
			_mm_store_ps(v2_n, _mm_load_ps(v2));

			_mm_store_ps(attr0_n, _mm_load_ps(attr0));
			_mm_store_ps(attr1_n, _mm_load_ps(attr1));
			_mm_store_ps(attr2_n, _mm_load_ps(attr2));

			interpolate(v0_n, attr0_n, v2_n, attr2_n, 1, 1.f);
			interpolate(v0, attr0, v1, attr1, 1, 1.f);

			_mm_store_ps(v2, _mm_load_ps(v0_n));
			_mm_store_ps(attr2, _mm_load_ps(attr0_n));

			clip_XY_Triangle(screen, &nT, color);
			goto y_less;

		}

		if (mask == 0b0110) {

			interpolate(v1, attr1, v0, attr0, 1, 1.f);
			interpolate(v2, attr2, v0, attr0, 1, 1.f);
			goto y_less;

		}

		if (mask == 0b0010) {

			GL::Triangle nT;

			float
				* v0_n = (*nT.v0).data4f,
				* v1_n = v0_n + 4,
				* v2_n = v0_n + 8,
				* attr0_n = (*nT.attr_0).data4f,
				* attr1_n = attr0_n + 4,
				* attr2_n = attr0_n + 8;

			_mm_store_ps(v0_n, _mm_load_ps(v0));
			_mm_store_ps(v1_n, _mm_load_ps(v1));
			_mm_store_ps(v2_n, _mm_load_ps(v2));

			_mm_store_ps(attr0_n, _mm_load_ps(attr0));
			_mm_store_ps(attr1_n, _mm_load_ps(attr1));
			_mm_store_ps(attr2_n, _mm_load_ps(attr2));

			interpolate(v1_n, attr1_n, v0_n, attr0_n, 1, 1.f);
			interpolate(v1, attr1, v2, attr2, 1, 1.f);

			_mm_store_ps(v0, _mm_load_ps(v1_n));
			_mm_store_ps(attr0, _mm_load_ps(attr1_n));

			clip_XY_Triangle(screen, &nT, color);
			goto y_less;

		}
		 
		if (mask == 0b0100) {

			GL::Triangle nT;

			float
				* v0_n = (*nT.v0).data4f,
				* v1_n = v0_n + 4,
				* v2_n = v0_n + 8,
				* attr0_n = (*nT.attr_0).data4f,
				* attr1_n = attr0_n + 4,
				* attr2_n = attr0_n + 8;

			_mm_store_ps(v0_n, _mm_load_ps(v0));
			_mm_store_ps(v1_n, _mm_load_ps(v1));
			_mm_store_ps(v2_n, _mm_load_ps(v2));

			_mm_store_ps(attr0_n, _mm_load_ps(attr0));
			_mm_store_ps(attr1_n, _mm_load_ps(attr1));
			_mm_store_ps(attr2_n, _mm_load_ps(attr2));

			interpolate(v2_n, attr2_n, v1_n, attr1_n, 1, 1.f);
			interpolate(v2, attr2, v0, attr0, 1, 1.f);

			_mm_store_ps(v1, _mm_load_ps(v2_n));
			_mm_store_ps(attr1, _mm_load_ps(attr2_n));

			clip_XY_Triangle(screen, &nT, color);
			goto y_less;

		}


	y_less:

		mask = _mm_movemask_ps(_mm_cmplt_ps(_mm_setr_ps(v0[1], v1[1], v2[1], 0.f), one_minus128));

		if (mask == 0b0111) {

			return;

		}

		if (mask == 0) {

			_renderTriangle128(screen, tmpTriangle, color);
			return;

		}

		if (mask == 0b0011) {

			interpolate(v0, attr0, v2, attr2, 1, -1.f);
			interpolate(v1, attr1, v2, attr2, 1, -1.f);
			goto drawing;

		}

		if (mask == 0b0101) {

			interpolate(v0, attr0, v1, attr1, 1, -1.f);
			interpolate(v2, attr2, v1, attr1, 1, -1.f);
			goto drawing;

		}

		if (mask == 0b0001) {

			GL::Triangle nT;

			float
				* v0_n = (*nT.v0).data4f,
				* v1_n = v0_n + 4,
				* v2_n = v0_n + 8,
				* attr0_n = (*nT.attr_0).data4f,
				* attr1_n = attr0_n + 4,
				* attr2_n = attr0_n + 8;

			_mm_store_ps(v0_n, _mm_load_ps(v0));
			_mm_store_ps(v1_n, _mm_load_ps(v1));
			_mm_store_ps(v2_n, _mm_load_ps(v2));

			_mm_store_ps(attr0_n, _mm_load_ps(attr0));
			_mm_store_ps(attr1_n, _mm_load_ps(attr1));
			_mm_store_ps(attr2_n, _mm_load_ps(attr2));

			interpolate(v0_n, attr0_n, v2_n, attr2_n, 1, -1.f);
			interpolate(v0, attr0, v1, attr1, 1, -1.f);

			_mm_store_ps(v2, _mm_load_ps(v0_n));
			_mm_store_ps(attr2, _mm_load_ps(attr0_n));

			//clip_XY_Triangle(screen, &nT, color);

			_renderTriangle128(screen, &nT, color);

			goto drawing;

		}

		 
		if (mask == 0b0110) {

			interpolate(v1, attr1, v0, attr0, 1, -1.f);
			interpolate(v2, attr2, v0, attr0, 1, -1.f);
			goto drawing;

		}

		if (mask == 0b0010) {

			GL::Triangle nT;

			float
				* v0_n = (*nT.v0).data4f,
				* v1_n = v0_n + 4,
				* v2_n = v0_n + 8,
				* attr0_n = (*nT.attr_0).data4f,
				* attr1_n = attr0_n + 4,
				* attr2_n = attr0_n + 8;

			_mm_store_ps(v0_n, _mm_load_ps(v0));
			_mm_store_ps(v1_n, _mm_load_ps(v1));
			_mm_store_ps(v2_n, _mm_load_ps(v2));

			_mm_store_ps(attr0_n, _mm_load_ps(attr0));
			_mm_store_ps(attr1_n, _mm_load_ps(attr1));
			_mm_store_ps(attr2_n, _mm_load_ps(attr2));

			interpolate(v1_n, attr1_n, v0_n, attr0_n, 1, -1.f);
			interpolate(v1, attr1, v2, attr2, 1, -1.f);

			_mm_store_ps(v0, _mm_load_ps(v1_n));
			_mm_store_ps(attr0, _mm_load_ps(attr1_n));

			//clip_XY_Triangle(screen, &nT, color);
			_renderTriangle128(screen, &nT, color);

			goto drawing;

		}

		if (mask == 0b0100) {

			GL::Triangle nT;

			float
				* v0_n = (*nT.v0).data4f,
				* v1_n = v0_n + 4,
				* v2_n = v0_n + 8,
				* attr0_n = (*nT.attr_0).data4f,
				* attr1_n = attr0_n + 4,
				* attr2_n = attr0_n + 8;

			_mm_store_ps(v0_n, _mm_load_ps(v0));
			_mm_store_ps(v1_n, _mm_load_ps(v1));
			_mm_store_ps(v2_n, _mm_load_ps(v2));

			_mm_store_ps(attr0_n, _mm_load_ps(attr0));
			_mm_store_ps(attr1_n, _mm_load_ps(attr1));
			_mm_store_ps(attr2_n, _mm_load_ps(attr2));

			interpolate(v2_n, attr2_n, v1_n, attr1_n, 1, -1.f);
			interpolate(v2, attr2, v0, attr0, 1, -1.f);

			_mm_store_ps(v1, _mm_load_ps(v2_n));
			_mm_store_ps(attr1, _mm_load_ps(attr2_n));

			//clip_XY_Triangle(screen, &nT, color);

			_renderTriangle128(screen, &nT, color);

			goto drawing;

		}

		 
	drawing:

		//std::cout << 1;

		//std::cout << "fill triangle" << std::endl;
		//_renderTriangle(screen, tmpTriangle, 0xff);
		_renderTriangle128(screen, tmpTriangle, color);

	}

	inline void showV(float* v) {

		std::cout << " v: " << v[0] << " ; " << v[1] << " ; " << v[2] << " ; " << v[3] << std::endl;

	}

	 

	inline void clip_Z_Triangle(GL::Screen* screen, GL::Triangle* tmpTriangle, Texture* color) {

		//	std::cout << 1;

		float
			* v0 = (*(*tmpTriangle).v0).data4f,
			* v1 = v0 + 4,
			* v2 = v0 + 8,
			* attr0 = (*(*tmpTriangle).attr_0).data4f,
			* attr1 = attr0 + 4,
			* attr2 = attr0 + 8;
	
		static __m128 one128 = _mm_set1_ps(1.f);

		int mask = _mm_movemask_ps(_mm_cmpgt_ps(_mm_setr_ps(v0[2], v1[2], v2[2], 0.f), one128));

		if (mask == 0b0111) {

			return;

		}

		if (mask == 0) {

			goto z_less;

		}


		if (mask == 0b0011) {

			interpolate(v0, attr0, v2, attr2, 2, 1.f);
			interpolate(v1, attr1, v2, attr2, 2, 1.f);
			goto z_less;

		}

		if (mask == 0b0101) {

			interpolate(v0, attr0, v1, attr1, 2, 1.f);
			interpolate(v2, attr2, v1, attr1, 2, 1.f);
			goto z_less;

		}

		if (mask == 0b0001) {

			GL::Triangle nT;

			float
				* v0_n = (*nT.v0).data4f,
				* v1_n = v0_n + 4,
				* v2_n = v0_n + 8,
				* attr0_n = (*nT.attr_0).data4f,
				* attr1_n = attr0_n + 4,
				* attr2_n = attr0_n + 8;

			_mm_store_ps(v0_n, _mm_load_ps(v0));
			_mm_store_ps(v1_n, _mm_load_ps(v1));
			_mm_store_ps(v2_n, _mm_load_ps(v2));

			_mm_store_ps(attr0_n, _mm_load_ps(attr0));
			_mm_store_ps(attr1_n, _mm_load_ps(attr1));
			_mm_store_ps(attr2_n, _mm_load_ps(attr2));

			interpolate(v0_n, attr0_n, v2_n, attr2_n, 2, 1.f);
			interpolate(v0, attr0, v1, attr1, 2, 1.f);

			_mm_store_ps(v2, _mm_load_ps(v0_n));
			_mm_store_ps(attr2, _mm_load_ps(attr0_n));

			clip_Z_Triangle(screen, &nT, color);
			goto z_less;

		}

		if (mask == 0b0110) {

			interpolate(v1, attr1, v0, attr0, 2, 1.f);
			interpolate(v2, attr2, v0, attr0, 2, 1.f);
			goto z_less;

		}

		if (mask == 0b0010) {

			GL::Triangle nT;

			float
				* v0_n = (*nT.v0).data4f,
				* v1_n = v0_n + 4,
				* v2_n = v0_n + 8,
				* attr0_n = (*nT.attr_0).data4f,
				* attr1_n = attr0_n + 4,
				* attr2_n = attr0_n + 8;

			_mm_store_ps(v0_n, _mm_load_ps(v0));
			_mm_store_ps(v1_n, _mm_load_ps(v1));
			_mm_store_ps(v2_n, _mm_load_ps(v2));

			_mm_store_ps(attr0_n, _mm_load_ps(attr0));
			_mm_store_ps(attr1_n, _mm_load_ps(attr1));
			_mm_store_ps(attr2_n, _mm_load_ps(attr2));

			interpolate(v1_n, attr1_n, v0_n, attr0_n, 2, 1.f);
			interpolate(v1, attr1, v2, attr2, 2, 1.f);

			_mm_store_ps(v0, _mm_load_ps(v1_n));
			_mm_store_ps(attr0, _mm_load_ps(attr1_n));

			clip_Z_Triangle(screen, &nT, color);
			goto z_less;

		}

		if (mask == 0b0100) {

			GL::Triangle nT;

			float
				* v0_n = (*nT.v0).data4f,
				* v1_n = v0_n + 4,
				* v2_n = v0_n + 8,
				* attr0_n = (*nT.attr_0).data4f,
				* attr1_n = attr0_n + 4,
				* attr2_n = attr0_n + 8;

			_mm_store_ps(v0_n, _mm_load_ps(v0));
			_mm_store_ps(v1_n, _mm_load_ps(v1));
			_mm_store_ps(v2_n, _mm_load_ps(v2));

			_mm_store_ps(attr0_n, _mm_load_ps(attr0));
			_mm_store_ps(attr1_n, _mm_load_ps(attr1));
			_mm_store_ps(attr2_n, _mm_load_ps(attr2));

			interpolate(v2_n, attr2_n, v1_n, attr1_n, 2, 1.f);
			interpolate(v2, attr2, v0, attr0, 2, 1.f);

			_mm_store_ps(v1, _mm_load_ps(v2_n));
			_mm_store_ps(attr1, _mm_load_ps(attr2_n));

			clip_Z_Triangle(screen, &nT, color);

		}


	z_less:

		//std::cout << 1;

		static __m128 one_minus128 = _mm_set1_ps(-1.f);

		mask = _mm_movemask_ps(_mm_cmplt_ps(_mm_setr_ps(v0[2], v1[2], v2[2], 0.f),one_minus128));

		if (mask == 0b0111) {

			return;

		}

		if (mask == 0) {

			goto clipping_xy;

		}


		if (mask == 0b0011) {

			interpolate(v0, attr0, v2, attr2, 2, -1.f);
			interpolate(v1, attr1, v2, attr2, 2, -1.f);
			goto clipping_xy;

		}

		if (mask == 0b0101) {

			interpolate(v0, attr0, v1, attr1, 2, -1.f);
			interpolate(v2, attr2, v1, attr1, 2, -1.f);
			goto clipping_xy;

		}

		if (mask == 0b0001) {

			GL::Triangle nT;

			float
				* v0_n = (*nT.v0).data4f,
				* v1_n = v0_n + 4,
				* v2_n = v0_n + 8,
				* attr0_n = (*nT.attr_0).data4f,
				* attr1_n = attr0_n + 4,
				* attr2_n = attr0_n + 8;

			_mm_store_ps(v0_n, _mm_load_ps(v0));
			_mm_store_ps(v1_n, _mm_load_ps(v1));
			_mm_store_ps(v2_n, _mm_load_ps(v2));

			_mm_store_ps(attr0_n, _mm_load_ps(attr0));
			_mm_store_ps(attr1_n, _mm_load_ps(attr1));
			_mm_store_ps(attr2_n, _mm_load_ps(attr2));

			interpolate(v0_n, attr0_n, v2_n, attr2_n, 2, -1.f);
			interpolate(v0, attr0, v1, attr1, 2, -1.f);

			_mm_store_ps(v2, _mm_load_ps(v0_n));
			_mm_store_ps(attr2, _mm_load_ps(attr0_n));

			__m128
				inv_w = _mm_set1_ps(1.f / v0_n[3]),
				inv_w1 = _mm_set1_ps(1.f / v1_n[3]),
				inv_w2 = _mm_set1_ps(1.f / v2_n[3]);


			_mm_store_ps(v0_n, _mm_mul_ps(_mm_load_ps(v0_n), inv_w));
			_mm_store_ps(attr0_n, _mm_mul_ps(_mm_load_ps(attr0_n), inv_w));


			_mm_store_ps(v1_n, _mm_mul_ps(_mm_load_ps(v1_n), inv_w1));
			_mm_store_ps(attr1_n, _mm_mul_ps(_mm_load_ps(attr1_n), inv_w1));

			_mm_store_ps(v2_n, _mm_mul_ps(_mm_load_ps(v2_n), inv_w2));
			_mm_store_ps(attr2_n, _mm_mul_ps(_mm_load_ps(attr2_n), inv_w2));


			clip_XY_Triangle(screen, &nT, color);

			goto clipping_xy;

		}

		if (mask == 0b0110) {

			interpolate(v1, attr1, v0, attr0, 2, -1.f);
			interpolate(v2, attr2, v0, attr0, 2, -1.f);
			goto clipping_xy;

		}

		if (mask == 0b0010) {

			GL::Triangle nT;

			float
				* v0_n = (*nT.v0).data4f,
				* v1_n = v0_n + 4,
				* v2_n = v0_n + 8,
				* attr0_n = (*nT.attr_0).data4f,
				* attr1_n = attr0_n + 4,
				* attr2_n = attr0_n + 8;

			_mm_store_ps(v0_n, _mm_load_ps(v0));
			_mm_store_ps(v1_n, _mm_load_ps(v1));
			_mm_store_ps(v2_n, _mm_load_ps(v2));

			_mm_store_ps(attr0_n, _mm_load_ps(attr0));
			_mm_store_ps(attr1_n, _mm_load_ps(attr1));
			_mm_store_ps(attr2_n, _mm_load_ps(attr2));

			interpolate(v1_n, attr1_n, v0_n, attr0_n, 2, -1.f);
			interpolate(v1, attr1, v2, attr2, 2, -1.f);

			_mm_store_ps(v0, _mm_load_ps(v1_n));
			_mm_store_ps(attr0, _mm_load_ps(attr1_n));

			__m128
				inv_w = _mm_set1_ps(1.f / v0_n[3]),
				inv_w1 = _mm_set1_ps(1.f / v1_n[3]),
				inv_w2 = _mm_set1_ps(1.f / v2_n[3]);


			_mm_store_ps(v0_n, _mm_mul_ps(_mm_load_ps(v0_n), inv_w));
			_mm_store_ps(attr0_n, _mm_mul_ps(_mm_load_ps(attr0_n), inv_w));


			_mm_store_ps(v1_n, _mm_mul_ps(_mm_load_ps(v1_n), inv_w1));
			_mm_store_ps(attr1_n, _mm_mul_ps(_mm_load_ps(attr1_n), inv_w1));

			_mm_store_ps(v2_n, _mm_mul_ps(_mm_load_ps(v2_n), inv_w2));
			_mm_store_ps(attr2_n, _mm_mul_ps(_mm_load_ps(attr2_n), inv_w2));


			clip_XY_Triangle(screen, &nT, color);
			goto clipping_xy;

		}

		if (mask == 0b0100) {

			GL::Triangle nT;

			float
				* v0_n = (*nT.v0).data4f,
				* v1_n = v0_n + 4,
				* v2_n = v0_n + 8,
				* attr0_n = (*nT.attr_0).data4f,
				* attr1_n = attr0_n + 4,
				* attr2_n = attr0_n + 8;

			_mm_store_ps(v0_n, _mm_load_ps(v0));
			_mm_store_ps(v1_n, _mm_load_ps(v1));
			_mm_store_ps(v2_n, _mm_load_ps(v2));

			_mm_store_ps(attr0_n, _mm_load_ps(attr0));
			_mm_store_ps(attr1_n, _mm_load_ps(attr1));
			_mm_store_ps(attr2_n, _mm_load_ps(attr2));

			interpolate(v2_n, attr2_n, v1_n, attr1_n, 2, -1.f);
			interpolate(v2, attr2, v0, attr0, 2, -1.f);

			_mm_store_ps(v1, _mm_load_ps(v2_n));
			_mm_store_ps(attr1, _mm_load_ps(attr2_n));


			__m128
				inv_w = _mm_set1_ps(1.f / v0_n[3]),
				inv_w1 = _mm_set1_ps(1.f / v1_n[3]),
				inv_w2 = _mm_set1_ps(1.f / v2_n[3]);


			_mm_store_ps(v0_n, _mm_mul_ps(_mm_load_ps(v0_n), inv_w));
			_mm_store_ps(attr0_n, _mm_mul_ps(_mm_load_ps(attr0_n), inv_w));


			_mm_store_ps(v1_n, _mm_mul_ps(_mm_load_ps(v1_n), inv_w1));
			_mm_store_ps(attr1_n, _mm_mul_ps(_mm_load_ps(attr1_n), inv_w1));

			_mm_store_ps(v2_n, _mm_mul_ps(_mm_load_ps(v2_n), inv_w2));
			_mm_store_ps(attr2_n, _mm_mul_ps(_mm_load_ps(attr2_n), inv_w2));




			clip_XY_Triangle(screen, &nT, color);

			goto clipping_xy;

		}

		 


	clipping_xy:

		//std::cout << 1;

		//_mm_store_ps(v0, _mm_mul_ps(_mm_load_ps(v0), _mm_load1_ps(attr0 + 3)));
		//_mm_store_ps(v1, _mm_mul_ps(_mm_load_ps(v1), _mm_load1_ps(attr1 + 3)));
		//_mm_store_ps(v2, _mm_mul_ps(_mm_load_ps(v2), _mm_load1_ps(attr2 + 3)));

		// при интерпол€ции на этапе зет отсечени€ (координаты не поделены на w) правильный результат имела переменна€ w, котора€ была интерполирована без обращени€ в обратную величину
		// это значит, что на этапе отсечени€ по зет нельз€ интерполировать аттрибуты, которые были заранее поделены на w. вершины, как и аттрибуты, нужно делить на w только после зет отсечени€.
		// интерполировать аттрибуты, которые были поделены на w, можно исключительно между вершинами, которые были поделены на w.

		// возможно нужна проверка на знаменатель равный 0.

		__m128
			inv_w = _mm_set1_ps(1.f / v0[3]),
			inv_w1 = _mm_set1_ps(1.f / v1[3]),
			inv_w2 = _mm_set1_ps(1.f / v2[3]);


		_mm_store_ps(v0, _mm_mul_ps(_mm_load_ps(v0), inv_w));
		_mm_store_ps(attr0, _mm_mul_ps(_mm_load_ps(attr0), inv_w));


		_mm_store_ps(v1, _mm_mul_ps(_mm_load_ps(v1), inv_w1));
		_mm_store_ps(attr1, _mm_mul_ps(_mm_load_ps(attr1), inv_w1));

		_mm_store_ps(v2, _mm_mul_ps(_mm_load_ps(v2), inv_w2));
		_mm_store_ps(attr2, _mm_mul_ps(_mm_load_ps(attr2), inv_w2));

		//std::cout << 1;

		clip_XY_Triangle(screen, tmpTriangle, color);


	}












	void renderTriangle(GL::Screen* screen, GL::Triangle* tmpTriangle, Texture* texture) {

		clip_Z_Triangle(screen, tmpTriangle, texture);

	}

}