#pragma once
#include <string>

class CompilerDriver
{
public:
    bool Compile(const std::string& irPath, const std::string& outputPath);

    const std::string& GetErrorMessage() const;

private:
    std::string errorMessage;
};