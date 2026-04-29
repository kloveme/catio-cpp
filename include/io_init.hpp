#ifndef CATIO_IO_INIT
#define CATIO_IO_INIT

#include "catio/threadpool.hpp"
#include <cstddef>
#include <memory>

namespace catio {
    template<size_t _thread_number_ = 5>
    class InitIothread {
    public:
        InitIothread(){
            std::shared_ptr<catio::ThreadManager> threadManager = catio::ThreadManager::fetchManager();
            threadManager -> CreateThreadPool<_thread_number_>();
            return;
        }
    };
}

#endif