#include "core/Paths.h"
#define NOMINMAX // stops windows.h from breaking std::min/max
#define WIN32_LEAN_AND_MEAN // include less of Windows
#include <windows.h>

std::filesystem::path executableDir()
{
	wchar_t buffer[MAX_PATH]; // room for the text
	GetModuleFileNameW(nullptr, buffer, MAX_PATH); // Windows writes the .exe's full path in it
	return std::filesystem::path(buffer).parent_path(); // keep only the folder
}

std::string assetPath(std::string relativePath)
{
	return (executableDir() / relativePath).string();
}