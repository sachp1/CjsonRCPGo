package main

/*
#cgo LDFLAGS: -L. -ljsonrpc_bridge
int fork_and_run_jsonrpc_server(int port);
void start_jsonrpc_server(int port);
*/
import "C"

import (
	"fmt"
	"os"
	"os/signal"
	"syscall"
)

func main() {
	port := 8080
	fmt.Printf("Forking JSON-RPC server on port %d...\n", port)
	// pid := int(C.fork_and_run_jsonrpc_server(C.int(port)))
	// if pid < 0 {
	// 	fmt.Fprintln(os.Stderr, "Fork failed!")
	// 	os.Exit(1)
	// }
	// fmt.Printf("Child PID: %d\n", pid)
	go func() {
		C.start_jsonrpc_server(C.int(port))
	}()
	fmt.Println("Parent exiting; child runs A2A Protocol JSON-RPC server.")
	fmt.Println("Supported methods: ping, message/send")

	sig := make(chan os.Signal, 1)
	signal.Notify(sig, os.Interrupt, syscall.SIGTERM)
	<-sig
	fmt.Println("Parent received signal – exiting.")
}
