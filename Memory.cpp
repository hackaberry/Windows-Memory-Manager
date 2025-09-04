#include <Windows.h>
#include <tlhelp32.h>
#include <string>
#include <string_view>
#include <iostream>
#include <cstdint>
#include "Memory.h"

Memory::Memory(std::wstring_view processName)
	: processName{ processName }
{
	processID = getProcessID(processName);
	hProcess = ::OpenProcess(PROCESS_VM_READ | PROCESS_VM_WRITE | PROCESS_VM_OPERATION, false, processID);
}

DWORD Memory::getProcessID(std::wstring_view processName)
{
	hProcessSnapshot = ::CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	PROCESSENTRY32 pe32{};
	pe32.dwSize = sizeof(PROCESSENTRY32);

	::Process32First(hProcessSnapshot, &pe32);

	do
	{
		if (std::wstring(pe32.szExeFile) == processName)
		{
			return pe32.th32ProcessID; // Found process ID
		}
	} while (::Process32Next(hProcessSnapshot, &pe32));

	std::cerr << "Failed to retrieve process ID. Maybe the application is not running?" << std::endl;
	return 0; // Failed to find process ID
}

std::uintptr_t Memory::getBaseAddress(std::wstring_view moduleName)
{
	if (processID) // Make sure process ID is not zero
	{
		hModuleSnapshot = ::CreateToolhelp32Snapshot(TH32CS_SNAPMODULE , processID);
		MODULEENTRY32 me32{};
		me32.dwSize = sizeof(MODULEENTRY32);

		::Module32First(hModuleSnapshot, &me32);

		do
		{
			if (std::wstring(me32.szModule) == moduleName)
			{
				return (reinterpret_cast<std::uintptr_t>(me32.modBaseAddr));
			}
		} while (::Module32Next(hModuleSnapshot, &me32));
	}

	std::cerr << "No valid process ID was found" << std::endl;
	return 0;
}

Memory::~Memory()
{
	// Important to close all open handles
	CloseHandle(hProcessSnapshot);
	CloseHandle(hModuleSnapshot);
	CloseHandle(hProcess);
}