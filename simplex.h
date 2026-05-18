#pragma once
#include "utilities/gowrlmath.h"
#include "utilities/gowrlhash.h"

namespace gowrllib
{
	class Simplex
	{
	public:

		////////////////////////
		/// 2D Simplex Noise //////////////////////////////
		/// Returns a value roughly in range of -1 to 1 ///
		///////////////////////////////////////////////////
		static float noise(float x, float y) 
		{
			// The corners
			float n0, n1, n2;

			// Skewing and unskewing factors
			static const float F2 = 0.366025403f;  // F2 = (sqrt(3) - 1) / 2
			static const float G2 = 0.211324865f;  // G2 = (3 - sqrt(3)) / 6   = F2 / (1 + 2 * K)

			// Skew input space to determine cell location
			float s = (x + y) * F2;
			float xs = x + s;
			float ys = y + s;
			int32_t i = util::fastFloor(xs);
			int32_t j = util::fastFloor(ys);

			// Unscew origin back into xy space
			float t = static_cast<float>(i + j) * G2;
			float X0 = i - t;
			float Y0 = j - t;

			// Distances from cell origin
			float x0 = x - X0;
			float y0 = y - Y0;

			// Offsets for middle corner of simplex in ij coords
			int32_t i1, j1;
			if (x0 > y0) 
			{
				i1 = 1;
				j1 = 0;
			} 
			else
			{
				i1 = 0;
				j1 = 1;
			}

			float x1 = x0 - i1 + G2;
			float y1 = y0 - j1 + G2;
			float x2 = x0 - 1.0f + 2.0f * G2;
			float y2 = y0 - 1.0f + 2.0f * G2;

			// Figure out hashed gradient indices of the corners
			int gi0 = util::hash(i, j);
			int gi1 = util::hash((i + i1), (j + j1));
			int gi2 = util::hash((i + 1), (j + 1));


			// Calculate contribution from corner 1
			float t0 = 0.5f - x0 * x0 - y0 * y0;
			if (t0 < 0.0f) 
			{
				n0 = 0.0f;
			}
			else 
			{
				t0 *= t0;
				n0 = t0 * t0 * util::grad(gi0, x0, y0);
			}

			// Calculate contribution from corner 2
			float t1 = 0.5f - x1 * x1 - y1 * y1;
			if (t1 < 0.0f)
			{
				n1 = 0.0f;
			}
			else
			{
				t1 *= t1;
				n1 = t1 * t1 * util::grad(gi1, x1, y1);
			}

			// Calculate contribution from corner 3
			float t2 = 0.5f - x2 * x2 - y2 * y2;
			if (t2 < 0.0f)
			{
				n2 = 0.0f;
			}
			else
			{
				t2 *= t2;
				n2 = t2 * t2 * util::grad(gi2, x2, y2);
			}

			// Combine contributions to get final noise
			return 45.23065f * (n0 + n1 + n2);

		}
		
