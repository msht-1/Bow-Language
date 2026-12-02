#pragma once
#include <iostream>
#include <fstream>
#include <iterator>
#include <random>

class file
{
public:
	std::string ReadFile(std::string filename)
	{
		std::ifstream file(filename);

		if (!file.is_open()) {
			return "Error opening file";
		}

		std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());

		file.close();
		return content;
	}
	bool WriteFile(std::string filename, std::string content)
	{
		std::ofstream file(filename);

		if (!file.is_open())
			return false;

		file << content;
		return true;
	}
	enum class CharacterType
	{
		Lowercase,
		Uppercase,
		Numbers,
		Symbols,
		NumbersAndWords,
		FullProtection,
	};
	CharacterType type;
    std::string GeneratePassword(int length = 8, CharacterType charType = CharacterType::FullProtection)
    {
        std::string chars;

        switch (charType)
        {
        case CharacterType::Lowercase:
            chars = "abcdefghijklmnopqrstuvwxyz";
            break;

        case CharacterType::Uppercase:
            chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
            break;

        case CharacterType::Numbers:
            chars = "0123456789";
            break;

        case CharacterType::Symbols:
            chars = "!@#$%^&*";
            break;

        case CharacterType::NumbersAndWords:
            chars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
            break;

        case CharacterType::FullProtection:
            chars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*";
            break;
        }

        if (length <= 0 || chars.empty())
            return "";

        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<int> dist(0, static_cast<int>(chars.size()) - 1);

        std::string password;

        for (int i = 0; i < length; i++)
            password += chars[dist(gen)];

        return password;
    }
    std::string Encrypt(std::string text, int key)
    {
        for (char& c : text)
            c += key;

        return text;
    }

    std::string Decrypt(std::string text, int key)
    {
        for (char& c : text)
            c -= key;

        return text;
    }

private:

};
