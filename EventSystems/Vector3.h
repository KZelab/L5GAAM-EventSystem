#pragma once
#include <iostream>

struct Vector3
{
	float x, y, z;

	Vector3() : x(0.0f), y(0.0f), z(0.0f) {} //no args constructor 

	Vector3(float xval, float yval, float zval) : x(xval), y(yval), z(zval) {}

	

	void printVector()
	{
		std::cout << "X: " << x << ", Y: " << y << ", Z: " << z;
	}
};

