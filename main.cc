#include "catio/catio.hpp"
#include "include/io_init.hpp"
#include "include/ioutil.hpp"
#include <catio/ioutil.hpp>
#include <cstddef>
#include <cstdio>
#include <functional>
#include <iostream>
#include <memory>
#include <string>
#include <utility>

using namespace catio;

CATIO_CLASS(Mydownloader)
    public:

    Mydownloader() = default;
    auto TaskCallbackFunc() {
        std::function<void(const std::string& message)> on_success = []
            (const std::string& message){        
                printf("SUCCESS > %s\n" , message.c_str());
        };

        std::function<void(const std::string& failed)> on_failed = []  
            (const std::string& failed){
                printf("FAILED > %s\n" , failed.c_str());
        };

        return std::make_pair(on_failed, on_success);
    }
 
    CATIO_PROPERTY(std::string, Url);
    void task_init () {
        FETCH_THIS_SELF(Mydownloader);
        CATIO_TASK_FUNCTION(DownloaderTask, io_class_self , {
                        
        });
        CATIO_TASK_PUSH(DownloaderTask);
    }
CLASS_END;

int main () {
    CATIO_INIT_THREAD(5);
    Asyncread::AsyncreadPtr asyncread = Asyncread::newAsyncRead();
    asyncread->AsyncreadFile<ReadfileType::FullRead>("../", 
        "sb.conf" ,{
        .onIoFiled = [](const std::string& error_message){
            std::cout << "Read config failed > " 
                << error_message << std::endl;
            return -1;
        },
        .onIoSuccess = [](const std::string& RESULT){
            std::cout << "Result > " << RESULT << std::endl;
            return 0;
        }
    });

    Asyncwrite::AsyncwritePtr asyncwrite = Asyncwrite::newAsyncWrite("sb");
    asyncwrite->AsyncwriteFile<WritefileType::FullWrite>("../", 
        "test.txt", {
            .onIoWriteFailed = [](const std::string& error_message){
                std::cout << "Write failed > " << error_message << std::endl;
                return -1;
            },
            .onIoWriteSuccess = [](size_t write_bytes){
                std::cout << "Success write > " << std::to_string(write_bytes)
                    << " bytes" << std::endl;
                return 0;
            }
    });
    std::shared_ptr<Mydownloader> mydownlaoder_obj = std::make_shared<Mydownloader>();
    mydownlaoder_obj->setUrl("https://sb.com");
    mydownlaoder_obj->task_init();
    std::string url = mydownlaoder_obj->getUrl();
    printf("URL > %s\n" , url.c_str());
    THREAD_SLEEP_SEC(1);
    WAIT_TASK_DONE();
}