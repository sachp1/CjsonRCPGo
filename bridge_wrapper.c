// bridge_wrapper.c

#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>

typedef int (*RpcServerFunc)(int);

int fork_and_run_jsonrpc_server(int port) {
    void *handle;
    RpcServerFunc func;
    char *error;

    // Open the shared library
    handle = dlopen("./libjsonrpc_bridge.dylib", RTLD_LAZY);
    if (!handle) {
        fprintf(stderr, "Error loading library: %s\n", dlerror());
        return -1;
    }

    // Get the function symbol
    *(void **)(&func) = dlsym(handle, "fork_and_run_jsonrpc_server");
    if ((error = dlerror()) != NULL) {
        fprintf(stderr, "Error finding function: %s\n", error);
        dlclose(handle);
        return -1;
    }

    // Call the function
    int result = func(port);

    // We don't close the handle because we need the child process to continue running
    // dlclose(handle);

    return result;
}
