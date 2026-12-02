#include "helpers/file.h"

File::~File()
{
    for (auto &pair : files)
    {
        if (pair.second.is_open())
        {
            pair.second.close();
        }
    }
}

void File::open(const std::string &filename)
{
    files[filename].open(filename);
}

void File::close(const std::string &filename)
{
    if (files.find(filename) != files.end())
    {
        files[filename].close();
    }
}

void File::write(const std::string &filename, const std::string &content)
{
    if (files.find(filename) != files.end())
    {
        files[filename] << content;
    }
    else
    {
        std::ofstream file(filename);
        if (file.is_open())
        {
            file << content;
            file.close();
        }
    }
}

void File::read(const std::string &filename, std::string &content)
{
    std::ifstream file(filename);
    if (file.is_open())
    {
        std::string line;
        while (std::getline(file, line))
        {
            content += line + "\n";
        }
        file.close();
    }
}
