#pragma once

#include <memory>
#include <reflect.hpp>

class Object : public std::enable_shared_from_this<Object> {
	REGISTER_CLASS(Object)
};
