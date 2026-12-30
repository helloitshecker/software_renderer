#pragma once
#include <filesystem>
#include <format>
#include <fstream>
#include <vector>
#include <Core/Types.hpp>
#include <Core/Error.hpp>

enum class FileOpenMode {
    READ,
    WRITE,
};

struct FileCreateInfo {
    std::filesystem::path path;
    FileOpenMode mode;
};

class File {
    std::filesystem::path path;
    FileOpenMode mode;
    std::fstream stream;
    

public:
    File(const FileCreateInfo& createInfo, Error& error) : path(createInfo.path), mode(createInfo.mode) {
        if (!std::filesystem::is_regular_file(path)) {
            error = Error(std::format("Invalid file: {}", path.string()));
            return;
        }

        switch (mode) {
            case FileOpenMode::READ:
                stream.open(path, std::ios::in | std::ios::binary);
                break;
            case FileOpenMode::WRITE:
                stream.open(path, std::ios::out | std::ios::binary);
                break;
        };

        error = Error();
    }

    ~File() {
        stream.close();
    }

    template <typename T>
    requires std::is_trivially_copyable_v<T>
    std::vector<T> Read(i64 offset = -1, u64 size = 1) {
        if (offset == -1) {
            offset = stream.tellg();
        }

        if (!stream.seekg(offset, std::ios::beg)) {
            return {};
        }

        std::vector<T> data(size);

        if (!stream.read(reinterpret_cast<char*>(data.data()), sizeof(T) * size)) {
            return {};
        }

        return data;
    }

    std::vector<u8> Read() {
        return Read<u8>(0, Size());
    }

    u64 Size() {
        u64 prev = stream.tellg();
        stream.seekg(0, std::ios::end);
        u64 size = stream.tellg();
        stream.seekg(prev, std::ios::beg);
        return size;
    }
};
