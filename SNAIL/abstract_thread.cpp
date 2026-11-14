#include "abstract_thread.h"
#include <functional>
#include <pthread.h>

int SNAIL::AbstractThread::run()
{
    auto* task_body_lambda = new std::function<void()>([this]() -> void* { taskBody(); });

    int success = pthread_create(&handle, NULL, [](void *args) -> void* {
        auto* task_body = static_cast<std::function<void()>*>(args);
        (*task_body)();
        delete task_body;
        return nullptr;
    }, task_body_lambda);
    return success;
}

void SNAIL::AbstractThread::join() {
    pthread_join(handle, NULL);
}

int SNAIL::AbstractThread::taskBody()
{
    int status = init();

    return loop(status);
}