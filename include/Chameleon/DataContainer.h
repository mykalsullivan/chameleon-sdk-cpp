//
// Created by msullivan on 2/14/26.
//

#pragma once
#include <vector>

namespace Chameleon
{
	template <typename T>
	class ObjectContainer
	{
    	std::vector<T> m_Objects {};

	public:
    	ObjectContainer() = default;
    	~ObjectContainer() = default;
	};
}