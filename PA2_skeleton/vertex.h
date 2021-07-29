#pragma once

#include "vector.h"
#include <vector>

using namespace std;

class vertex
{
public:
	vec3 position;
	vec3 normal;

	vector<int> neighborFaces;
};