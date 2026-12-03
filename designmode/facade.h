#include "framework.h"
#include<string>
#include<iostream>

//FACADE


/*
Facade（外观模式）的核心思路是：在复杂子系统之上提供一个稳定的、面向使用场景的统一入口，
让调用方只依赖这个入口，而不需要了解子系统内部的类、调用顺序和协作细节。
*/


//举例 视频转码 调用方拿到唯一简单接口即可
#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>

namespace media {

class Demuxer {
public:
    void open(std::string_view input) {
        if (input.empty()) {
            throw std::invalid_argument("input path is empty");
        }
        source_ = std::string{input};
        std::cout << "Demuxer: open " << source_ << '\n';
    }

private:
    std::string source_;
};

class Decoder {
public:
    void decode() {
        std::cout << "Decoder: decode video and audio frames\n";
    }
};

class Encoder {
public:
    void encode(std::string_view format) {
        if (format.empty()) {
            throw std::invalid_argument("target format is empty");
        }
        std::cout << "Encoder: encode as " << format << '\n';
    }
};

class Muxer {
public:
    void write(std::string_view output) {
        if (output.empty()) {
            throw std::invalid_argument("output path is empty");
        }
        std::cout << "Muxer: write " << output << '\n';
    }
};

// Facade：向调用方提供一个简单的“视频转换”入口。
class VideoConverterFacade {
public:
    void convert(std::string_view input,
                 std::string_view targetFormat,
                 std::string_view output) {
        demuxer_.open(input);
        decoder_.decode();
        encoder_.encode(targetFormat);
        muxer_.write(output);
    }

private:
    Demuxer demuxer_;
    Decoder decoder_;
    Encoder encoder_;
    Muxer muxer_;
};

}  // namespace media
