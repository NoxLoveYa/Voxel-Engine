#pragma once

#include <fstream>
#include <map>
#include <string>

class File
{
public:
    File() = default;
    ~File();

    void open(const std::string &filename);
    void close(const std::string &filename);

    void write(const std::string &filename, const std::string &content);
    void read(const std::string &filename, std::string &content);

private:
    std::map<std::string, std::ofstream> files;
};