		////////////////////////
		/// 3D Simplex Noise //////////////////////////////
		/// Returns a value roughly in range of -1 to 1 ///
		///////////////////////////////////////////////////
		static float noise(float x, float y, float z)
		{
			// The corners
			float n0, n1, n2, n3;

			// Skewing and unskewing factors
			static const float F3 = 1.0f / 3.0f;
			static const float G3 = 1.0f / 6.0f;

			// Skew input space to determine cell location
			float s = (x + y + z) * F3;
			int i = util::fastFloor(x + s);
			int j = util::fastFloor(y + s);
			int k = util::fastFloor(z + s);
			float t = (i + j + k) * G3;

			// Unscew origin back into xyz space
			float X0 = i - t;
			float Y0 = j - t;
			float Z0 = k - t;

			// Distances from cell origin
			float x0 = x - X0;
			float y0 = y - Y0;
			float z0 = z - Z0;

			// Offsets for second corner of simplex in ijk coords
			int i1, j1, k1;

			// Offsets for third corner of simplex in ijk coords
			int i2, j2, k2;

			if (x0 >= y0)
			{
				if (y0 >= z0)
				{
					i1 = 1; j1 = 0; k1 = 0; i2 = 1; j2 = 1; k2 = 0; // X Y Z order
				}
				else if (x0 >= z0) 
				{
					i1 = 1; j1 = 0; k1 = 0; i2 = 1; j2 = 0; k2 = 1; // X Z Y order
				}
				else 
				{
					i1 = 0; j1 = 0; k1 = 1; i2 = 1; j2 = 0; k2 = 1; // Z X Y order
				}
			}
			else 
			{
				if (y0 < z0) 
				{
					i1 = 0; j1 = 0; k1 = 1; i2 = 0; j2 = 1; k2 = 1; // Z Y X order
				}
				else if (x0 < z0) 
				{
					i1 = 0; j1 = 1; k1 = 0; i2 = 0; j2 = 1; k2 = 1; // Y Z X order
				}
				else 
				{
					i1 = 0; j1 = 1; k1 = 0; i2 = 1; j2 = 1; k2 = 0; // Y X Z order
				}
			}

			// Offsets for second corner in xyz coords
			float x1 = x0 - i1 + G3;
			float y1 = y0 - j1 + G3;
			float z1 = z0 - k1 + G3;

			// Offsets for third corner in xyz coords
			float x2 = x0 - i2 + 2.0f * G3;
			float y2 = y0 - j2 + 2.0f * G3;
			float z2 = z0 - k2 + 2.0f * G3;

			// Offsets for fourth corner in xyz coords
			float x3 = x0 - 1.0f + 3.0f * G3;
			float y3 = y0 - 1.0f + 3.0f * G3;
			float z3 = z0 - 1.0f + 3.0f * G3;

			// Figure out hashed gradient indices of the corners
			int gi0 = util::hash(i, j, k);
			int gi1 = util::hash((i + i1), (j + j1), (k + k1));
			int gi2 = util::hash((i + i2), (j + j2), (k + k2));
			int gi3 = util::hash((i + 1), (j + 1), (k + 1));

			// Calculate contribution from corners
			float t0 = 0.6f - x0 * x0 - y0 * y0 - z0 * z0;
			if (t0 < 0) 
			{
				n0 = 0.0;
			}
			else 
			{
				t0 *= t0;
				n0 = t0 * t0 * util::grad(gi0, x0, y0, z0);
			}

			float t1 = 0.6f - x1 * x1 - y1 * y1 - z1 * z1;
			if (t1 < 0) 
			{
				n1 = 0.0;
			}
			else 
			{
				t1 *= t1;
				n1 = t1 * t1 * util::grad(gi1, x1, y1, z1);
			}

			float t2 = 0.6f - x2 * x2 - y2 * y2 - z2 * z2;
			if (t2 < 0) 
			{
				n2 = 0.0;
			}
			else 
			{
				t2 *= t2;
				n2 = t2 * t2 * util::grad(gi2, x2, y2, z2);
			}

			float t3 = 0.6f - x3 * x3 - y3 * y3 - z3 * z3;
			if (t3 < 0) 
			{
				n3 = 0.0;
			}
			else 
			{
				t3 *= t3;
				n3 = t3 * t3 * util::grad(gi3, x3, y3, z3);
			}

			// Combine contributions to get final noise
			return 32.0f * (n0 + n1 + n2 + n3);
		}

		//////////////////////////
		/// Normalized variant //////////////////////////////
		/// Remaps [-1, 1] output to [0, 1]				  ///
		/// Added for convenience with texture generation ///
		/////////////////////////////////////////////////////

		static float noiseNorm(float x, float y) 
		{
			return noise(x, y) * 0.5f + 0.5f;
		}

		static float noiseNorm(float x, float y, float z) // 3D variant
		{
			return noise(x, y, z) * 0.5f + 0.5f;
		}
	};

}