#ifndef CATIO_UTIL
#define CATIO_UTIL

#include <chrono>
#include <thread>

#define CATIO_PROPERTY(_funtion_tp_ , _val_name_)\
    private:\
     _funtion_tp_  _val_name_;\
    public:\
        _funtion_tp_ get##_val_name_() {return _val_name_;}\
        void set##_val_name_(const _funtion_tp_& _val) {_val_name_ = _val;}

#define CATIO_INIT_THREAD(__thread_number__)\
    catio::InitIothread<__thread_number__>();

#define CATIO_TASK_FUNCTION(_task_name_ , _task_self_ , _task_body_)\
    std::function<void()> _task_name_;\
    _task_name_=[]() _task_body_

#define CATIO_TASK_PUSH(_task_function_)\
    std::shared_ptr<catio::ThreadManager> threadManager = catio::ThreadManager::fetchManager();\
    threadManager -> RegisterIoTask(_task_function_)

#define CATIO_CLASS(_io_class_name_)\
    class _io_class_name_ : public std::enable_shared_from_this<_io_class_name_> {\

    #define FETCH_THIS_SELF(_io_class_name_)\
        std::shared_ptr<_io_class_name_> io_class_self = this->shared_from_this();
#define CLASS_END\
        };

#define WAIT_TASK_DONE() \
    catio::ThreadManager::fetchManager()->waitForCompletion();

#define THREAD_SLEEP_SEC(sectime) \
    catio::util::IoSleep<catio::util::SleepType::SecSleep>(sectime)

#define THREAD_SLEEP_MS(mstime) \
    catio::util::IoSleep<catio::util::SleepType::MsSleep>(mstime)

namespace catio {
    class util {
     
        public:
        enum class SleepType {
            SecSleep,
            MsSleep
        };
        util() = default;
        template<SleepType _sleepType>
        static void IoSleep(long sleep_time) {
            if constexpr (_sleepType == catio::util::SleepType::SecSleep) {
                std::this_thread::sleep_for(std::chrono::seconds(sleep_time));
                return;
            }
            if constexpr (_sleepType == catio::util::SleepType::MsSleep) {
                std::this_thread::sleep_for(std::chrono::milliseconds(sleep_time));
                return;
            }
        }
    };
}

#endif