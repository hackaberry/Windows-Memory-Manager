#pragma once

#include <Windows.h>
#include <tlhelp32.h>
#include <string>
#include <string_view>
#include <iostream>
#include <cstdint>

class Memory
{
private: // Used internally only
	std::wstring processName{};
	HANDLE hProcessSnapshot{};
	HANDLE hModuleSnapshot{};
	HANDLE hProcess{};
	DWORD processID{};

public:
	Memory(std::wstring_view processName);

	DWORD getProcessID(std::wstring_view processName);
	std::uintptr_t getBaseAddress(std::wstring_view moduleName);


	template <typename T> // Support different types as we choose
	T readMemory(std::uintptr_t memAddress)
	{
		T readContents{};
		::ReadProcessMemory(hProcess, reinterpret_cast<void*>(memAddress), &readContents, sizeof(readContents), NULL);
		return readContents;
	}

	template <typename T>
	void writeMemory(std::uintptr_t memAddress, T writeData)
	{
		::WriteProcessMemory(hProcess, reinterpret_cast<void*>(memAddress), &writeData, sizeof(writeData), NULL);

	}

	~Memory(); // Destructor to close all open handles
};