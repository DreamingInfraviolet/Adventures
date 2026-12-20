#pragma once
#include <cassert>
#include "SFML\Graphics\Color.hpp"

namespace Util
{
	/** Perform bilinear interpolation on the 4 pixel values given tx and ty in range [0, 1]
	  * Pixels are passed in as follows: top left, top right, bottom left, bottom right.
	  * Returns a float value in range [0, 1] */
	float bilinearInterpolation(
		const unsigned char& p00, const unsigned char& p10,
		const unsigned char& p01, unsigned char& p11,
		const float tx, const float ty)
	{
		// @TODO: Verify this is correct
		float result = p00 * (1 - tx) * (1 - ty)
					 + p10 * tx * (1 - ty)
					 + p10 * (1 - tx) * ty
				     + p11 * tx * ty;

		assert(result >= 0 && result <= 255.0001);

		return result / 255.0f;
	}
}