
#pragma once
 
#include <iostream>
#include "Node.h"
using namespace std;

class mass_spring{
public:
	double		spring_coef;
	double		damping_coef;
	Node	*p1;
	Node	*p2;
	double		initial_length;
 
public:
 
	mass_spring(Node *p1, Node *p2)
	{
		damping_coef = 7.0;
		this->p1 = p1;
		this->p2 = p2;
		init();
	}

	void init()
	{
		vec3 S_length = (p2->position - p1->position);
		initial_length = S_length.length();
	}

	void internal_force(double dt)
	{
		//Basic Implements 2-1. Compute Spring Force
		/*add hook_force and damping force*/ 

		vec3 force;
		vec3 direction = p2->position - p1->position;
		vec3 norm = p2->position - p1->position;
		norm.Normalize();

		force = norm * (spring_coef * (direction.length() - initial_length) + damping_coef * (p2->velocity - p1->velocity).dot(norm));

		p1->add_force(force);
		p2->add_force((-1) * force);

	}
	void draw();

};