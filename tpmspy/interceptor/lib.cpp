#include "interceptor.h"

#include <new>

struct interceptor_context {};

int interceptor_open(struct interceptor_context **context) 
{
    if (context == nullptr){
        return 1;
    }

    *context = new (std::nothrow) interceptor_context{};

    return *context == nullptr ? 1 : 0;
}

int interceptor_process(struct interceptor_context *context,
                        enum interceptor_direction direction,
                        const unsigned char *data,
                        size_t size)
{
    if(context == nullptr || (data == nullptr && size != 0)){
        return 1;
    }
    return 0;
}

void interceptor_close(struct interceptor_context *context){
    delete context;
}