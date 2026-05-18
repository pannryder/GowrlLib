#include <fstream>
#include "gowrllib.h"

/// 
/// The point of this test is to confirm a noise texture is being generated with the implemented math,
/// to test such, I shall be exporting the test as a .ppm file
/// 


// 2D Perlin Noise
int main()
{
	//output size
	const int width = 256;
	const int height = 256;

	// output noise scale
	const float scale = 0.01f;

	// output file
	std::ofstream file("simplex_2D.ppm");

	// PPM header
	file << "P3\n" << width << " " << height << "\n255\n";

	for (int y = 0; y < height; y++) {
		for (int x = 0; x < width; x++) {
			// noiseNorm returns [0, 1], multiply to [0, 255]
			int v = static_cast<int>(gowrllib::Simplex::noiseNorm(x * scale, y * scale) * 255);
			file << v << " " << v << " " << v << " ";
		}
		file << "\n";
	}

	file.close();

	return 0;
}
