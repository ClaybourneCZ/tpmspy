#include "interceptor_loader.h"

#include <dlfcn.h>
#include <err.h>
#include <stdlib.h>

struct loaded_interceptor {
	void *handle;
	struct interceptor_context *context;
	typeof(interceptor_process) *process;
	typeof(interceptor_close) *close;
};

static void *interceptor_symbol(void *handle, const char *path, const char *name)
{
	dlerror();
	void *symbol = dlsym(handle, name);
	const char *error = dlerror();
	if (error != nullptr) {
		warnx("%s: Cannot resolve interceptor symbol %s: %s", path, name, error);
		return nullptr;
	}
	if (symbol == nullptr)
		warnx("%s: Interceptor symbol %s has a null address", path, name);
	return symbol;
}

struct loaded_interceptor *interceptor_load(const char *path)
{
	void *handle = dlopen(path, RTLD_NOW | RTLD_LOCAL);
	if (handle == nullptr) {
		warnx("%s: Cannot load interceptor: %s", path, dlerror());
		return nullptr;
	}

	/* POSIX permits converting dlsym() results to function pointers. */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wpedantic"
	typeof(interceptor_open) *open =
		(typeof(interceptor_open) *) interceptor_symbol(handle, path, "interceptor_open");
	if (open == nullptr)
		goto close_handle;

	typeof(interceptor_process) *process =
		(typeof(interceptor_process) *) interceptor_symbol(handle, path, "interceptor_process");
	if (process == nullptr)
		goto close_handle;

	typeof(interceptor_close) *close =
		(typeof(interceptor_close) *) interceptor_symbol(handle, path, "interceptor_close");
#pragma GCC diagnostic pop
	if (close == nullptr)
		goto close_handle;

	struct loaded_interceptor *interceptor = malloc(sizeof(*interceptor));
	if (interceptor == nullptr) {
		warn("%s: Cannot allocate interceptor loader", path);
		goto close_handle;
	}
	*interceptor = (struct loaded_interceptor){
		.handle = handle,
		.process = process,
		.close = close,
	};

	int status = open(&interceptor->context);
	if (status != 0) {
		warnx("%s: interceptor_open failed with status %d", path, status);
	} else if (interceptor->context == nullptr) {
		warnx("%s: interceptor_open succeeded without a context", path);
	} else {
		return interceptor;
	}

	free(interceptor);
close_handle:
	dlclose(handle);
	return nullptr;
}

int interceptor_process_block(const struct loaded_interceptor *interceptor,
		enum interceptor_direction direction, const unsigned char *data, size_t size)
{
	return interceptor->process(interceptor->context, direction, data, size);
}

void interceptor_unload(struct loaded_interceptor *interceptor)
{
	if (interceptor == nullptr)
		return;

	interceptor->close(interceptor->context);
	dlclose(interceptor->handle);
	free(interceptor);
}
