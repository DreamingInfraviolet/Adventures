#pragma once

/** Hash function borrowed from https://stackoverflow.com/a/13326345 */
static unsigned long long quickhash64(const char *str, unsigned long long mix = 0)
{ // set 'mix' to some value other than zero if you want a tagged hash          
	const unsigned long long mulp = 2654435789;

	mix ^= 104395301;

	while (*str)
		mix += (*str++ * mulp) ^ (mix >> 23);

	return mix ^ (mix << 37);
}