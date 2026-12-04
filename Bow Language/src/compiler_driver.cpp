#include "compiler_driver.h"

#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <string>

namespace {

    bool Utf8ToWide(const std::string& input, std::wstring& output) {
        output.clear();

        if (input.empty()) {
            return true;
        }

        int required = MultiByteToWideChar(
            CP_UTF8,
            MB_ERR_INVALID_CHARS,
            input.data(),
            static_cast<int>(input.size()),
            nullptr,
            0
        );

        if (required == 0) {
            return false;
        }

        output.resize(required);

        int converted = MultiByteToWideChar(
            CP_UTF8,
            MB_ERR_INVALID_CHARS,
            input.data(),
            static_cast<int>(input.size()),
            output.data(),
            required
        );

        if (converted != required) {
            output.clear();
            return false;
        }

        return true;
    }

}

bool CompilerDriver::Compile(const std::string& irPath, const std::string& outputPath) {
    errorMessage.clear();

    std::wstring wideIrPath;
    std::wstring wideOutputPath;

    if (irPath.empty() || outputPath.empty()) {
        errorMessage = "Input and output paths cannot be empty.";
        return false;
    }
    if (!Utf8ToWide(irPath, wideIrPath)) {
        errorMessage = "Invalid UTF-8 input path.";
        return false;
    }

    if (!Utf8ToWide(outputPath, wideOutputPath)) {
        errorMessage = "Invalid UTF-8 output path.";
        return false;
    }


    const std::wstring application = LR"(C:\Program Files\LLVM\bin\clang.exe)";

    std::wstring commandLine;

    commandLine += L"\"";
    commandLine += application;
    commandLine += L"\" -x ir \"";
    commandLine += wideIrPath;
    commandLine += L"\" -o \"";
    commandLine += wideOutputPath;
    commandLine += L"\"";

    STARTUPINFOW startupInfo{};
    startupInfo.cb = sizeof(startupInfo);

    PROCESS_INFORMATION processInfo{};

    BOOL created = CreateProcessW(
        application.c_str(),
        commandLine.data(),
        nullptr,
        nullptr,
        FALSE,
        0,
        nullptr,
        nullptr,
        &startupInfo,
        &processInfo
    );

    if (!created) {
        DWORD error = GetLastError();

        errorMessage = "CreateProcessW failed. Error: "
            + std::to_string(error);

        return false;
    }
        DWORD waitResult = WaitForSingleObject(processInfo.hProcess, INFINITE);
        

    if (waitResult != WAIT_OBJECT_0) {
    DWORD error = GetLastError();

    errorMessage = "WaitForSingleObject failed. Error: "
        + std::to_string(error);

    CloseHandle(processInfo.hThread);
    CloseHandle(processInfo.hProcess);

    return false;
}

    DWORD exitCode = 0;

    BOOL success = GetExitCodeProcess(
        processInfo.hProcess,
        &exitCode
    );

    if (!success) {
        DWORD error = GetLastError();

        errorMessage = "GetExitCodeProcess failed. Error: "
            + std::to_string(error);

        CloseHandle(processInfo.hThread);
        CloseHandle(processInfo.hProcess);

        return false;
    }
    CloseHandle(processInfo.hThread);
    CloseHandle(processInfo.hProcess);

    if (exitCode == 0) {
        return true;
    }

    errorMessage = "Compiler exited with code: "
        + std::to_string(exitCode);

    return false;

}
const std::string& CompilerDriver::GetErrorMessage() const {
    return errorMessage;
}