#ifndef CATIO_THREAD_POOL
#define CATIO_THREAD_POOL

#include <atomic>
#include <condition_variable>
#include <cstddef>
#include <functional>
#include <memory>
#include <mutex>
#include <queue>
#include <thread>
#include <utility>
#include <vector>
#include <stdio.h>
#include "catio/ioutil.hpp"

namespace catio {
    class ThreadIoPoll {
        public:
            ThreadIoPoll(size_t thread_number) {
                for (size_t index_number = 0; index_number 
                    <thread_number; ++index_number){
                        work_thread.emplace_back([this]{
                            IoWorkPoll();
                    });
                }
            }

            inline void RegisterTask(const std::function<void()> task_func) {
                task_numbers ++;
                std::unique_lock<std::mutex> register_task_lock(TaskThreadMutex_);
                {
                    task_thread.push(std::move(task_func));
                }
                Cv.notify_one();
            }

            ~ThreadIoPoll() {
                Running.store(false);
                Cv.notify_all();
                for (std::thread& thread_ : work_thread) {
                    if (thread_.joinable()) {
                        thread_.join();
                    }
                }
            }

        template<size_t _thread_number_ = 5>
        static std::shared_ptr<ThreadIoPoll> newThreadPool() {
            return std::make_shared<ThreadIoPoll>(_thread_number_);
        }

       void waitTask() {
            while (task_numbers.load() > 0) {
                THREAD_SLEEP_MS(100);
            }
        }
        private:
        std::vector<std::thread> work_thread;
        std::queue<std::function<void()>> task_thread;
        std::mutex TaskThreadMutex_;
        std::condition_variable Cv;
        std::atomic<bool> Running{true};
        std::atomic<size_t> task_numbers{0};

        void IoWorkPoll() {
            while (Running.load(std::memory_order_acquire)) {
                std::function<void()> Task;
                std::unique_lock<std::mutex> task_lock(TaskThreadMutex_);
                {
                    Cv.wait(task_lock , [this]{
                        return !task_thread.empty() || !Running;
                    });
                    if (!Running && task_thread.empty()) {
                        break;
                    }
                    Task = std::move(task_thread.front());
                    task_thread.pop();
                }
                Task();
                task_numbers --;
            }
        }
    };

    class ThreadManager {
        public:
            ThreadManager() = default;
            template<size_t thread_number = 5>
            void CreateThreadPool() {
                if (!threadPoll) {
                    threadPoll = catio::ThreadIoPoll::newThreadPool<thread_number>();
                }
                return;
            }
            void RegisterIoTask(const std::function<void()> task_) {
                if (!threadPoll) {
                    CreateThreadPool();
                    threadPoll -> RegisterTask(std::move(task_));
                    return;
                }
                threadPoll -> RegisterTask(std::move(task_));
                return;
            }
            static std::shared_ptr<ThreadManager> fetchManager() {
                static std::shared_ptr<ThreadManager> manager = std::make_shared<ThreadManager>();
                return manager;
            }
            
            void waitForCompletion() {
                threadPoll->waitTask();
            }

        private:
            std::shared_ptr<ThreadIoPoll> threadPoll;
         
    };
}

#endif
