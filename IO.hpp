#pragma once

#include <filesystem>
#include <fstream>
#include <vector>
#include <Types.hpp>

namespace IO {

    enum class OpenMode {
        READ,
        WRITE,
    };

    class File {
        std::filesystem::path path;
        OpenMode mode;
        std::fstream stream;
        

    public:
        File(const std::filesystem::path path, OpenMode mode) : path(path), mode(mode) {
            if (!std::filesystem::is_regular_file(path)) {
                return;
            }

            switch (mode) {
                case IO::OpenMode::READ:
                    stream.open(path, std::ios::in | std::ios::binary);
                    break;
                case IO::OpenMode::WRITE:
                    stream.open(path, std::ios::out | std::ios::binary);
                    break;
            };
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
    };
}
