#ifndef BRIDGE_WRAPPER_H
#define BRIDGE_WRAPPER_H

// Function to start the JSON-RPC server in a child process
int fork_and_run_jsonrpc_server(int port);
void start_jsonrpc_server(int port);

#endif // BRIDGE_WRAPPER_H
