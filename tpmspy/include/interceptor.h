#ifndef TPMSPY_INTERCEPTOR_H
#define TPMSPY_INTERCEPTOR_H

#include <stddef.h>

#ifdef __cplusplus
extern "C"
{
#endif

    struct interceptor_context;

    enum interceptor_direction
    {
        INTERCEPTOR_QEMU_TO_SWTPM,
        INTERCEPTOR_SWTPM_TO_QEMU
    };

    int interceptor_open(struct interceptor_context **context);

    int interceptor_process(struct interceptor_context *context, enum interceptor_direction direction, const unsigned char *data, size_t size);

    void interceptor_close(struct interceptor_context *context);

#ifdef __cplusplus
}
#endif

#endif