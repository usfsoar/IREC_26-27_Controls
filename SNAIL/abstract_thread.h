#include <pthread.h>

namespace SNAIL
{

class AbstractThread
{
public:
    int run();
    void join();

private:
    AbstractThread();
    ~AbstractThread();

    int taskBody();

    virtual int init();
    virtual int loop(int initStatus);

    pthread_t handle;
};

}