// Copyright (c) 2026 Kloveme
// SPDX-License-Identifier: MIT

#include "../include/read.hpp"
#include <algorithm>
#include <cerrno>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <mutex>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

bool catio::Asyncread::ReadChar(const std::string& IoFilePath) {
    std::ifstream FileRead(IoFilePath);
    if (!FileRead.is_open()) {
        std::lock_guard<std::mutex> error_message_lock(ErrorDataMutx_);
        {
            ErrorData = std::strerror(errno);
        }
        throw std::runtime_error
        ("Failed to open the file, please read the error message carefully > " + ErrorData);
    }

    char ReadChar;
    bool IsJsonFile;
    int ReadStatus = 0;
    std::string Key , Value;
    std::string line;

    while (std::getline(FileRead , line)) {
        if (line.empty()) continue;
        if (FileRead.bad()) {
            std::lock_guard<std::mutex> error_message_lock(ErrorDataMutx_);
            {ErrorData = std::strerror(errno);}
            throw std::runtime_error("A serious I/O error occurred > " + ErrorData);
        }
        line.erase(std::remove_if(line.begin() , 
        line.end() , ::isspace ) , line.end());
        size_t find_pos = line.find("=");
        if (find_pos != std::string::npos) {
            Key = line.substr(0, find_pos);
            Value = line.substr(find_pos + 1);
            std::lock_guard<std::mutex> read_kv_result_lock(ReadCharResultMutex_);
            {
                ReadCharResult[std::move(Key)] = std::move(Value);
            }
        }
    }

    return true;
}
 
bool catio::Asyncread::ReadFull(const std::string& IoFilePath) {
    std::ifstream readFile(IoFilePath);
    if (!readFile.is_open()) {
        std::lock_guard<std::mutex> error_message_lock(ErrorDataMutx_);
        {
            std::string error_ = std::strerror(errno);
            ErrorData = "read file failed ! Error > " + error_;
        }
        throw std::runtime_error
        ("Failed to open the file, please read the error message carefully > " + ErrorData);
    }
    std::stringstream resultBuffer;

    if (readFile.bad()) {
        std::lock_guard<std::mutex> error_message_lock(ErrorDataMutx_);
        {ErrorData = std::strerror(errno);}
        throw std::runtime_error("A serious I/O error occurred > " + ErrorData);
    }
    resultBuffer << readFile.rdbuf();
    std::lock_guard<std::mutex> result_data_lock(ReadResultMutx_);
    {
        ReadResult = std::move(resultBuffer.str());
    }
    return true;
}