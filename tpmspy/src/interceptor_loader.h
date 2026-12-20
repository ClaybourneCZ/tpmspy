#ifndef TPMSPY_INTERCEPTOR_LOADER_H
#define TPMSPY_INTERCEPTOR_LOADER_H

#include "interceptor.h"

struct loaded_interceptor;

struct loaded_interceptor *interceptor_load(const char *path);
int interceptor_process_block(const struct loaded_interceptor *interceptor,
		enum interceptor_direction direction, const unsigned char *data, size_t size);
void interceptor_unload(struct loaded_interceptor *interceptor);

#endif
