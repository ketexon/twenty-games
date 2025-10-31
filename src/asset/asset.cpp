#include <asset/asset.hpp>

#include <raylib.h>

Asset::Asset()
{}

Asset::Asset(const std::string& asset_path)
	: path { asset_path }
{}