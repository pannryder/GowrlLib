#pragma once
#include "utilities/gowrlmath.h"
#include "utilities/gowrlhash.h"

namespace gowrllib
{
	class Voronoi
	{
	public:

		////////////////////////
		/// 2D Voronoi Noise //////////////////////////////
		/// Returns a value roughly in range of -1 to 1 ///
		///////////////////////////////////////////////////

		static float noise(float x, float y) {
			int32_t ix = util::fastFloor(x);
			int32_t iy = util::fastFloor(y);
			float fx = x - ix;
			float fy = y - iy;

			float minDist = 10.0;

			// Check neighbourhood of cells
			for (int j = -1; j <= 1; ++j) {
				for (int i = -1; i <= 1; ++i) {
					// Random seed generation
					float rx = util::hash(ix + i, iy + j);
					float ry = util::hash(ix + i + 100, iy + j + 100);

					// Vector from sample point to the seed
					float dx = static_cast<float>(i + rx - fx);
					float dy = static_cast<float>(j + ry - fy);

					// Distance squared
					float dist = dx * dx + dy * dy;
					minDist = util::fastMin(minDist, dist);
				}
			}
			return util::fastSqrt(minDist);
		}

		//////////////////////////
		/// Normalized variant //////////////////////////////
		/// Remaps [-1, 1] output to [0, 1]				  ///
		/// Added for convenience with texture generation ///
		/////////////////////////////////////////////////////

		static float noiseNorm(float x, float y)
		{
			return noise(x, y) * 0.5 + 0.5f;
		}
	};
}