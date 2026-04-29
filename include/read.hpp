// Copyright (c) 2026 Kloveme
// SPDX-License-Identifier: MIT

#ifndef CATIO_IO
#define CATIO_IO

#include <filesystem>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <utility>
#include "catio/threadpool.hpp"

namespace catio {

    enum class ReadfileType {
        Readkv,
        FullRead
    };

    struct Callback {
        std::function<void(const std::string&)> onIoFiled;
        std::function<void(const std::string&)> onIoSuccess;
        std::function<void(const std::map<std::string , std::string>&)> onIoReadkvSuccess;
    };
 
    class Asyncread : public std::enable_shared_from_this<Asyncread> {
        private:
        std::string ErrorData;
        std::string ReadResult;
        std::map<std::string, std::string> ReadCharResult;
        std::shared_ptr<ThreadManager> threadManager;

        std::mutex ErrorDataMutx_;
        std::mutex ReadResultMutx_;
        std::mutex ReadCharResultMutex_;

        bool ReadChar (const std::string& IoFilePath);
        bool ReadFull (const std::string& IoFilePath);

        public:

        std::shared_ptr<Asyncread> fetchIoAsyncReadSelf() {
            return this->shared_from_this();
        }

        Asyncread(){threadManager = catio::ThreadManager::fetchManager();}
        template<ReadfileType readfileType>
        void AsyncreadFile(const std::string& _IoFilePath , 
            const std::string& _IoFileName , Callback IoCallback) {
                std::string FullfilePath = _IoFilePath + _IoFileName;
                std::shared_ptr<Asyncread> self = fetchIoAsyncReadSelf();
                if (std::filesystem::exists(FullfilePath)) {
                    threadManager->RegisterIoTask([this , self ,  FullfilePath, IoCallback ](){
                        if constexpr (readfileType == catio::ReadfileType::Readkv){
                            try {
                                bool is_success = ReadChar(FullfilePath);
                                if (is_success) {
                                    IoCallback.onIoReadkvSuccess(ReadCharResult);
                                    return;
                                }
                                IoCallback.onIoFiled(ErrorData);
                                return;
                            } catch(std::runtime_error& error_){
                                IoCallback.onIoFiled(std::string(error_.what()));
                            }
                            return;
                        };

                        if constexpr ( readfileType == catio::ReadfileType::FullRead){
                            try {
                                bool is_success = ReadFull(FullfilePath);
                                if (is_success) {
                                    IoCallback.onIoSuccess(ReadResult);
                                    return;
                                }
                                IoCallback.onIoFiled(ErrorData);
                            } catch(std::runtime_error& error_) {
                                IoCallback.onIoFiled(ErrorData);
                            }
                            return;
                        };
                    });
                    return;
                }

                if (!std::filesystem::exists(FullfilePath)) {
                    IoCallback.onIoFiled( FullfilePath + " not exists");
                    return;
                }
        }

        template<typename resultValueType>
        resultValueType fetchReadkvResult(const std::string& key_name) {
            std::map<std::string, std::string>::iterator 
                findKeyName = ReadCharResult.find(key_name);
                if (findKeyName != ReadCharResult.end()) {
                    std::string resultValue = findKeyName->second;
                    if constexpr (std::is_same_v<resultValueType, std::string>) {
                        return std::string(resultValue);
                    }
                    if constexpr (std::is_same_v<resultValueType, int>) {
                        return std::stoi(resultValue);
                    }
                    return resultValueType{};
                }
            return resultValueType{};
        }
        static std::shared_ptr<catio::Asyncread> newAsyncRead(){
            return std::make_shared<catio::Asyncread>();
        }
        using AsyncreadPtr = std::shared_ptr<catio::Asyncread>;
    };
}

#endif