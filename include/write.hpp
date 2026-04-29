#ifndef CATIO_WEITE
#define CATIO_WEITE

#include "catio/threadpool.hpp"
#include <cstddef>
#include <filesystem>
#include <functional>
#include <memory>
#include <mutex>
#include <stdexcept>
#include <string>

namespace catio {
    enum class WritefileType {
        FullWrite,
        AppendWrite
    };

    struct callback {
        std::function<void(const std::string&)> onIoWriteFailed;
        std::function<void(size_t)> onIoWriteSuccess;
    };

    class Asyncwrite : public std::enable_shared_from_this<Asyncwrite> {
        private:
        size_t WriteResultBytes;
        std::string ErrorMessage;
        std::string Writedata;
        std::shared_ptr<ThreadManager> threadManager;

        std::mutex ErrorDataMutx_;
        std::mutex WriteBytesMutex_;
        std::mutex WriteIODataMutex_;

        bool FullwriteFile(const std::string& IoFilePath);
        bool AppendwriteFile(const std::string& IoFilePath);

        std::shared_ptr<Asyncwrite> fetchIoAsyncWriteSelf() {
            return this->shared_from_this();
        }

        public:
        Asyncwrite(const std::string& _Writedata){
            threadManager = catio::ThreadManager::fetchManager();
            std::lock_guard<std::mutex> write_io_data_lock(WriteIODataMutex_);
                {Writedata = _Writedata;}
            }
        template<WritefileType writefileType>
        void AsyncwriteFile(const std::string& _IoFilePath , 
            const std::string& _IoFileName ,callback IoCallback) {
                const std::string FullfilePath = _IoFilePath + _IoFileName;
                const std::shared_ptr<Asyncwrite> self = fetchIoAsyncWriteSelf();
                if (std::filesystem::exists(_IoFilePath)) {
                    threadManager->RegisterIoTask([this , self , FullfilePath , IoCallback](){
                        if constexpr (writefileType == catio::WritefileType::FullWrite) {
                            try {
                                bool is_success = FullwriteFile(FullfilePath);
                                if (is_success) {
                                    IoCallback.onIoWriteSuccess(WriteResultBytes);
                                    return;
                                }
                                IoCallback.onIoWriteFailed(ErrorMessage);
                                return;
                            } catch(std::runtime_error& error_) {
                                IoCallback.onIoWriteFailed(std::string(error_.what()));
                            }
                            return;
                        }
                        if (writefileType == catio::WritefileType::AppendWrite){
                            try {
                                bool is_success = AppendwriteFile(FullfilePath);
                                if (is_success) {
                                    IoCallback.onIoWriteSuccess(WriteResultBytes);
                                    return;
                                }
                                IoCallback.onIoWriteFailed(ErrorMessage);
                                return;
                            } catch (std::runtime_error& error_) {
                                IoCallback.onIoWriteFailed(std::string(error_.what()));
                            }
                            return;
                        }  
                    });
                    return;
                }
                IoCallback.onIoWriteFailed( _IoFilePath + " not exists");
                return;
        }

        static std::shared_ptr<catio::Asyncwrite> newAsyncWrite(const std::string& _writedata) {
            return std::make_shared<catio::Asyncwrite>(_writedata);
        }
        using AsyncwritePtr = std::shared_ptr<catio::Asyncwrite>;
    };
}

#endif