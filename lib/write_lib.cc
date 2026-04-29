#include "../include/write.hpp"
#include <cerrno>
#include <cstdio>
#include <cstring>
#include <mutex>

bool catio::Asyncwrite::FullwriteFile(const std::string& IoFilePath) {
    FILE* openFile = fopen(IoFilePath.c_str() , "wb");
    if (!openFile) {
        std::lock_guard<std::mutex> error_message_lock(ErrorDataMutx_);
        {
            std::string error_ = strerror(errno);
            ErrorMessage = error_;
        }
        fclose(openFile);
        return false;
    }
    std::lock_guard<std::mutex> write_result_bytes_lock(WriteBytesMutex_);
    {
        WriteResultBytes = fwrite(Writedata.data(),
        1, Writedata.size(), openFile);
        if (WriteResultBytes == Writedata.size()) {
            fclose(openFile);
            return true;
        } else {
            std::lock_guard<std::mutex> error_message_lock(ErrorDataMutx_);
            {
                std::string error_ = strerror(errno);
                ErrorMessage = error_;
            }
            fclose(openFile);
            return false;
        }
    } 
    std::lock_guard<std::mutex> error_message_lock(ErrorDataMutx_);
    {
        std::string error_ = strerror(errno);
        ErrorMessage = error_;
    }
    fclose(openFile);
    return false;
}

bool catio::Asyncwrite::AppendwriteFile(const std::string& IoFilePath) {
    FILE* openFile = fopen(IoFilePath.c_str() , "wb");
    if (!openFile) {
        std::lock_guard<std::mutex> error_message_lock(ErrorDataMutx_); 
        {
            std::string error_ = strerror(errno);
            ErrorMessage = error_;
        }
        fclose(openFile);
        return false;
    }

    std::lock_guard<std::mutex> write_result_bytes_lock (WriteBytesMutex_);
    {
        WriteResultBytes = fwrite(Writedata.data(),
        1, Writedata.size(), openFile);
            if (WriteResultBytes == Writedata.size()) {
                fclose(openFile);
                return true;
            }
            else {
                std::lock_guard<std::mutex> error_message_lock(ErrorDataMutx_);
                {
                    std::string error_ = strerror(errno);
                    ErrorMessage = error_;
                }
                fclose(openFile);
                return false;
            }
    }
    std::lock_guard<std::mutex> error_message_lock(ErrorDataMutx_);
    {
        std::string error_ = strerror(errno);
        ErrorMessage = error_;
    }
    fclose(openFile);
    return false;
}