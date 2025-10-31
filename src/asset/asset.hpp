#pragma once

#include <memory>
#include <string>
#include <raylib.h>
#include <reflect.hpp>
#include <object.hpp>

class Asset : public Object {
	REGISTER_CLASS(Asset, Object);
public:
	std::string path;

	Asset();
	Asset(const std::string& asset_path);

	Asset(const Asset&) = delete;
	Asset& operator=(const Asset&) = delete;

	Asset(Asset&&) = default;
	Asset& operator=(Asset&&) = default;

	virtual ~Asset() = default;
};