#pragma once
#include "utilities/gowrlmath.h"
#include "utilities/gowrlhash.h"

namespace gowrllib
{
	// Noise function returns
	enum class VoronoiOutput
	{
		F1, // distance to nearest point
		F2, // distance to second nearest
		F2MinusF1 // difference (cell border highlighting)
	};
	class Voronoi
	{
	public:

		////////////////////////
		/// 2D Voronoi Noise //////////////////////////////
		/// Returns a value roughly in range of -1 to 1 ///
		///////////////////////////////////////////////////

		static float noise(float x, float y, VoronoiOutput output = VoronoiOutput::F1)
		{
			int xi = util::fastFloor(x);
			int yi = util::fastFloor(y);

			float f1 = 1e9f; // nearest distance, start at infinity
			float f2 = 1e9f; // second nearest

			// Search in 3x3 neighbourhood of cells
			for (int dy = -1; dy <= 1; dy++)
			{
				for (int dx = -1; dx <=1; dx++)
				{
					int cx = xi + dx;
					int cy = yi + dy;

					// Random seed generation
					float fx = cx + util::fract(util::hash(cx, cy) * (1.0f / 255.0f));
					float fy = cy + util::fract(util::hash(cx + 127, cy) * (1.0f / 255.0f));

					// Distance from sample point to this seeded point
					float distX = x - fx;
					float distY = y - fy;
					float dist = util::fastSqrt(distX * distX + distY * distY);

					// Update f1 and f2
					if (dist < f1)
					{
						f2 = f1; //old nearest becomes the second nearest
						f1 = dist;
					}
					else if (dist < f2)
					{
						f2 = dist;
					}

				}
			}

			return selectOutput(f1, f2, output);
		}


		////////////////////////
		/// 2D Voronoi Noise //////////////////////////////
		/// Returns a value roughly in range of -1 to 1 ///
		///////////////////////////////////////////////////
		static float noise(float x, float y, float z, VoronoiOutput output = VoronoiOutput::F1)
		{
			int xi = util::fastFloor(x);
			int yi = util::fastFloor(y);
			int zi = util::fastFloor(z);

			float f1 = 1e9f; // nearest distance, start at infinity
			float f2 = 1e9f; // second nearest

			// Search in 3x3 neighbourhood of cells
			for (int dz = -1; dz <= 1; dz++)
			{
				for (int dy = -1; dy <= 1; dy++)
				{
					for (int dx = -1; dx <= 1; dx++)
					{
						int cx = xi + dx;
						int cy = yi + dy;
						int cz = zi + dz;

						// Random seed generation
						float fx = cx + util::fract(util::hash(cx, cy, cz) * (1.0f / 255.0f));
						float fy = cy + util::fract(util::hash(cx + 127, cy, cz) * (1.0f / 255));
						float fz = cz + util::fract(util::hash(cx, cy + 127, cz) * (1.0f / 255));

						// Distance from sample point to this seeded point
						float distX = x - fx;
						float distY = y - fy;
						float distZ = z - fz;
						float dist = util::fastSqrt(distX * distX + distY * distY + distZ * distZ);

						if (dist < f1) 
						{
							f2 = f1;
							f1 = dist;
						}
						else if (dist < f2) 
						{
							f2 = dist;
						}

					}
				}
			}

			return selectOutput(f1, f2, output);
		}

	private :
		////////////////////////
		/// Output selector /////////////////////////////////////////////
		/// F2-F1 is clamped to [0,1]; F1/F2 are scaled down since    ///
		/// the max possible distance across a cell is ~1.4 (sqrt(2)) ///
		/////////////////////////////////////////////////////////////////

		static float selectOutput(float f1, float f2, VoronoiOutput output) {
			switch (output) {
			case VoronoiOutput::F1:
				return util::clamp(f1, 0.0f, 1.0f);
			case VoronoiOutput::F2:
				return util::clamp(f2, 0.0f, 1.0f);
			case VoronoiOutput::F2MinusF1:
				return util::clamp(f2 - f1, 0.0f, 1.0f);
			default:
				return 0.0f;
			}
		}
	};
}