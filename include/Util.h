#pragma once
#include <fstream>
#include <iomanip>
#include <sstream>
#include <utility>

class FStreamWrapper {
protected:
    std::string filename;
    std::fstream file;
public:
    explicit FStreamWrapper(std::string f, const std::ios_base::openmode mode)
        : filename(std::move(f)) {
        open(filename, mode);
    }

    explicit FStreamWrapper(std::string filename)
        : filename(std::move(filename)) {}

    void open(const std::string& f, const std::ios_base::openmode mode) {
        close();
        file.open(f, mode);
        if (!file.is_open()) {
            throw std::runtime_error("Could not open file: " + filename + ".");
        }
    }

    void reopen(const std::ios_base::openmode mode) {
        open(filename, mode);
    }

    void close() {
        if (file.is_open()) {
            file.close();
        }
    }

    std::istream& read(char* s, const std::streamsize n) {
        return file.read(s, n);
    }

    std::ostream& write(const char* s, const std::streamsize n) {
        return file.write(s, n);
    }

    std::istream& seekg(const std::streampos off, const std::ios_base::seekdir way) {
        return file.seekg(off, way);
    }

    std::vector<std::string> read_lines(bool skip_empty = false) {
        file.seekg(0, std::ios_base::beg);
        std::vector<std::string> lines;
        std::string line;
        while (std::getline(file, line)) {
            if (line.empty() && skip_empty) {
                continue;
            }
            lines.push_back(line);
        }
        return lines;
    }

    std::string get_filename() {
        return filename;
    }

    ~FStreamWrapper() { close(); }
};

namespace StringUtil {
    inline std::string formatted_hex(const uint8_t n) {
        std::stringstream ss;
        ss << "0x" << std::uppercase <<std::hex  << std::setw(2) << std::setfill('0')<< static_cast<unsigned int>(n);
        return ss.str();
    }

    inline std::string formatted_hex(const int32_t n) {
        std::stringstream ss;
        ss << "0x" << std::uppercase << std::hex << std::setw(8) << std::setfill('0') << n;
        return ss.str();
    }

    inline std::string formatted_hex(const uint32_t n) {
        return formatted_hex(static_cast<int32_t>(n));
    }
}